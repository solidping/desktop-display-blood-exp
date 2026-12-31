// A StatusNotifierItem with its com.canonical.dbusmenu menu: KDE, Xfce, Cinnamon, MATE, and GNOME with the
// AppIndicator extension. https://specifications.freedesktop.org/status-notifier-item
#include "tray.h"

#include <dbus/dbus.h>
#include <math.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define ITEM_PATH "/StatusNotifierItem"
#define MENU_PATH "/MenuBar"
#define ITEM_IFACE "org.kde.StatusNotifierItem"
#define MENU_IFACE "com.canonical.dbusmenu"
#define WATCHER "org.kde.StatusNotifierWatcher"
#define WATCHER_PATH "/StatusNotifierWatcher"
#define PROPERTIES "org.freedesktop.DBus.Properties"

static pthread_t thread;
static bool running;
static atomic_bool stopping, there;
static atomic_uint chosen;
static atomic_ullong window;
static atomic_bool wants_unused;
static atomic_ullong unused_ms;

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static struct { uint32_t glance, count; char text[256]; } shown = {.text = "SolidPing"}; // under `lock`
static char open_text[64] = "Open", quit_text[64] = "Quit"; // under `lock`
static atomic_uint revision = 1;

// ---- The icon, drawn here: a disc in the colour of the state with a sign or a number, never a colour alone.

static float segment(float x, float y, const float *s) {
    float dx = s[2] - s[0], dy = s[3] - s[1], len = dx * dx + dy * dy;
    float t = len > 0 ? ((x - s[0]) * dx + (y - s[1]) * dy) / len : 0;
    t = t < 0 ? 0 : t > 1 ? 1 : t;
    return hypotf(x - s[0] - t * dx, y - s[1] - t * dy);
}

// Seven segments from (0,0) to (1,2).
static const float SEGMENTS[7][4] = {{0, 0, 1, 0}, {1, 0, 1, 1}, {1, 1, 1, 2}, {0, 2, 1, 2}, {0, 1, 0, 2}, {0, 0, 0, 1}, {0, 1, 1, 1}};
static const uint8_t DIGITS[10] = {0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07, 0x7f, 0x6f};

static int add_digit(float (*out)[4], int n, uint32_t digit, float x, float y, float size) {
    for (int i = 0; i < 7; i++) {
        if (!(DIGITS[digit] >> i & 1)) continue;
        for (int k = 0; k < 4; k++) out[n][k] = (k % 2 ? y : x) + SEGMENTS[i][k] * size;
        n++;
    }
    return n;
}

