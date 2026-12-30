# SolidPing Desktop Display (BLOOD experiment)

> **This is an experiment, not a supported SolidPing product.** It tries out [BLOOD](https://blood-lang.org), a language
> that is still pre-alpha, and its native UI. BLOOD's TLS and cryptography have not been audited. Prefer a token you can
> revoke, and do not rely on this window alone to be told about an outage.

The open incidents and failing checks of a [SolidPing](https://solidping.io) organization, live, in a small native
window for macOS and Linux. No browser and no Electron: one 3 MB program.

![Two open incidents](docs/incidents.png)

## What it does

- Follows SolidPing's websocket: a change shows at once. It asks every 30 seconds only when the server has live updates disabled.
- Shows the open incidents first, then the checks that are down, degraded, without data or in warning.
- Acknowledges an incident, or takes the acknowledgement back.
- Notifies you of a new incident (`notify-send` on Linux; on macOS only from an application bundle, which this
  repository does not build yet). The Dock icon on macOS counts the incidents nobody acknowledged.
- Opens an incident or a check in the dashboard when you click it.
- Never shows old news as live: "Reconnecting", then "Not live" after 1 minute and "Server not reached" after 3.

## Install

Each [release](https://github.com/solidping/desktop-display-blood-exp/releases/latest) has one file per platform:

| Platform | File |
|---|---|
| macOS 15 or newer, Apple silicon | `solidping-display-macos-arm64.tar.gz` |
| Linux, x86-64 | `solidping-display-linux-x86_64.tar.gz` |
| Linux, arm64 | `solidping-display-linux-arm64.tar.gz` |

Unpack it and run `./solidping-display`. The program is not signed by Apple: if you downloaded it with a browser, macOS
refuses to open it until you run `xattr -d com.apple.quarantine solidping-display`.

Linux needs glibc 2.39 (Ubuntu 24.04, Debian 13), a Vulkan driver, and FreeType, HarfBuzz, Fontconfig, xkbcommon,
Wayland and XCB, which a desktop usually has.

### Updates

![Version 0.2.0 is installed, with a Restart button](docs/update.png)

The program of a release updates itself: a minute after it starts, then once a day, it looks for a newer release and puts
it in its own place. The window then offers to restart; otherwise the new version runs the next time you start it. It
only installs what the release key signed, for your platform and with a higher version, and only after the new program ran
once on your computer.

`SOLIDPING_DISPLAY_UPDATE=off` turns this off. When the program is in a folder that you cannot write to, the window only
tells you that there is a new version. A program that you built yourself never updates itself.

## Sign in

Start it, keep `https://solidping.io` or type the address of your own server, and approve the code in your browser. You
can also paste an API token.

The settings are in `~/Library/Application Support/SolidPing Display` on macOS and `~/.config/solidping-display` on
Linux, in a file that only you can read. `SOLIDPING_URL` and `SOLIDPING_TOKEN` win over it.

The token field shows the token as you type it: BLOOD's interface kit has no masked field.

## Build

You need [BLOOD](https://blood-lang.org) v0.0.27.

On macOS, with Xcode Command Line Tools 16.3 or newer:

```sh
blood build display.main -o solidping-display
./solidping-display
```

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
