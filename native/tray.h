// The icon in the menu bar of macOS (tray_mac.m) or in the tray of a Linux desktop (tray_linux.c), for tray.blood.
#pragma once
#include <stddef.h>
#include <stdint.h>

// What the icon shows. The order is that of `Glance` in tray.blood.
enum { TRAY_WAIT, TRAY_UP, TRAY_WARNING, TRAY_DEGRADED, TRAY_DOWN, TRAY_LOST };
// What the user chose in it.
enum { TRAY_NOTHING, TRAY_OPEN, TRAY_QUIT };

// From BLOOD's window library, callable from any thread: ends the wait of the window's loop.
uint64_t blood_ui_post_event(uint64_t host, uint64_t kind, uint64_t mods, int64_t a, int64_t b);
enum { TRAY_WAKE_KIND = 0x4003 };

// All of these are called on the window's thread.
void solidping_tray_start(void);
void solidping_tray_stop(void);
// Whether the user can see the icon now.
uint32_t solidping_tray_is_there(void);
// `count` is what waits for the user, `text` the sentence that goes with it.
void solidping_tray_show(uint32_t glance, uint32_t count, const uint8_t *text, size_t len);
// The two lines of the menu, in the language of the user.
void solidping_tray_name(const uint8_t *open, size_t open_len, const uint8_t *quit, size_t quit_len);
// The nth language that the user prefers, as its two letters ("fr" is 0x6672). 0 after the last one, and always on
// Linux, where the environment says it. Works before the start.
uint32_t solidping_tray_language(uint32_t n);
// The next choice of the user. `host` is the window to wake for the next one.
uint32_t solidping_tray_poll(uint64_t host);
// The window was hidden.
void solidping_tray_hidden(void);
// Whether macOS refuses the notifications of this application, wherever the user would allow them. Always 0 on Linux.
uint32_t solidping_tray_muted(void);
// How long nobody has touched the keyboard or the mouse of this computer. 0 when the system does not say.
uint64_t solidping_tray_unused_ms(void);
