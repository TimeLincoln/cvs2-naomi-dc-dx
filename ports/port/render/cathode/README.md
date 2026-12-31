# Cathode

Cathode, the slot-mask television of nativeshvc, by Jeffrey Wilbur:
https://github.com/jeff-strutb/nativeshvc (`src/render/shaders/cathode`, commit 4bd8899).

    nativeshvc: a native Super Nintendo for decompiled games
    Copyright (C) 2026 Jeffrey Wilbur

    This program is free software: you can redistribute it and/or modify it under the terms of
    the GNU Affero General Public License as published by the Free Software Foundation, version 3
    of the License.

The files here are its programs as they are there, unchanged. `port/tools/cathode_shaders.sh` compiles them to SPIR-V
for the SDL GPU renderer (`port/render/rd_cathode_shaders.h`), giving their textures and their uniforms SDL GPU's
places as it goes. `port/render/rd_cathode.c` runs them on the game's finished frame, as nativeshvc's
`src/engine/cathode.c` does on its scene.

CvS2 sends Cathode a finished frame, not a Super Nintendo's layers, so the programs that look for dithers in them
(veil, weave, wave, woven, dots, video) and what a game lays over its scene (laid) are not here.
