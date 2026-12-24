// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BF2048_f2.c */
/* insdnas: shifts a multiprecision integer right by whole words; an emptied value becomes one zero word. File 2's
   insdnas copy of netdnas's code.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

/* likely: CMP_ShiftRightByCMPWords (high; the same C as netdnas's CMP_ShiftRightByCMPWords builds these bytes; that
   copy has the name) */
/* Moves a big number down by whole 64-bit pieces, in place; nothing left becomes the value 0. Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BF2048.c func_00BF2048
s32 func_006C1B08(s32 count, CMPInt *x) {
    x->length -= count;
    if (x->length > 0) {
        T_memmove(x->value, x->value + count, x->length * 8);
        return 0;
    }
    x->length = 1;
    x->value[0] = 0;
    return 0;
}
