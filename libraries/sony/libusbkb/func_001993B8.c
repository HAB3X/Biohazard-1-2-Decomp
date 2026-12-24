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


/* Turns a matrix (a 4-by-4 table of numbers that says how to turn and place a 3D object) by three angles, one about
   each axis: first about Z, then Y, then X. The body is Sony's sceVu0RotMatrix (see libraries/sony/libvu0).
   In: `arg0`, where the answer goes; `arg1`, the matrix to turn; `arg2`, the three angles (X at 0, Y 4 bytes in, Z 8
   bytes in). The first call shows only the angle: `arg0` and `arg1` stay in the processor's first two input places,
   so sceVu0RotMatrixZ receives them unseen. The next two calls turn the answer again in place. M2C_UNK is the
   translating tool's mark for a type it could not work out.
   Out: nothing; the answer is in `arg0`.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/sceVu0RotMatrix.c sceVu0RotMatrix
void sceVu0RotMatrix(s32 arg0, M2C_UNK arg1, void *arg2) {
    sceVu0RotMatrixZ(M2C_FIELD(arg2, f32 *, 8));
    sceVu0RotMatrixY(arg0, arg0, M2C_FIELD(arg2, f32 *, 4));
    sceVu0RotMatrixX(arg0, arg0, M2C_FIELD(arg2, f32 *, 0));
}
