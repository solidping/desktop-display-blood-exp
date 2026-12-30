#!/bin/sh
# Prints the platform of this computer, as in the names of the release files.
case "$(uname -s)-$(uname -m)" in
  Linux-x86_64) echo linux-x86_64 ;;
  Linux-aarch64) echo linux-arm64 ;;
  Darwin-arm64) echo macos-arm64 ;;
  *) echo "No build for $(uname -s) $(uname -m)" >&2; exit 1 ;;
esac
