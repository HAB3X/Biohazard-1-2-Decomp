// cc: ee-gcc2.9-991111 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BA19E0 func_006D2378
#include "pes6/types.h"

typedef struct {
    u8 reserved00[8];
    s32 value;
    u8 reserved0c[0xc4];
    s32 previous;
} BufferOperation;

extern s32 func_00BA19E0(s32 *value, void *buffer, s32 length, s32 mode);

// src: PES6 src/overlays/https/func_00BB91F8.c func_00BB91F8
s32 func_006E91E8(BufferOperation *op, void *buffer, s32 length, s32 mode) {
    s32 before = op->value;
    s32 result = func_00BA19E0(&op->value, buffer, length, mode);
    if (result == 0 && before != op->value)
        op->previous = before;
    return result;
}
