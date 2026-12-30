#!/bin/bash
# Installs on a GitHub runner what a build needs, at the versions of toolchain.env.
# `setup.sh blood` installs BLOOD alone.
set -euo pipefail
cd "$(dirname "$0")/.."
# shellcheck source=toolchain.env
source toolchain.env

platform=$(scripts/platform.sh)
key=${platform//-/_}

# download URL SHA256 FILE
download() {
  curl -fsSL --retry 3 -o "$3" "$1"
  echo "$2  $3" | shasum -a 256 -c
}

version=BLOOD_VERSION_$key sum=BLOOD_SHA256_$key
download "https://github.com/anomalyco/blood/releases/download/${!version}/blood-${!version#v}-$platform.tar.gz" \
  "${!sum}" /tmp/blood.tar.gz
mkdir -p "$HOME/blood"
tar xzf /tmp/blood.tar.gz -C "$HOME/blood"
echo "$HOME/blood" >> "$GITHUB_PATH"

[[ ${1:-} == blood || $platform == macos-* ]] && exit 0

sudo apt-get update -q
sudo apt-get install -qy clang-19 lld-19 libwayland-dev libfreetype-dev libharfbuzz-dev libfontconfig-dev \
  libxkbcommon-dev libxcb1-dev libxcb-randr0-dev libdbus-1-dev
echo BLOOD_CC=clang-19 >> "$GITHUB_ENV"
version=WGPU_VERSION_$key sum=WGPU_SHA256_$key
arch=${platform#linux-}
download "https://github.com/gfx-rs/wgpu-native/releases/download/${!version}/wgpu-linux-${arch/arm64/aarch64}-release.zip" \
  "${!sum}" /tmp/wgpu.zip
# Without the shared library, the static one goes into the program: nothing to install next to it.
sudo unzip -qo /tmp/wgpu.zip 'include/*' 'lib/libwgpu_native.a' -d /usr/local
