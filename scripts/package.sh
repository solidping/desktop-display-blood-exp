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
blood build display.main -o dist/pack/solidping-display
cp LICENSE README.md dist/pack/
tar czf "dist/solidping-display-$platform.tar.gz" -C dist/pack solidping-display LICENSE README.md
rm -r dist/pack
