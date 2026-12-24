// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > libusbkb > func_00199430.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/copy_scratchpad_render_vectors.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define copy_scratchpad_render_vectors sceVu0CameraMatrix
#include "http/types_5.h"

extern s32 sceVu0UnitMatrix(void *);
extern void sceVu0OuterProduct(s32, s32, s32);
extern void sceVu0Normalize(s32, s32);
extern void sceVu0TransMatrix(void *, void *, s32);
extern void sceVu0InversMatrix(void *, void *);


/* Builds a camera matrix: the grid of 16 numbers that turns positions in the world into positions as the camera sees
   them. The body is Sony's sceVu0CameraMatrix; the name here is ours and is misleading.
   In: `arg0`, the matrix to fill; `arg1`, where the camera is; `arg2`, the direction it looks in; `arg3`, which way is
   up.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/copy_scratchpad_render_vectors.c copy_scratchpad_render_vectors
void copy_scratchpad_render_vectors(int arg0, int arg1, int arg2, int arg3) {
    u8 buffer[16];
    u8 buffer2[16];
    u8 buffer3[32];
    u8 buffer4[16];

    /* Step 1. Start from the "no change" matrix. */
    sceVu0UnitMatrix(buffer);
    /* Step 2. "Sideways" is at right angles to both up and the looking direction. Make it one unit long. */
    sceVu0OuterProduct((int)buffer4, arg3, arg2);
    sceVu0Normalize((int)buffer, (int)buffer4);
    /* Step 3. Make the looking direction one unit long, and work out the true "up" at right angles to it and sideways. */
    sceVu0Normalize((int)buffer3, arg2);
    sceVu0OuterProduct((int)buffer2, (int)buffer3, (int)buffer);
    /* Step 4. Put the camera's position in, then turn the whole thing into its opposite, which is what moves the world
       in front of the camera. */
    sceVu0TransMatrix(buffer, buffer, arg1);
    sceVu0InversMatrix((void *)arg0, buffer);
}
