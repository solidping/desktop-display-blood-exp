# Changelog

## [0.11.0](https://github.com/solidping/desktop-display-blood-exp/compare/v0.10.0...v0.11.0) (2027-01-01)


### Features

* **New look:** the whole window takes the colours of the SolidPing dashboard, with the same icons on macOS and Linux. What the program does is unchanged ([#31](https://github.com/solidping/desktop-display-blood-exp/issues/31)) ([16be306](https://github.com/solidping/desktop-display-blood-exp/commit/16be3066afa6a405dda64c6fedf10bbc460c83f9))
* **Board:** the five counts share one card, under a bar that shows their proportions. Incidents and checks are grouped lists, with the durations in their own column. An incident that nobody acknowledged stands out, an acknowledged one goes quiet. In a wide window the content no longer stretches ([#31](https://github.com/solidping/desktop-display-blood-exp/issues/31)) ([16be306](https://github.com/solidping/desktop-display-blood-exp/commit/16be3066afa6a405dda64c6fedf10bbc460c83f9))
* **Settings and sign-in:** the settings are in three cards, with switches instead of Off / On buttons. The sign-in form is centred, with the code in its own box, and scrolls when it is taller than the window ([#31](https://github.com/solidping/desktop-display-blood-exp/issues/31)) ([16be306](https://github.com/solidping/desktop-display-blood-exp/commit/16be3066afa6a405dda64c6fedf10bbc460c83f9))


### Bug Fixes

* **Dependencies:** the program is built with BLOOD 0.0.30 ([#25](https://github.com/solidping/desktop-display-blood-exp/issues/25)) ([21154a8](https://github.com/solidping/desktop-display-blood-exp/commit/21154a8c47785b3e9cb082ecb0e6e86afe08b26b))

## [0.10.0](https://github.com/solidping/desktop-display-blood-exp/compare/v0.9.0...v0.10.0) (2027-01-01)


### Features

* **Ready for SolidPing 0.82:** the program asks for the changes of the checks by the names that the coming server 0.82 uses. That server refuses the names that version 0.9.0 sends, so update the program before the server. Nothing changes with the servers released so far ([#27](https://github.com/solidping/desktop-display-blood-exp/issues/27)) ([53cc1ff](https://github.com/solidping/desktop-display-blood-exp/commit/53cc1ffcd57766eaf4114904dafc0857bf1f7849))

## [0.9.0](https://github.com/solidping/desktop-display-blood-exp/compare/v0.8.0...v0.9.0) (2026-12-31)


### Features

* **Much less traffic:** the program no longer receives a message each time a check runs, only when a check is created, edited, deleted or changes status. With 60 checks that run every minute, 5 minutes without any change take 128 bytes instead of 30 KB. It also reads everything again once an hour instead of every 5 minutes. This needs version 0.10.0 of the program and a SolidPing server 0.82 or later; with an older server, nothing changes ([#24](https://github.com/solidping/desktop-display-blood-exp/issues/24)) ([4cd4966](https://github.com/solidping/desktop-display-blood-exp/commit/4cd49667fb02311c21804d2a29bd8717515942fe))

## [0.8.0](https://github.com/solidping/desktop-display-blood-exp/compare/v0.7.0...v0.8.0) (2026-12-31)


### Features

* **Websocket debug mode:** a new switch in Settings, off by default, shows every message sent and received in a list below the checks, the newest first, with pings and closings. It keeps the last 1000 lines and also writes them on stderr. Your token is in neither, and turning the mode off forgets the messages ([#22](https://github.com/solidping/desktop-display-blood-exp/issues/22)) ([b3273c9](https://github.com/solidping/desktop-display-blood-exp/commit/b3273c938a83099cf1ab153a2e28eb6521691e71))

## [0.7.0](https://github.com/solidping/desktop-display-blood-exp/compare/v0.6.0...v0.7.0) (2026-12-31)


### Features

* **Smaller top bar:** it takes 31 px instead of 55, with the same content ([#20](https://github.com/solidping/desktop-display-blood-exp/issues/20)) ([640a9eb](https://github.com/solidping/desktop-display-blood-exp/commit/640a9ebf5f4da0bad982fba4313fccdae3ccca33))
* **Minimum window size:** the window cannot be made smaller than 542 x 302, where the state and the five counts show without scrolling. A window that an older version left smaller opens at the minimum after the update ([#20](https://github.com/solidping/desktop-display-blood-exp/issues/20)) ([640a9eb](https://github.com/solidping/desktop-display-blood-exp/commit/640a9ebf5f4da0bad982fba4313fccdae3ccca33))
* **Count labels:** they are a bit smaller and always on one line. In a narrow window they broke mid-word in German, French, Spanish, Portuguese, Polish and Dutch ([#20](https://github.com/solidping/desktop-display-blood-exp/issues/20)) ([640a9eb](https://github.com/solidping/desktop-display-blood-exp/commit/640a9ebf5f4da0bad982fba4313fccdae3ccca33))
* **Sign-in:** the screen scrolls when the window is too low for it ([#20](https://github.com/solidping/desktop-display-blood-exp/issues/20)) ([640a9eb](https://github.com/solidping/desktop-display-blood-exp/commit/640a9ebf5f4da0bad982fba4313fccdae3ccca33))

## [0.6.0](https://github.com/solidping/desktop-display-blood-exp/compare/v0.5.0...v0.6.0) (2026-12-31)


### Features

* **Drop-down lists in Settings:** the language and the update frequency are each chosen on one line, in a list that replaces the rows of buttons. In an open list, the up and down arrows change the choice, and Enter or Escape closes it ([#18](https://github.com/solidping/desktop-display-blood-exp/issues/18)) ([cd8dbfc](https://github.com/solidping/desktop-display-blood-exp/commit/cd8dbfc1f13dac32ea1cee9e06bab0b719d9456a))

## [0.5.0](https://github.com/solidping/desktop-display-blood-exp/compare/v0.4.0...v0.5.0) (2026-12-31)


### Features

* **Eight languages:** the window, the notifications, the tray menu and the errors are in English, French, German, Spanish, Italian, Portuguese (Brazil), Polish or Dutch. The program follows the language of the computer. Names, regions and reasons stay as the server sends them ([#16](https://github.com/solidping/desktop-display-blood-exp/issues/16)) ([249c882](https://github.com/solidping/desktop-display-blood-exp/commit/249c882ea943377511a356b8cb07d14316279868))
* **Choice of the language:** Settings has a choice that wins over the language of the computer. It applies at once and is saved ([#16](https://github.com/solidping/desktop-display-blood-exp/issues/16)) ([249c882](https://github.com/solidping/desktop-display-blood-exp/commit/249c882ea943377511a356b8cb07d14316279868))

## [0.4.0](https://github.com/solidping/desktop-display-blood-exp/compare/v0.3.0...v0.4.0) (2026-12-30)


### Features

* **Settings under the top bar:** the state, the organization, the last contact and Dashboard stay in sight while Settings is open, and Back takes the place of the Settings button. Showing or hiding the last contact is visible at once in the bar ([#14](https://github.com/solidping/desktop-display-blood-exp/issues/14)) ([8e09844](https://github.com/solidping/desktop-display-blood-exp/commit/8e098445609408a860d937145dba2830656ef539))
* **Sign out:** the button is now next to the server you are signed in to, at the top of Settings ([#14](https://github.com/solidping/desktop-display-blood-exp/issues/14)) ([8e09844](https://github.com/solidping/desktop-display-blood-exp/commit/8e098445609408a860d937145dba2830656ef539))

## [0.3.0](https://github.com/solidping/desktop-display-blood-exp/compare/v0.2.0...v0.3.0) (2026-12-30)


### Features

* **Last contact:** the top bar counts the seconds since the server last sent something. The number goes back to 0 at least every 30 seconds while the server is there, and gives way to "Not live" after 60 seconds of silence. It is on by default, and Settings can hide it ([#11](https://github.com/solidping/desktop-display-blood-exp/issues/11)) ([569239f](https://github.com/solidping/desktop-display-blood-exp/commit/569239f5fb6a839f07d4d52142e48705d850c3b6))
* **Taller window:** it opens at 760 x 740 instead of 760 x 640, so that Settings fits without scrolling ([#11](https://github.com/solidping/desktop-display-blood-exp/issues/11)) ([569239f](https://github.com/solidping/desktop-display-blood-exp/commit/569239f5fb6a839f07d4d52142e48705d850c3b6))

## [0.2.0](https://github.com/solidping/desktop-display-blood-exp/compare/v0.1.1...v0.2.0) (2026-12-30)


### Features

* **Restart by itself:** after an update, the program restarts on the new version at once when its window is closed, otherwise after 10 minutes without anybody at the computer. The window keeps its size, and an incident that opens during the restart still notifies. On Linux desktops other than GNOME, and KDE on X11, an open window keeps the Restart button instead ([#9](https://github.com/solidping/desktop-display-blood-exp/issues/9)) ([5c84a38](https://github.com/solidping/desktop-display-blood-exp/commit/5c84a38fee8967d86a3dbd9e7264089da26a1cde))
* **Update frequency:** choose in Settings between manual updates and every 1, 6, 12, 24 (default), 48 or 96 hours. "Update now" looks for a new version at once, says how it went, and restarts on it ([#9](https://github.com/solidping/desktop-display-blood-exp/issues/9)) ([5c84a38](https://github.com/solidping/desktop-display-blood-exp/commit/5c84a38fee8967d86a3dbd9e7264089da26a1cde))
* **Version:** it is shown in Settings, under the board and on the sign-in screen ([#9](https://github.com/solidping/desktop-display-blood-exp/issues/9)) ([5c84a38](https://github.com/solidping/desktop-display-blood-exp/commit/5c84a38fee8967d86a3dbd9e7264089da26a1cde))
* **Safer updates:** a new version is installed only after it has reached the update site itself, so that it can be replaced in turn ([#9](https://github.com/solidping/desktop-display-blood-exp/issues/9)) ([5c84a38](https://github.com/solidping/desktop-display-blood-exp/commit/5c84a38fee8967d86a3dbd9e7264089da26a1cde))

## [0.1.1](https://github.com/solidping/desktop-display-blood-exp/compare/v0.1.0...v0.1.1) (2026-12-30)


### Bug Fixes

* **BLOOD v0.0.28:** the programs are built with the new version of BLOOD and of its interface kit. From now on, each upgrade of BLOOD or wgpu-native makes a release, so programs in use receive it through automatic updates ([#4](https://github.com/solidping/desktop-display-blood-exp/issues/4), [#7](https://github.com/solidping/desktop-display-blood-exp/issues/7)) ([52a1577](https://github.com/solidping/desktop-display-blood-exp/commit/52a15774eee22e12d7cd7de59d745262cda0fe44), [92f7af9](https://github.com/solidping/desktop-display-blood-exp/commit/92f7af981987bcf82d58a301906d0f705df9136a))
* **Linux programs:** they are published as soon as they are built, without waiting for the macOS one ([#6](https://github.com/solidping/desktop-display-blood-exp/issues/6)) ([79d08eb](https://github.com/solidping/desktop-display-blood-exp/commit/79d08eb6e9b69b074994c5b787c7db55a2ac0047))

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