// ARGB32 in network byte order, in a square of `side` pixels.
static void draw(uint8_t *out, int side, uint32_t glance, uint32_t count) {
    static const uint32_t COLORS[] = {0x5C6B80, 0x2E9E3F, 0xF7C763, 0xFF8639, 0xD93F3C, 0x8A5CD6};
    uint32_t color = COLORS[glance > TRAY_LOST ? 0 : glance];
    uint32_t ink = glance == TRAY_WARNING || glance == TRAY_DEGRADED ? 0x080810 : 0xFFFFFF;
    float s[16][4], width = 0.075f;
    int n = 0;
    if (count > 99) count = 99;
    if (count > 9) {
        n = add_digit(s, n, count / 10, 0.2f, 0.29f, 0.21f);
        n = add_digit(s, n, count % 10, 0.59f, 0.29f, 0.21f);
        width = 0.055f;
    } else if (count > 0) {
        // A 1 has only the right side of its box.
        n = add_digit(s, n, count, count == 1 ? 0.24f : 0.37f, 0.24f, 0.26f);
    } else {
        static const float SIGNS[][2][4] = {
            [TRAY_WAIT] = {{0.35f, 0.5f, 0.35f, 0.5f}, {0.65f, 0.5f, 0.65f, 0.5f}},
            [TRAY_UP] = {{0.29f, 0.52f, 0.44f, 0.67f}, {0.44f, 0.67f, 0.72f, 0.36f}},
            [TRAY_WARNING] = {{0.5f, 0.25f, 0.5f, 0.53f}, {0.5f, 0.74f, 0.5f, 0.74f}},
            [TRAY_DEGRADED] = {{0.5f, 0.25f, 0.5f, 0.53f}, {0.5f, 0.74f, 0.5f, 0.74f}},
            [TRAY_DOWN] = {{0.34f, 0.34f, 0.66f, 0.66f}, {0.66f, 0.34f, 0.34f, 0.66f}},
            [TRAY_LOST] = {{0.3f, 0.5f, 0.7f, 0.5f}, {0.3f, 0.5f, 0.7f, 0.5f}},
        };
        memcpy(s, SIGNS[glance > TRAY_LOST ? 0 : glance], sizeof SIGNS[0]);
        n = 2;
    }
    for (int py = 0; py < side; py++) {
        for (int px = 0; px < side; px++) {
            float x = (px + 0.5f) / side, y = (py + 0.5f) / side, d = 1;
            for (int i = 0; i < n; i++) d = fminf(d, segment(x, y, s[i]));
            float disc = fminf(1, fmaxf(0, (0.48f - hypotf(x - 0.5f, y - 0.5f)) * side + 0.5f));
            float sign = fminf(1, fmaxf(0, (width - d) * side + 0.5f));
            uint8_t *p = out + 4 * (py * side + px);
            p[0] = (uint8_t)(255 * disc);
            for (int c = 0; c < 3; c++) {
                float a = color >> (16 - 8 * c) & 255, b = ink >> (16 - 8 * c) & 255;
                p[c + 1] = (uint8_t)(a + (b - a) * sign);
            }
        }
    }
}

// ---- Writing D-Bus values

typedef DBusMessageIter Iter;

static void put(Iter *it, int type, const void *value) { dbus_message_iter_append_basic(it, type, value); }
static void put_str(Iter *it, const char *s) { put(it, DBUS_TYPE_STRING, &s); }
static void open_in(Iter *it, int type, const char *signature, Iter *sub) {
    dbus_message_iter_open_container(it, type, signature, sub);
}
static void close_in(Iter *it, Iter *sub) { dbus_message_iter_close_container(it, sub); }

static void put_variant(Iter *it, int type, const void *value) {
    char signature[2] = {(char)type, 0};
    Iter v;
    open_in(it, DBUS_TYPE_VARIANT, signature, &v);
    put(&v, type, value);
    close_in(it, &v);
}

static void put_pixmaps(Iter *it) {
    static const int SIDES[] = {22, 44};
    static uint8_t pixels[44 * 44 * 4]; // only on the thread of the tray
    pthread_mutex_lock(&lock);
    uint32_t glance = shown.glance, count = shown.count;
    pthread_mutex_unlock(&lock);
    Iter list;
    open_in(it, DBUS_TYPE_ARRAY, "(iiay)", &list);
    for (int i = 0; i < 2; i++) {
        dbus_int32_t side = SIDES[i];
        const uint8_t *p = pixels;
        draw(pixels, side, glance, count);
        Iter one, bytes;
        open_in(&list, DBUS_TYPE_STRUCT, NULL, &one);
        put(&one, DBUS_TYPE_INT32, &side);
        put(&one, DBUS_TYPE_INT32, &side);
        open_in(&one, DBUS_TYPE_ARRAY, "y", &bytes);
        dbus_message_iter_append_fixed_array(&bytes, DBUS_TYPE_BYTE, &p, side * side * 4);
        close_in(&one, &bytes);
        close_in(&list, &one);
    }
    close_in(it, &list);
}

static void copy_text(char *out) {
    pthread_mutex_lock(&lock);
    memcpy(out, shown.text, sizeof shown.text);
    pthread_mutex_unlock(&lock);
}

// ---- The properties of the item

static const char *const ITEM_PROPERTIES[] = {"Category", "Id", "Title", "Status", "WindowId", "IconName", "IconPixmap",
                                              "OverlayIconName", "AttentionIconName", "ToolTip", "ItemIsMenu", "Menu"};

