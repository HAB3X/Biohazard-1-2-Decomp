/* Capcom's flPS2: keeping a UV inside a texture, and screen y to GS y (the screen's y offset, halved in field mode).
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/fl/flr05.c. */
#include "system.h"

/* Limits a texture's U and V extent to the size stored in its record. */
// src: MH1 0x00179B80
void flPS2CheckUV(s16 *a, u16 *u, u16 *v) {
    if (a[0xD] < *u) {
        *u = a[0xD];
    }
    if (a[0xE] < *v) {
        *v = a[0xE];
    }
}

/* Converts a screen y coordinate to the display's line, halving it for interlaced fields. */
// src: MH1 0x00179BE0
int flPS2ConvScreenY(int y) {
    /* the low half of the screen's y offset */
    y = (s16)(y - *(s16 *)&flPs2State.unk3B0);
    if (flPs2State.field == 0) {
        y = (s16)(y >> 1);
    }
    return y;
}

/* Converts a floating-point screen y coordinate to the display's line, halving it for interlaced fields. */
// src: MH1 0x00179C40
f32 flPS2ConvScreenFY(f32 y) {
    y = y - (f32)flPs2State.unk3B0;
    if (flPs2State.field == 0) {
        y = y * 0.5f;
    }
    return y;
}
