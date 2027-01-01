# SolidPing Desktop Display (BLOOD experiment)

> **This is an experiment, not a supported SolidPing product.** It tries out [BLOOD](https://blood-lang.org), a language
> that is still pre-alpha, and its native UI. BLOOD's TLS and cryptography have not been audited. Prefer a token you can
> revoke, and do not rely on this window alone to be told about an outage.

The open incidents and failing checks of a [SolidPing](https://solidping.io) organization, live, in a small native
window for macOS and Linux. No browser and no Electron: one 3 MB program.

![Three open incidents, one of them acknowledged](docs/incidents.png)

![All systems operational](docs/clear.png)

![The smallest window: the state, the five counts and the start of the incidents](docs/smallest.png)

![The icon in the tray of a Linux desktop, with its menu](docs/tray.png)

## What it does

- Follows SolidPing's websocket: a change shows at once. It asks every 30 seconds only when the server has live updates disabled.
- Shows the open incidents first, then the checks that are down, degraded, without data or in warning.
- Acknowledges an incident, or takes the acknowledgement back.
- Has an icon in the tray (Linux) or in the menu bar (macOS): the state in colour, and how many incidents nobody
  acknowledged. Its menu opens the window and quits.
- Keeps running there when you close the window. Without a tray, closing the window quits.
- Notifies you of a new incident, also with the window closed. The Dock icon on macOS has the same count.
- Opens an incident or a check in the dashboard when you click it.
- Never shows old news as live: "Reconnecting", then "Not live" after 1 minute and "Server not reached" after 3.
- Counts the seconds since the server last sent something, in the top bar. The number goes back to 0 at least every 25
  seconds (30 without live updates): it proves that the server is there. Settings hides it.
- Speaks English, French, German, Spanish, Italian, Portuguese (Brazil), Polish and Dutch: the language of your computer,
  or the one you choose in Settings.

![The same incidents in French and in Polish](docs/languages.png)

### Websocket debug mode

![The websocket messages below the checks, the newest first](docs/websocket.png)

Turn it on in Settings to see every message of the websocket, sent (↑) and received (↓), with pings and closings. The last
1000 lines are in a list below the checks, the newest first. Start the program from a terminal to have them there too, on
stderr. Your token is in neither. It is off by default, and turning it off forgets the messages.

## Install

Each [release](https://github.com/solidping/desktop-display-blood-exp/releases/latest) has one file per platform:

| Platform | File |
|---|---|
| macOS 15 or newer, Apple silicon | `solidping-display-macos-arm64.tar.gz` |
| Linux, x86-64 | `solidping-display-linux-x86_64.tar.gz` |
| Linux, arm64 | `solidping-display-linux-arm64.tar.gz` |

On Linux, unpack it and run `./solidping-display`. On macOS, unpack it and move `SolidPing Display` to your Applications.
macOS then asks whether it may send notifications: it never does so for a program in a temporary folder.
It is not signed by Apple: if you downloaded it with a browser, macOS refuses to open it until you run
`xattr -dr com.apple.quarantine "/Applications/SolidPing Display.app"`.

Linux needs glibc 2.39 (Ubuntu 24.04, Debian 13), a Vulkan driver, and FreeType, HarfBuzz, Fontconfig, xkbcommon,
Wayland, XCB and D-Bus, which a desktop usually has. Notifications need `notify-send`. The tray icon needs a desktop that
shows them: KDE, Xfce, Cinnamon and others do, GNOME needs the AppIndicator extension (Ubuntu has it).

### Updates

![Version 0.2.0 is installed, with a Restart button](docs/update.png)

The program of a release updates itself. A minute after it starts, then every 24 hours, it looks for a newer release and
puts it in its own place. The new version starts by itself, with the window as it was:

- at once when the window is closed and only the tray icon is there;
- otherwise when nobody has touched the computer for 10 minutes. macOS says it, and on Linux GNOME and KDE on X11. On
  another desktop the window offers to restart until you do, or until you close it.

![The settings, with the list of the languages and the one of the update periods open](docs/settings.png)

Settings shows the version that runs and sets how often to look: every hour, 6, 12, 24, 48 or 96 hours, up to a quarter
longer so that all displays do not ask at the same time, or only when you ask (Manual). "Update now" looks at once, and
restarts on the new version.

It only installs what the release key signed, for your platform and with a higher version, and only after the new program
ran once on your computer and found the update site itself. Otherwise the version you have stays.

`SOLIDPING_DISPLAY_UPDATE=off` turns this off. When you renamed the program or cannot write to its folder, the window only
tells you that there is a new version. A program that you built yourself never updates itself.

## Sign in

Start it, keep `https://solidping.io` or type the address of your own server, and approve the code in your browser. You
can also paste an API token. To move to another server or account later, or to sign out, open Settings.

The settings are in `~/Library/Application Support/SolidPing Display` on macOS and `~/.config/solidping-display` on
Linux, in a file that only you can read. `SOLIDPING_URL` and `SOLIDPING_TOKEN` win over it.

The token field shows the token as you type it: BLOOD's interface kit has no masked field.

## Build

You need [BLOOD](https://blood-lang.org) v0.0.30.

On macOS, with Xcode Command Line Tools 16.3 or newer:

```sh
blood build display.main -o solidping-display
./solidping-display
```

macOS only shows notifications of an application: `scripts/package.sh macos-arm64` makes one, in `dist/`.

On Linux, with Clang 19 or newer, a Vulkan driver and [wgpu-native](https://github.com/gfx-rs/wgpu-native/releases) v29
unpacked in `/usr/local`:

```sh
sudo apt install clang-19 lld-19 libwayland-dev libfreetype-dev libharfbuzz-dev libfontconfig-dev \
  libxkbcommon-dev libxcb1-dev libxcb-randr0-dev libdbus-1-dev mesa-vulkan-drivers
BLOOD_CC=clang-19 blood build display.main -o solidping-display
./solidping-display
```

## License

[AGPL-3.0](LICENSE)