// Appends the variant, or nothing for an unknown name.
static bool put_item_property(Iter *it, const char *name) {
    const char *s = NULL;
    if (!strcmp(name, "Category")) s = "Communications";
    if (!strcmp(name, "Id")) s = "solidping-display";
    if (!strcmp(name, "Title")) s = "SolidPing Display";
    if (!strcmp(name, "Status")) s = "Active";
    if (!strcmp(name, "IconName") || !strcmp(name, "OverlayIconName") || !strcmp(name, "AttentionIconName")) s = "";
    if (s) {
        put_variant(it, DBUS_TYPE_STRING, &s);
    } else if (!strcmp(name, "WindowId")) {
        put_variant(it, DBUS_TYPE_INT32, &(dbus_int32_t){0});
    } else if (!strcmp(name, "ItemIsMenu")) {
        put_variant(it, DBUS_TYPE_BOOLEAN, &(dbus_bool_t){FALSE});
    } else if (!strcmp(name, "Menu")) {
        put_variant(it, DBUS_TYPE_OBJECT_PATH, &(const char *){MENU_PATH});
    } else if (!strcmp(name, "IconPixmap")) {
        Iter v;
        open_in(it, DBUS_TYPE_VARIANT, "a(iiay)", &v);
        put_pixmaps(&v);
        close_in(it, &v);
    } else if (!strcmp(name, "ToolTip")) {
        char text[sizeof shown.text];
        copy_text(text);
        Iter v, tip, none;
        open_in(it, DBUS_TYPE_VARIANT, "(sa(iiay)ss)", &v);
        open_in(&v, DBUS_TYPE_STRUCT, NULL, &tip);
        put_str(&tip, "");
        open_in(&tip, DBUS_TYPE_ARRAY, "(iiay)", &none);
        close_in(&tip, &none);
        put_str(&tip, "SolidPing");
        put_str(&tip, text);
        close_in(&v, &tip);
        close_in(it, &v);
    } else {
        return false;
    }
    return true;
}

static const char *const MENU_PROPERTIES[] = {"Version", "Status", "TextDirection"};

static bool put_menu_property(Iter *it, const char *name) {
    if (!strcmp(name, "Version")) {
        put_variant(it, DBUS_TYPE_UINT32, &(dbus_uint32_t){3});
    } else if (!strcmp(name, "Status")) {
        put_variant(it, DBUS_TYPE_STRING, &(const char *){"normal"});
    } else if (!strcmp(name, "TextDirection")) {
        put_variant(it, DBUS_TYPE_STRING, &(const char *){"ltr"});
    } else {
        return false;
    }
    return true;
}

// ---- The menu: 0 is the root, 1 the state, 2 a line, 3 Open, 4 Quit

enum { MENU_ROOT, MENU_STATE, MENU_LINE, MENU_OPEN, MENU_QUIT, MENU_COUNT };

static void put_entry(Iter *dict, const char *key, int type, const void *value) {
    Iter e;
    open_in(dict, DBUS_TYPE_DICT_ENTRY, NULL, &e);
    put_str(&e, key);
    put_variant(&e, type, value);
    close_in(dict, &e);
}

static void put_menu_item_properties(Iter *it, int id) {
    Iter dict;
    open_in(it, DBUS_TYPE_ARRAY, "{sv}", &dict);
    char text[sizeof shown.text];
    if (id == MENU_ROOT) put_entry(&dict, "children-display", DBUS_TYPE_STRING, &(const char *){"submenu"});
    if (id == MENU_LINE) put_entry(&dict, "type", DBUS_TYPE_STRING, &(const char *){"separator"});
    if (id == MENU_STATE) {
        copy_text(text);
        put_entry(&dict, "label", DBUS_TYPE_STRING, &(const char *){text});
        put_entry(&dict, "enabled", DBUS_TYPE_BOOLEAN, &(dbus_bool_t){FALSE});
    }
    if (id == MENU_OPEN || id == MENU_QUIT) {
        pthread_mutex_lock(&lock);
        strcpy(text, id == MENU_OPEN ? open_text : quit_text);
        pthread_mutex_unlock(&lock);
        put_entry(&dict, "label", DBUS_TYPE_STRING, &(const char *){text});
    }
    close_in(it, &dict);
}

