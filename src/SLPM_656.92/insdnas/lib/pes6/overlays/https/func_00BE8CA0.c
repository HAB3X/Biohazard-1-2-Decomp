// cc: ee-gcc2.96 -O2 -G0
/* insdnas: reads a two-byte INTEGER and requires it to equal the expected value. File 2's insdnas copy of netdnas's
   code. */

#include "netdnas_bsafe.h"

extern s32 func_006B85C8(const BER_ELEMENT *item, u16 *out); /* BERDecodeUint2, held by netdnas's copy */

/* likely: BERConstraintUint2 (high; the same C as netdnas's BERConstraintUint2 builds these bytes; name held:
   apply_names refuses a name the game's C already defines) */
// src: PES6 src/overlays/https/func_00BE8CA0.c func_00BE8CA0
s32 func_006B8760(const BER_ELEMENT *item, const u16 *expected) {
    u16 number;
    s32 status = func_006B85C8(item, &number);

    if (status) {
        return status;
    }
    return number == *expected ? 0 : BER_ERR_INPUT_DATA;
}
