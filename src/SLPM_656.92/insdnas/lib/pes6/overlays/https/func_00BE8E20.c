// cc: ee-gcc2.96 -O2 -G0
/* insdnas: points at a BER element's unsigned INTEGER without its leading zero bytes; empty or negative is an error.
   File 2's insdnas copy of netdnas's code. */

#include "netdnas_bsafe.h"

/* likely: BERDecodeUnsignedIntPointer (high; the same C as netdnas's BERDecodeUnsignedIntPointer builds these bytes;
   name held: apply_names refuses a name the game's C already defines) */
// src: PES6 src/overlays/https/func_00BE8E20.c func_00BE8E20
s32 func_006B88E0(const BER_ELEMENT *item, ITEM *out) {
    *out = item->content;
    if (!out->len || (out->data[0] & 0x80)) {
        return BER_ERR_INPUT_DATA;
    }
    while (out->len && !out->data[0]) {
        ++out->data;
        --out->len;
    }
    return 0;
}
