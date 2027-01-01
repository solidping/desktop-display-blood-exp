# AGENTS.md

Agent instructions for every coding agent. `CLAUDE.md` is a one-line `@AGENTS.md` stub: edit this file.

An experiment, not a supported product: desktop display of SolidPing (`../solidping`) for macOS and Linux, written in [BLOOD](https://blood-lang.org) with its
native UI. It shows what `../esp32-display` shows: keep the rules of `docs/ui.md` there (green only while the
server is heard, a colour always with an icon and a word, incidents above failing checks).

## Layout

- `link.blood`: the task that follows the websocket. A message says what changed, `api.blood` reads it again.
- `wire.blood`: the websocket debug mode, its lines and where its list is. `trace` in `link.blood` feeds it: a new message sent or received goes through it.
- `actions.blood`: the task for what the user asks (acknowledge, sign in, open a link), and `on_message`.
- `state.blood`: what the tasks and the window share, behind one mutex. `model.blood`: incidents and checks.
- `view.blood`: the screens of the window. `look.blood`: its colours, icons, logo and controls. An icon is drawn there, never a
  system symbol: Linux has none.
- `main.blood`: the loop that copies the shared state when its version moved.
- `strings.blood`: every text the user reads, one column for each language of `../esp32-display`, and the choice of the language.
- `tray.blood`: the icon in the tray or the menu bar, drawn by `native/tray_linux.c` (D-Bus, on its own thread) and
  `native/tray_mac.m`. `native/Info.plist` and `icon.png` make the macOS application (`scripts/package.sh`).
- `settings.blood`: the settings file. `update.blood`: the task that installs new releases.

## Rules

- The websocket is the way news arrives. Polling is only for a server without live updates.
- The window's thread never waits: anything that talks to the server or starts a program is in a task.
- Only `WakeSys` may call the window from a task.
- Every change of `World` raises `version`, or the window does not draw it. A task checks `epoch` before it writes: the
  user may have signed out since.
- The token is in the settings file (mode 0600) and nowhere else: never logged, never in an address.
- Never break `update.blood`, the names of the release files or the format of `update-<platform>.json` (`scripts/sign.mjs`): programs
  in use could no longer update. TLS is not audited: only the signature decides what is installed.
- The version in use runs the new one with `--version` and `--check-updates` before it installs it, and starts it with
  `--resume <JSON>` (`Resume` in `state.blood`): keep all three, and give a new field of `Resume` or of the settings file a default.
- Every screen works in the smallest window (`MIN_WIDTH`, `MIN_HEIGHT` in `state.blood`), in every language: scroll what is taller.
- A window never appears or vanishes in front of somebody: `may_restart` decides when a new version starts by itself.
- Closing the window hides it only while the tray icon is there. When the tray goes away, the window comes back: never leave
  a program that the user can neither see nor quit.
- The macOS bundle id and the path of the program inside the application never change: updates and notifications rely on both.
- A text for the user is a `Word` of `strings.blood` in every language, with the words of the dashboard (`web/dash0/src/locales`)
  and of `ui/strings.def` in `../esp32-display`. A task keeps a `Phrase`, never a sentence: the language can change after it.
  Look at the window in German, French and Polish after a change. Messages on stderr stay in English.
- To add a language: a column in `texts`, `Lang` and `LANGS`, and `CFBundleLocalizations` in `native/Info.plist`.
- No dependency outside those shipped with BLOOD, and libdbus on Linux.
- Never name a real company: use `acme`. PR titles are conventional commits.

## Commands

The BLOOD version of `toolchain.env` exactly: the language still changes at each release. `blood guide` is its manual.

- `blood check`, `blood lint`, `blood test`: run all three before a push.
- `blood build display.main -o solidping-display`. On Linux with `BLOOD_CC=clang-19` and the libraries of `README.md`.
- Try it on a server in test mode: `SOLIDPING_URL=http://localhost:4000 SOLIDPING_TOKEN=pat_... ./solidping-display`.

## Versions and releases

- `toolchain.env` holds the BLOOD and wgpu-native versions, with checksums. Renovate updates them, and the `lock` job of
  `ci.yml` then writes `package.lock` on its branch, `renovate/blood`. Minor and patch updates merge by themselves once CI is green.
  CI opens neither a window nor a TLS connection: try both before the next release. A red BLOOD PR needs code changes: read
  `share/migrations/UPGRADE.md` of the new BLOOD and fix the code on that branch.
- `.github/workflows/build.yml` builds every platform, for CI and for `publish.yml`, which publishes Linux and macOS apart: a macOS runner can take long.
- Releasing: merge the `chore(release): vX.Y.Z` PR of release-please. Never set the version by hand.
  Every program in use installs that version within a day, so try it on a real desktop first.
- `UPDATE_KEY` (repository secret, and gopass `github/desktop-display-blood-exp/update-key`) signs the releases. Its public half is in
  `update.blood`: with another key, the programs in use refuse every update.
