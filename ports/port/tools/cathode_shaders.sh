#!/bin/sh
# cathode_shaders.sh: Cathode's programs (port/render/cathode, nativeshvc's, unchanged) and rd_cathode.vert into
# rd_cathode_shaders.h, SPIR-V for the SDL GPU renderer. Their textures go to SDL GPU's places on the way: a fragment
# program's samplers are set 2, its uniforms set 3, and its five textures (nativeshvc's 2, 3, 4, 11 and 12) are 0 to 4.
# Run from ports/ after changing them, and commit the header. Needs glslc (the Vulkan SDK or shaderc) and spirv-val.
set -e
R=port/render
OUT=$R/rd_cathode_shaders.h
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT
for f in "$R"/cathode/*.glsl "$R"/cathode/*.frag; do
    sed -e 's/layout(std140, binding = 0) uniform D/layout(std140, set = 3, binding = 0) uniform D/' \
        -e 's/layout(binding = 2) uniform sampler2D/layout(set = 2, binding = 0) uniform sampler2D/' \
        -e 's/layout(binding = 3) uniform sampler2D/layout(set = 2, binding = 1) uniform sampler2D/' \
        -e 's/layout(binding = 4) uniform sampler2D/layout(set = 2, binding = 2) uniform sampler2D/' \
        -e 's/layout(binding = 11) uniform sampler2D/layout(set = 2, binding = 3) uniform sampler2D/' \
        -e 's/layout(binding = 12) uniform sampler2D/layout(set = 2, binding = 4) uniform sampler2D/' \
        "$f" > "$TMP/$(basename "$f")"
done
if grep -n 'layout(binding' "$TMP"/*; then
    echo "cathode_shaders.sh: a binding with no place in SDL GPU" >&2
    exit 1
fi
glslc -fshader-stage=vert --target-env=vulkan1.0 -O "$R/rd_cathode.vert" -o "$TMP/vert.spv"
spirv-val --target-env vulkan1.0 "$TMP/vert.spv"
for p in lines glass gun beam screen tube scan; do
    glslc -fshader-stage=frag --target-env=vulkan1.0 -O -I "$TMP" "$TMP/$p.frag" -o "$TMP/$p.spv"
    spirv-val --target-env vulkan1.0 "$TMP/$p.spv"
done

array() {
    echo "static const unsigned char $1[] = {"
    od -An -v -tu1 "$2" | sed 's/  */ /g; s/^ //; s/ $//; s/ /, /g; s/$/,/; s/^/    /'
    echo "};"
}

{
    echo "/* rd_cathode_shaders.h  Cathode's programs (port/render/cathode), built by port/tools/cathode_shaders.sh with glslc: do"
    echo "   not edit */"
    echo
    array rd_cathode_vert_spirv "$TMP/vert.spv"
    for p in lines glass gun beam screen tube scan; do
        echo
        array "rd_cathode_${p}_spirv" "$TMP/$p.spv"
    done
} > "$OUT"
echo "$OUT"
