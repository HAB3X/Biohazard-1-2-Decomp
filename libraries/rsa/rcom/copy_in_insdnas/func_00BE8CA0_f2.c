// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BE8CA0_f2.c */
/* insdnas: reads a two-byte INTEGER and requires it to equal the expected value. File 2's insdnas copy of netdnas's
   code.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_006B85C8(const BER_ELEMENT *item, u16 *out); /* BERDecodeUint2, held by netdnas's copy */

/* Reads a packed 16-bit number and checks it equals an expected value. Out: 0, or an error when it differs. This is
   the copy inside the game's DNAS program (the disc and network check), which carries its own copy of the library.
   likely: BERConstraintUint2 (high; the same C as netdnas's BERConstraintUint2 builds these bytes; that copy has
   the name)
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BE8CA0.c func_00BE8CA0
s32 func_006B8760(const BER_ELEMENT *item, const u16 *expected) {
    u16 number;
    s32 status = func_006B85C8(item, &number);

    if (status) {
        return status;
    }
    return number == *expected ? 0 : BER_ERR_INPUT_DATA;
}
