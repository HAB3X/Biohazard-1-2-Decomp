// cc: ee-gcc2.96 -O2 -G0
/* main: library code (overlays/https). */
#define func_00BF4F60 MWSFSFX_SetOutBufSize
#include "pes6/https/decode_context.h"

// src: PES6 src/overlays/https/func_00BF4F48.c func_00BF4F48
s32 func_00161318(MethodAllocations *state, u32 size, void *data) {
    return func_00BF4F60(state, size, data, 0);
}
