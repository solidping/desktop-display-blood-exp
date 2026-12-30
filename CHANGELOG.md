# Changelog

## [0.1.1](https://github.com/solidping/desktop-display-blood-exp/compare/v0.1.0...v0.1.1) (2026-12-30)


### Bug Fixes

* make a release when BLOOD or wgpu-native is upgraded ([#7](https://github.com/solidping/desktop-display-blood-exp/issues/7)) ([92f7af9](https://github.com/solidping/desktop-display-blood-exp/commit/92f7af981987bcf82d58a301906d0f705df9136a))

## 0.1.0 (2026-12-30)


First release of the SolidPing desktop display, an experiment written in [BLOOD](https://blood-lang.org).


### Features

* **Live display:** the open incidents and failing checks of a SolidPing organization in a native window for macOS and Linux. Changes show at once, and incidents can be acknowledged from the window ([45c5702](https://github.com/solidping/desktop-display-blood-exp/commit/45c5702c3a38448b7cffcf961d748b2795a09005))
* **Programs to download:** each release has one for Linux x86-64, Linux arm64 and macOS on Apple silicon ([#2](https://github.com/solidping/desktop-display-blood-exp/issues/2)) ([4dd2036](https://github.com/solidping/desktop-display-blood-exp/commit/4dd2036f093f96e76d1ad67a11cc24aa52db57a4))
* **Tray and menu bar icon:** it shows the state in colour and the number of unacknowledged incidents. With the window closed, the display keeps running there and still notifies ([#2](https://github.com/solidping/desktop-display-blood-exp/issues/2)) ([4dd2036](https://github.com/solidping/desktop-display-blood-exp/commit/4dd2036f093f96e76d1ad67a11cc24aa52db57a4))
* **Automatic updates:** the program installs newer signed releases by itself, then offers to restart. `SOLIDPING_DISPLAY_UPDATE=off` turns this off ([#2](https://github.com/solidping/desktop-display-blood-exp/issues/2)) ([4dd2036](https://github.com/solidping/desktop-display-blood-exp/commit/4dd2036f093f96e76d1ad67a11cc24aa52db57a4))
* **Settings:** change the server, sign in to another account, or sign out ([#2](https://github.com/solidping/desktop-display-blood-exp/issues/2)) ([4dd2036](https://github.com/solidping/desktop-display-blood-exp/commit/4dd2036f093f96e76d1ad67a11cc24aa52db57a4))


### Bug Fixes

* Failures are reported on stderr instead of being dropped ([b4108b4](https://github.com/solidping/desktop-display-blood-exp/commit/b4108b4b4cfda40cbd60661760fbe36fe02cee7b))
