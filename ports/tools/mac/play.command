#!/bin/sh
# starts CvS2 on a Mac: the program for its CPU, from this folder
cd "$(dirname "$0")" || exit 1
xattr -dr com.apple.quarantine . 2> /dev/null
if [ "$(sysctl -n hw.optional.arm64 2> /dev/null)" = 1 ]; then p=cvs2-arm64; else p=cvs2-intel; fi
if [ -f SNKGD_SL.BIN ]; then set -- --arcade "$PWD" "$@"; fi
exec "./$p" "$@"
