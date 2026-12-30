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

## Sign in

Start it, keep `https://solidping.io` or type the address of your own server, and approve the code in your browser. You
can also paste an API token.

The settings are in `~/Library/Application Support/SolidPing Display` on macOS and `~/.config/solidping-display` on
Linux, in a file that only you can read. `SOLIDPING_URL` and `SOLIDPING_TOKEN` win over it.

The token field shows the token as you type it: BLOOD's interface kit has no masked field.

## Build

You need [BLOOD](https://blood-lang.org) 0.0.26.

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
