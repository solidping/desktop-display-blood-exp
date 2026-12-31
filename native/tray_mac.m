#import <AppKit/AppKit.h>
#import <UserNotifications/UserNotifications.h>
#include <stdatomic.h>
#include "tray.h"

@interface SolidPingTray : NSObject
@property(strong) NSStatusItem *item;
@property(strong) NSMenuItem *line;
@property(strong) NSMenuItem *openItem;
@property(strong) NSMenuItem *quitItem;
@property BOOL hidden;
@property uint32_t chosen;
@property uint64_t host;
@end

@implementation SolidPingTray
- (void)choose:(uint32_t)what {
    self.chosen = what;
    if (self.host) blood_ui_post_event(self.host, TRAY_WAKE_KIND, 0, 0, 0);
}
- (void)open:(id)sender { (void)sender; [self choose:TRAY_OPEN]; }
- (void)quit:(id)sender { (void)sender; [self choose:TRAY_QUIT]; }
// The Dock icon was clicked while the window was hidden.
- (void)active:(NSNotification *)note {
    (void)note;
    if (self.hidden) [self choose:TRAY_OPEN];
}
@end

static SolidPingTray *tray;
static atomic_bool muted;

// At the start, so that the first outage does not wait for an answer.
static void ask_for_notifications(void) {
    // Outside an application, asking ends the program.
    if (!NSBundle.mainBundle.bundleIdentifier) return;
    UNAuthorizationOptions what = UNAuthorizationOptionAlert | UNAuthorizationOptionSound | UNAuthorizationOptionBadge;
    [UNUserNotificationCenter.currentNotificationCenter requestAuthorizationWithOptions:what
                                                                      completionHandler:^(BOOL granted, NSError *error) {
        if (granted || !error) return;
        [UNUserNotificationCenter.currentNotificationCenter getNotificationSettingsWithCompletionHandler:^(UNNotificationSettings *now) {
            // Still undecided: nobody was asked. A user who said no is not told again.
            if (now.authorizationStatus == UNAuthorizationStatusNotDetermined) atomic_store(&muted, true);
        }];
    }];
}

void solidping_tray_start(void) {
    @autoreleasepool {
        tray = [SolidPingTray new];
        tray.item = [NSStatusBar.systemStatusBar statusItemWithLength:NSVariableStatusItemLength];
        tray.item.button.imagePosition = NSImageLeading;
        NSMenu *menu = [NSMenu new];
        menu.autoenablesItems = NO;
        tray.line = [menu addItemWithTitle:@"SolidPing" action:nil keyEquivalent:@""];
        tray.line.enabled = NO;
        [menu addItem:NSMenuItem.separatorItem];
        tray.openItem = [menu addItemWithTitle:@"Open" action:@selector(open:) keyEquivalent:@""];
        tray.openItem.target = tray;
        tray.quitItem = [menu addItemWithTitle:@"Quit" action:@selector(quit:) keyEquivalent:@""];
        tray.quitItem.target = tray;
        tray.item.menu = menu;
        [NSNotificationCenter.defaultCenter addObserver:tray selector:@selector(active:)
                                                   name:NSApplicationDidBecomeActiveNotification object:nil];
        ask_for_notifications();
    }
}

void solidping_tray_stop(void) {
    @autoreleasepool {
        if (!tray) return;
        [NSNotificationCenter.defaultCenter removeObserver:tray];
        [NSStatusBar.systemStatusBar removeStatusItem:tray.item];
        tray = nil;
    }
}

uint32_t solidping_tray_is_there(void) { return tray != nil; }

void solidping_tray_show(uint32_t glance, uint32_t count, const uint8_t *text, size_t len) {
    @autoreleasepool {
        if (!tray) return;
        NSString *said = [[NSString alloc] initWithBytes:text length:len encoding:NSUTF8StringEncoding] ?: @"SolidPing";
        NSString *name = @"arrow.clockwise.circle";
        NSColor *color = NSColor.secondaryLabelColor;
        switch (glance) {
            case TRAY_UP: name = @"checkmark.circle.fill"; color = NSColor.systemGreenColor; break;
            case TRAY_WARNING: name = @"exclamationmark.triangle.fill"; color = NSColor.systemYellowColor; break;
            case TRAY_DEGRADED: name = @"exclamationmark.triangle.fill"; color = NSColor.systemOrangeColor; break;
            case TRAY_DOWN: name = @"xmark.circle.fill"; color = NSColor.systemRedColor; break;
            case TRAY_LOST: name = @"minus.circle.fill"; color = NSColor.systemPurpleColor; break;
            default: break;
        }
        NSImage *image = [NSImage imageWithSystemSymbolName:name accessibilityDescription:said];
        image = [image imageWithSymbolConfiguration:[NSImageSymbolConfiguration configurationWithHierarchicalColor:color]];
        image.template = NO;
        tray.item.button.image = image;
        tray.item.button.title = count ? [NSString stringWithFormat:@"%u", count] : @"";
        tray.item.button.toolTip = said;
        tray.line.title = said;
    }
}

void solidping_tray_name(const uint8_t *open, size_t open_len, const uint8_t *quit, size_t quit_len) {
    @autoreleasepool {
        if (!tray) return;
        tray.openItem.title = [[NSString alloc] initWithBytes:open length:open_len encoding:NSUTF8StringEncoding] ?: @"Open";
        tray.quitItem.title = [[NSString alloc] initWithBytes:quit length:quit_len encoding:NSUTF8StringEncoding] ?: @"Quit";
    }
}

uint32_t solidping_tray_language(uint32_t n) {
    @autoreleasepool {
        NSArray<NSString *> *all = NSLocale.preferredLanguages;
        if (n >= all.count) return 0;
        // Three letters are a language without texts here: "fil" is not "fi".
        NSString *code = [all[n] componentsSeparatedByString:@"-"].firstObject;
        if (code.length != 2) return 1;
        return ((uint32_t)[code characterAtIndex:0] << 8) | [code characterAtIndex:1];
    }
}

uint32_t solidping_tray_poll(uint64_t host) {
    if (!tray) return TRAY_NOTHING;
    tray.host = host;
    uint32_t chosen = tray.chosen;
    tray.chosen = TRAY_NOTHING;
    if (chosen == TRAY_OPEN) tray.hidden = NO;
    return chosen;
}

void solidping_tray_hidden(void) {
    if (!tray) return;
    tray.hidden = YES;
    // The application before this one becomes active again, and a click in the Dock is then seen by `active:`.
    [NSApp hide:nil];
}

uint32_t solidping_tray_muted(void) { return atomic_load(&muted); }

uint64_t solidping_tray_unused_ms(void) {
    double s = CGEventSourceSecondsSinceLastEventType(kCGEventSourceStateHIDSystemState, kCGAnyInputEventType);
    return s > 0 ? (uint64_t)(s * 1000) : 0;
}