static void put_menu_item(Iter *it, dbus_int32_t id, bool deep) {
    Iter item, children;
    open_in(it, DBUS_TYPE_STRUCT, NULL, &item);
    put(&item, DBUS_TYPE_INT32, &id);
    put_menu_item_properties(&item, id);
    open_in(&item, DBUS_TYPE_ARRAY, "v", &children);
    for (int child = 1; deep && id == MENU_ROOT && child < MENU_COUNT; child++) {
        Iter v;
        open_in(&children, DBUS_TYPE_VARIANT, "(ia{sv}av)", &v);
        put_menu_item(&v, child, false);
        close_in(&children, &v);
    }
    close_in(&item, &children);
    close_in(it, &item);
}

static void choose(uint32_t what) {
    atomic_store(&chosen, what);
    uint64_t host = atomic_load(&window);
    if (host) blood_ui_post_event(host, TRAY_WAKE_KIND, 0, 0, 0);
}

// One (id, event, data, time), or the four arguments of a message.
static void menu_event(Iter *it) {
    if (dbus_message_iter_get_arg_type(it) != DBUS_TYPE_INT32) return;
    dbus_int32_t id;
    const char *event;
    dbus_message_iter_get_basic(it, &id);
    if (!dbus_message_iter_next(it) || dbus_message_iter_get_arg_type(it) != DBUS_TYPE_STRING) return;
    dbus_message_iter_get_basic(it, &event);
    if (strcmp(event, "clicked")) return;
    if (id == MENU_OPEN) choose(TRAY_OPEN);
    if (id == MENU_QUIT) choose(TRAY_QUIT);
}

static DBusMessage *answer_menu(DBusMessage *m, const char *member) {
    DBusMessage *r = dbus_message_new_method_return(m);
    Iter args, it, list;
    bool has_args = dbus_message_iter_init(m, &args);
    dbus_message_iter_init_append(r, &it);
    if (!strcmp(member, "GetLayout")) {
        dbus_int32_t parent = 0;
        if (has_args && dbus_message_iter_get_arg_type(&args) == DBUS_TYPE_INT32) dbus_message_iter_get_basic(&args, &parent);
        put(&it, DBUS_TYPE_UINT32, &(dbus_uint32_t){atomic_load(&revision)});
        put_menu_item(&it, parent, true);
    } else if (!strcmp(member, "GetGroupProperties")) {
        open_in(&it, DBUS_TYPE_ARRAY, "(ia{sv})", &list);
        for (dbus_int32_t id = 0; id < MENU_COUNT; id++) {
            Iter one;
            open_in(&list, DBUS_TYPE_STRUCT, NULL, &one);
            put(&one, DBUS_TYPE_INT32, &id);
            put_menu_item_properties(&one, id);
            close_in(&list, &one);
        }
        close_in(&it, &list);
    } else if (!strcmp(member, "Event")) {
        if (has_args) menu_event(&args);
    } else if (!strcmp(member, "EventGroup")) {
        if (has_args && dbus_message_iter_get_arg_type(&args) == DBUS_TYPE_ARRAY) {
            Iter events;
            dbus_message_iter_recurse(&args, &events);
            for (; dbus_message_iter_get_arg_type(&events) == DBUS_TYPE_STRUCT; dbus_message_iter_next(&events)) {
                Iter one;
                dbus_message_iter_recurse(&events, &one);
                menu_event(&one);
            }
        }
        open_in(&it, DBUS_TYPE_ARRAY, "i", &list);
        close_in(&it, &list);
    } else if (!strcmp(member, "AboutToShow")) {
        put(&it, DBUS_TYPE_BOOLEAN, &(dbus_bool_t){FALSE});
    } else if (!strcmp(member, "AboutToShowGroup")) {
        for (int i = 0; i < 2; i++) {
            open_in(&it, DBUS_TYPE_ARRAY, "i", &list);
            close_in(&it, &list);
        }
    } else {
        dbus_message_unref(r);
        return NULL;
    }
    return r;
}

