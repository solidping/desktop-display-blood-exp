#!/bin/bash
# Builds the program and packs it: dist/solidping-display-<platform>.tar.gz
# With RELEASE=1, the program knows its platform and updates itself (update.blood).
set -euo pipefail
cd "$(dirname "$0")/.."
platform=$(scripts/platform.sh)
rm -rf dist
mkdir -p dist/pack
if [ "${RELEASE:-}" = 1 ]; then
  cp update.blood dist/update.orig
  trap 'cp dist/update.orig update.blood && rm dist/update.orig' EXIT
  sed "s/^const PLATFORM: str = \"\"$/const PLATFORM: str = \"$platform\"/" dist/update.orig > update.blood
  grep -q "^const PLATFORM: str = \"$platform\"$" update.blood
fi
blood build display.main -o dist/solidping-display
if [[ $platform == macos-* ]]; then
  # macOS only accepts notifications from an application.
  app="dist/pack/SolidPing Display.app/Contents"
  mkdir -p "$app/MacOS" "$app/Resources" dist/icon.iconset
  mv dist/solidping-display "$app/MacOS/"
  sed "s/VERSION/$(sed -n 's/^    version: "\(.*\)".*/\1/p' package.blood)/" native/Info.plist > "$app/Info.plist"
  for size in 16 32 128 256; do
    sips -z $size $size native/icon.png --out "dist/icon.iconset/icon_${size}x$size.png" > /dev/null
    sips -z $((size * 2)) $((size * 2)) native/icon.png --out "dist/icon.iconset/icon_${size}x$size@2x.png" > /dev/null
  done
  iconutil -c icns dist/icon.iconset -o "$app/Resources/icon.icns"
  rm -r dist/icon.iconset
  # Not a signature of Apple: it only gives the application an identity on this computer.
  codesign --force --sign - "dist/pack/SolidPing Display.app"
else
  mv dist/solidping-display dist/pack/
fi
cp LICENSE README.md dist/pack/
(cd dist/pack && tar czf "../solidping-display-$platform.tar.gz" *)
rm -r dist/pack
