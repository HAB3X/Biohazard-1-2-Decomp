// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > libusbkb > func_001993B8.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_001993B8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_001991C0 sceVu0RotMatrixZ
#define func_00199268 sceVu0RotMatrixX
#define func_00199310 sceVu0RotMatrixY
#define func_001993B8 sceVu0RotMatrix
#include "http/m2c.h"

M2C_UNK func_001991C0(f32);
M2C_UNK func_00199268(s32, s32, f32);
M2C_UNK func_00199310(s32, s32, f32);


/* Turns a matrix by three angles, one about each axis. The body is Sony's sceVu0RotMatrix (see libraries/sony/libvu0).
   In: `arg0`, the matrix, turned in place; `arg2`, the three angles.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/func_001993B8.c func_001993B8
void func_001993B8(s32 arg0, M2C_UNK arg1, void *arg2) {
    func_001991C0(M2C_FIELD(arg2, f32 *, 8));
    func_00199310(arg0, arg0, M2C_FIELD(arg2, f32 *, 4));
    func_00199268(arg0, arg0, M2C_FIELD(arg2, f32 *, 0));
}
