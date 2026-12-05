// cc: ee-gcc2.96 -O2 -G0
/* main: library code (overlays/https). */
#define func_00BB1F50 ADXB_GetBlkLen
#include "pes6/https/hmac_state.h"

// src: PES6 src/overlays/https/func_00BB5A30.c func_00BB5A30
void func_0012D4B0(HmacContext *context, const u8 *data, int length) {
    func_00BB1F50(context->working, data, length);
}
