#!/bin/sh
# usage: tools/linux-arm/build.sh VERSION OUTDIR [INSTALLDIR]
# The PC build for 32-bit ARM Linux (armhf) in Dockerfile's toolchain (build-linux-arm): OUTDIR/cvs2 and its SDL3 in
# OUTDIR/lib. With INSTALLDIR, the absolute folder the game will be in on the device, for a system with no 32-bit
# libraries (its kernel must still run 32-bit programs): OUTDIR/lib also gets glibc, Mesa and ALSA, and the program is
# set to load them, and their loader, from INSTALLDIR/lib. CVS2_DECOMP: the decompilation (default: the tree around
# ports/).
set -eu
v=${1:?usage: build.sh VERSION OUTDIR [INSTALLDIR]} out=${2:?usage: build.sh VERSION OUTDIR [INSTALLDIR]} dir=${3:-}
port=$(cd "$(dirname "$0")/../.." && pwd)
dec=$(cd "${CVS2_DECOMP:-$port/..}" && pwd)
case $dir in "" | /*) ;; *) echo "build.sh: INSTALLDIR is an absolute path" >&2; exit 1 ;; esac
mkdir -p "$out"
out=$(cd "$out" && pwd)
docker build -q -t cvs2-linux-armhf "$port/tools/linux-arm" > /dev/null
docker run --rm -i -v "$port:/port" -v "$dec:/decomp:ro" -v "$out:/out" -e V="$v" -e DIR="$dir" -w /port \
    cvs2-linux-armhf sh -eu << 'EOF'
cmake -S . -B build-linux-arm -G Ninja -DCMAKE_TOOLCHAIN_FILE=/opt/armhf.cmake -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_PREFIX_PATH=/opt/sdl3 -DCVS2_DECOMP=/decomp -DCVS2_VERSION="$V" > /dev/null
ninja -C build-linux-arm cvs2
rm -rf /out/lib
mkdir -p /out/lib
cp build-linux-arm/cvs2 /out/
if [ -z "$DIR" ]; then
    cp -L /opt/sdl3/lib/libSDL3.so.0 /out/lib/
    patchelf --set-rpath '$ORIGIN/lib' /out/cvs2
    exit
fi
sys=/usr/lib/arm-linux-gnueabihf
# a file into lib, and what it needs, and what that needs
add() {
    [ -e "/out/lib/${1##*/}" ] && return
    cp -L "$1" /out/lib/
    needs "$1"
}
needs() {
    for n in $(arm-linux-gnueabihf-readelf -d "$1" | sed -n 's/.*(NEEDED).*\[\(.*\)\]/\1/p'); do
        if [ "$n" = libSDL3.so.0 ]; then add "/opt/sdl3/lib/$n"; else add "$sys/$n"; fi
    done
}
needs /out/cvs2
# loaded at run time
for n in libGL.so.1 libEGL.so.1 libEGL_mesa.so.0 libGLX_mesa.so.0 libGLESv2.so.2 libgbm.so.1 libdrm.so.2 libasound.so.2; do
    add "$sys/$n"
done
cp -L "$sys/ld-linux-armhf.so.3" /out/lib/
mkdir /out/lib/dri /out/lib/gbm
cp -L "$sys"/dri/*_dri.so /out/lib/dri/
cp -L "$sys/gbm/dri_gbm.so" /out/lib/gbm/
for f in /out/lib/dri/*.so /out/lib/gbm/*.so; do needs "$f"; done
printf '{"file_format_version":"1.0.0","ICD":{"library_path":"%s/lib/libEGL_mesa.so.0"}}\n' "$DIR" > /out/lib/egl_mesa.json
# DT_RPATH, not DT_RUNPATH: only that one is also searched for what the libraries load
patchelf --force-rpath --set-rpath "$DIR/lib" --set-interpreter "$DIR/lib/ld-linux-armhf.so.3" /out/cvs2
EOF
ls -l "$out"
