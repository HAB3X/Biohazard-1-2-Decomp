// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > libvu0 > func_00199430.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/copy_scratchpad_render_vectors.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "http/types_5.h"

extern s32 sceVu0UnitMatrix(void *);
extern void sceVu0OuterProduct(s32, s32, s32);
extern void sceVu0Normalize(s32, s32);
extern void sceVu0TransMatrix(void *, void *, s32);
extern void sceVu0InversMatrix(void *, void *);

/* Builds a camera matrix: the grid of 16 numbers that turns positions in the world into positions as the camera sees
   them. No C file calls it; it sits in this folder only because the donor kept it beside the keyboard files.
   In: `m`, the matrix to fill; `pos`, where the camera is; `look`, the direction it looks in; `up`, which way is up
   (each a row of four numbers). Name: from Monster Hunter's symbol table (the donor's name for it,
   copy_scratchpad_render_vectors, is dropped); the body is Sony's libvu0 function.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/copy_scratchpad_render_vectors.c copy_scratchpad_render_vectors
void sceVu0CameraMatrix(int m, int pos, int look, int up) {
    /* The matrix's four rows are three pieces of working memory that sit one after another, so together they form
       one grid (the code relies on that order): row 0 is "sideways", row 1 "true up", rows 2 and 3 "forward" and then
       the camera's position. `cross` is a spare row for working out sideways. */
    u8 side[16];
    u8 trueUp[16];
    u8 forward[32];
    u8 cross[16];

    /* Step 1. Start from the "no change" matrix. */
    sceVu0UnitMatrix(side);
    /* Step 2. "Sideways" is at right angles to both up and the looking direction. Make it one unit long. */
    sceVu0OuterProduct((int)cross, up, look);
    sceVu0Normalize((int)side, (int)cross);
    /* Step 3. Make the looking direction one unit long; the true "up" is at right angles to it and to sideways. */
    sceVu0Normalize((int)forward, look);
    sceVu0OuterProduct((int)trueUp, (int)forward, (int)side);
    /* Step 4. Put the camera's position in, then turn the whole thing into its opposite, which is what moves the world
       in front of the camera. */
    sceVu0TransMatrix(side, side, pos);
    sceVu0InversMatrix((void *)m, side);
}