static DBusMessage *answer_properties(DBusMessage *m, const char *member, bool menu) {
    const char *iface = "", *name = "";
    DBusMessage *r = dbus_message_new_method_return(m);
    Iter it, dict;
    dbus_message_iter_init_append(r, &it);
    if (!strcmp(member, "GetAll")) {
        const char *const *names = menu ? MENU_PROPERTIES : ITEM_PROPERTIES;
        size_t n = menu ? sizeof MENU_PROPERTIES / sizeof *names : sizeof ITEM_PROPERTIES / sizeof *names;
        open_in(&it, DBUS_TYPE_ARRAY, "{sv}", &dict);
        for (size_t i = 0; i < n; i++) {
            Iter e;
            open_in(&dict, DBUS_TYPE_DICT_ENTRY, NULL, &e);
            put_str(&e, names[i]);
            if (menu) put_menu_property(&e, names[i]);
            else put_item_property(&e, names[i]);
            close_in(&dict, &e);
        }
        close_in(&it, &dict);
        return r;
    }
    if (!strcmp(member, "Get") &&
        dbus_message_get_args(m, NULL, DBUS_TYPE_STRING, &iface, DBUS_TYPE_STRING, &name, DBUS_TYPE_INVALID) &&
        (menu ? put_menu_property(&it, name) : put_item_property(&it, name)))
        return r;
    dbus_message_unref(r);
    return NULL;
}

static const char INTROSPECTION[] =
    "<node><interface name='" ITEM_IFACE "'>"
    "<method name='Activate'><arg type='i' direction='in'/><arg type='i' direction='in'/></method>"
    "<property name='Category' type='s' access='read'/><property name='Id' type='s' access='read'/>"
    "<property name='Title' type='s' access='read'/><property name='Status' type='s' access='read'/>"
    "<property name='IconName' type='s' access='read'/><property name='IconPixmap' type='a(iiay)' access='read'/>"
    "<property name='ToolTip' type='(sa(iiay)ss)' access='read'/><property name='ItemIsMenu' type='b' access='read'/>"
    "<property name='Menu' type='o' access='read'/><signal name='NewIcon'/><signal name='NewToolTip'/>"
    "</interface></node>";

static DBusMessage *answer(DBusMessage *m) {
    const char *path = dbus_message_get_path(m), *member = dbus_message_get_member(m), *iface = dbus_message_get_interface(m);
    bool menu = path && !strcmp(path, MENU_PATH);
    if (!path || !member || (!menu && strcmp(path, ITEM_PATH))) return NULL;
    if (iface && !strcmp(iface, PROPERTIES)) return answer_properties(m, member, menu);
    if (menu) return answer_menu(m, member);
    if (!strcmp(member, "Introspect")) {
        DBusMessage *r = dbus_message_new_method_return(m);
        dbus_message_append_args(r, DBUS_TYPE_STRING, &(const char *){INTROSPECTION}, DBUS_TYPE_INVALID);
        return r;
    }
    if (!strcmp(member, "Activate") || !strcmp(member, "SecondaryActivate")) choose(TRAY_OPEN);
    else if (strcmp(member, "ContextMenu") && strcmp(member, "Scroll")) return NULL;
    return dbus_message_new_method_return(m);
}

// ---- The connection

static void set_there(bool now) {
    if (atomic_exchange(&there, now) != now) {
        uint64_t host = atomic_load(&window);
        if (host) blood_ui_post_event(host, TRAY_WAKE_KIND, 0, 0, 0);
    }
}

