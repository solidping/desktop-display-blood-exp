#!/bin/bash
# Builds the program and packs it: dist/solidping-display-<platform>.tar.gz
set -euo pipefail
cd "$(dirname "$0")/.."
platform=$(scripts/platform.sh)
rm -rf dist
mkdir -p dist/pack
blood build display.main -o dist/pack/solidping-display
cp LICENSE README.md dist/pack/
tar czf "dist/solidping-display-$platform.tar.gz" -C dist/pack solidping-display LICENSE README.md
rm -r dist/pack
