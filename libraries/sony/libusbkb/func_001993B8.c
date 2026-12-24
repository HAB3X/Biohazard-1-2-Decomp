// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > libusbkb > func_001993B8.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_001993B8.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "http/m2c.h"

M2C_UNK sceVu0RotMatrixZ(f32);
M2C_UNK sceVu0RotMatrixX(s32, s32, f32);
M2C_UNK sceVu0RotMatrixY(s32, s32, f32);


/* Turns a matrix by three angles, one about each axis. The body is Sony's sceVu0RotMatrix (see libraries/sony/libvu0).
   In: `arg0`, the matrix, turned in place; `arg2`, the three angles.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/sceVu0RotMatrix.c sceVu0RotMatrix
void sceVu0RotMatrix(s32 arg0, M2C_UNK arg1, void *arg2) {
    sceVu0RotMatrixZ(M2C_FIELD(arg2, f32 *, 8));
    sceVu0RotMatrixY(arg0, arg0, M2C_FIELD(arg2, f32 *, 4));
    sceVu0RotMatrixX(arg0, arg0, M2C_FIELD(arg2, f32 *, 0));
}