// Tells the desktop about the item. False without a tray, or when nothing shows it.
static bool announce(DBusConnection *c, const char *name) {
    DBusMessage *m = dbus_message_new_method_call(WATCHER, WATCHER_PATH, WATCHER, "RegisterStatusNotifierItem");
    dbus_message_append_args(m, DBUS_TYPE_STRING, &name, DBUS_TYPE_INVALID);
    DBusMessage *r = dbus_connection_send_with_reply_and_block(c, m, 2000, NULL);
    dbus_message_unref(m);
    if (!r) return false;
    dbus_message_unref(r);
    m = dbus_message_new_method_call(WATCHER, WATCHER_PATH, PROPERTIES, "Get");
    dbus_message_append_args(m, DBUS_TYPE_STRING, &(const char *){WATCHER}, DBUS_TYPE_STRING,
                             &(const char *){"IsStatusNotifierHostRegistered"}, DBUS_TYPE_INVALID);
    r = dbus_connection_send_with_reply_and_block(c, m, 2000, NULL);
    dbus_message_unref(m);
    dbus_bool_t host = TRUE; // a watcher that does not say is trusted
    Iter it, v;
    if (r && dbus_message_iter_init(r, &it) && dbus_message_iter_get_arg_type(&it) == DBUS_TYPE_VARIANT) {
        dbus_message_iter_recurse(&it, &v);
        if (dbus_message_iter_get_arg_type(&v) == DBUS_TYPE_BOOLEAN) dbus_message_iter_get_basic(&v, &host);
    }
    if (r) dbus_message_unref(r);
    return host;
}

static void signal_out(DBusConnection *c, const char *path, const char *iface, const char *name) {
    DBusMessage *m = dbus_message_new_signal(path, iface, name);
    if (!strcmp(name, "LayoutUpdated"))
        dbus_message_append_args(m, DBUS_TYPE_UINT32, &(dbus_uint32_t){atomic_load(&revision)}, DBUS_TYPE_INT32,
                                 &(dbus_int32_t){0}, DBUS_TYPE_INVALID);
    dbus_connection_send(c, m, NULL);
    dbus_message_unref(m);
}

// Since the last input, from GNOME or from KDE on X11. The other desktops do not say it.
static uint64_t ask_unused(DBusConnection *c) {
    static const char *const ASK[][4] = {
        {"org.gnome.Mutter.IdleMonitor", "/org/gnome/Mutter/IdleMonitor/Core", "org.gnome.Mutter.IdleMonitor", "GetIdletime"},
        {"org.kde.screensaver", "/ScreenSaver", "org.freedesktop.ScreenSaver", "GetSessionIdleTime"},
    };
    for (size_t i = 0; i < sizeof ASK / sizeof *ASK; i++) {
        DBusMessage *m = dbus_message_new_method_call(ASK[i][0], ASK[i][1], ASK[i][2], ASK[i][3]);
        dbus_message_set_auto_start(m, FALSE);
        DBusMessage *r = dbus_connection_send_with_reply_and_block(c, m, 2000, NULL);
        dbus_message_unref(m);
        dbus_uint64_t ms = 0;
        Iter it;
        if (r && dbus_message_iter_init(r, &it)) {
            int type = dbus_message_iter_get_arg_type(&it);
            dbus_uint32_t small = 0;
            if (type == DBUS_TYPE_UINT64) dbus_message_iter_get_basic(&it, &ms);
            if (type == DBUS_TYPE_UINT32) dbus_message_iter_get_basic(&it, &small);
            if (small) ms = small;
        }
        if (r) dbus_message_unref(r);
        if (ms) return ms;
    }
    return 0;
}

