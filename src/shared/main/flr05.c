/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/fl/flr05.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */

#include "mh1/types.h"
extern u8 flPs2State[];
#define PS2S(T, o) (*(T *)(flPs2State + (o)))
f32 floorf(f32);
f32 powf(f32, f32);
void flQuatSetRot(f32 *, f32);

// src: MH1 0x00179B80
void flPS2CheckUV(s16 *a, u16 *u, u16 *v) {
    if (a[0xD] < *u) {
        *u = a[0xD];
    }
    if (a[0xE] < *v) {
        *v = a[0xE];
    }
}
int flPS2ConvScreenX(int x);

// src: MH1 0x00179BE0
int flPS2ConvScreenY(int y) {
    y = (s16)(y - PS2S(s16, 0x3B0));
    if (PS2S(s32, 4) == 0) {
        y = (s16)(y >> 1);
    }
    return y;
}
f32 flPS2ConvScreenFX(f32 x);

// src: MH1 0x00179C40
f32 flPS2ConvScreenFY(f32 y) {
    y = y - (f32)PS2S(s32, 0x3B0);
    if (PS2S(s32, 4) == 0) {
        y = y * 0.5f;
    }
    return y;
}
f32 flPS2ConvScreenFZ(f32 z);
