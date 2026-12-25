// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BF2048_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: the game's own copy of RSA's CMP_ShiftRightByCMPWords (cmp_shl.c has the
   library's), a step of the big-number code. The DNAS check (Sony's disc and network check, run before File 2 goes
   online) uses it inside the RSA sums; the player sees only the check's progress. File 2's copy of netdnas's code;
   the matching C came from Pro Evolution Soccer 6's decomp (the // src: tag). Words such as big number and piece are
   explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

/* Moves a big number down by whole 64-bit pieces (8 bytes each), in place; the lowest pieces are lost, and nothing
   left becomes the value 0. Out: 0. Runs during the DNAS check, inside long division and Montgomery form. Probably
   RSA's CMP_ShiftRightByCMPWords: netdnas's copy has that name, and the same C builds these bytes.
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