static void *serve(void *arg) {
    (void)arg;
    DBusConnection *c = dbus_bus_get_private(DBUS_BUS_SESSION, NULL);
    if (!c) return NULL;
    dbus_connection_set_exit_on_disconnect(c, FALSE);
    char name[64];
    snprintf(name, sizeof name, "org.kde.StatusNotifierItem-%d-1", (int)getpid());
    dbus_bus_request_name(c, name, 0, NULL);
    dbus_bus_add_match(c, "type='signal',interface='org.freedesktop.DBus',member='NameOwnerChanged',arg0='" WATCHER "'", NULL);
    dbus_bus_add_match(c, "type='signal',interface='" WATCHER "'", NULL);
    set_there(announce(c, name));
    unsigned sent = atomic_load(&revision);
    time_t asked = 0;
    while (!atomic_load(&stopping) && dbus_connection_read_write(c, 250)) {
        bool again = false;
        for (DBusMessage *m; (m = dbus_connection_pop_message(c)); dbus_message_unref(m)) {
            if (dbus_message_get_type(m) == DBUS_MESSAGE_TYPE_METHOD_CALL) {
                DBusMessage *r = answer(m);
                if (!r) r = dbus_message_new_error(m, DBUS_ERROR_UNKNOWN_METHOD, "Not here");
                dbus_connection_send(c, r, NULL);
                dbus_message_unref(r);
            } else if (dbus_message_is_signal(m, DBUS_INTERFACE_DBUS, "NameOwnerChanged") ||
                       dbus_message_is_signal(m, WATCHER, "StatusNotifierHostRegistered") ||
                       dbus_message_is_signal(m, WATCHER, "StatusNotifierHostUnregistered")) {
                again = true;
            }
        }
        if (again) set_there(announce(c, name));
        if (atomic_load(&wants_unused) && time(NULL) - asked >= 5) {
            asked = time(NULL);
            atomic_store(&unused_ms, ask_unused(c));
        }
        unsigned now = atomic_load(&revision);
        if (now != sent) {
            sent = now;
            signal_out(c, ITEM_PATH, ITEM_IFACE, "NewIcon");
            signal_out(c, ITEM_PATH, ITEM_IFACE, "NewToolTip");
            signal_out(c, MENU_PATH, MENU_IFACE, "LayoutUpdated");
        }
    }
    set_there(false);
    dbus_connection_flush(c);
    dbus_connection_close(c);
    dbus_connection_unref(c);
    return NULL;
}

void solidping_tray_start(void) {
    dbus_threads_init_default();
    running = !pthread_create(&thread, NULL, serve, NULL);
}

void solidping_tray_stop(void) {
    if (!running) return;
    atomic_store(&window, 0);
    atomic_store(&stopping, true);
    pthread_join(thread, NULL);
    running = false;
}

uint32_t solidping_tray_is_there(void) { return atomic_load(&there); }

static void keep_text(char *out, size_t size, const uint8_t *text, size_t len) {
    if (len >= size) {
        len = size - 1;
        // Not in the middle of a UTF-8 character: D-Bus refuses it.
        while (len > 0 && (text[len] & 0xC0) == 0x80) len--;
    }
    memcpy(out, text, len);
    out[len] = 0;
}

void solidping_tray_show(uint32_t glance, uint32_t count, const uint8_t *text, size_t len) {
    pthread_mutex_lock(&lock);
    shown.glance = glance;
    shown.count = count;
    keep_text(shown.text, sizeof shown.text, text, len);
    pthread_mutex_unlock(&lock);
    atomic_fetch_add(&revision, 1);
}

void solidping_tray_name(const uint8_t *open, size_t open_len, const uint8_t *quit, size_t quit_len) {
    pthread_mutex_lock(&lock);
    keep_text(open_text, sizeof open_text, open, open_len);
    keep_text(quit_text, sizeof quit_text, quit, quit_len);
    pthread_mutex_unlock(&lock);
    atomic_fetch_add(&revision, 1);
}

uint32_t solidping_tray_language(uint32_t n) {
    (void)n;
    return 0;
}

uint32_t solidping_tray_poll(uint64_t host) {
    atomic_store(&window, host);
    return atomic_exchange(&chosen, TRAY_NOTHING);
}

void solidping_tray_hidden(void) {}

uint32_t solidping_tray_muted(void) { return 0; }

uint64_t solidping_tray_unused_ms(void) {
    atomic_store(&wants_unused, true); // the thread of the tray asks, from now on
    return atomic_load(&unused_ms);
}
