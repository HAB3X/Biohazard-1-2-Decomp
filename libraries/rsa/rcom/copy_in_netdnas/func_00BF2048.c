// cc: ee-gcc2.96 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BF2048.c */
/* netdnas: shifts a multiprecision integer right by whole words; an emptied value becomes one zero word.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Moves a big number down by whole 64-bit pieces, in place; nothing left becomes the value 0. Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BF2048.c func_00BF2048
s32 CMP_ShiftRightByCMPWords(s32 count, CMPInt *x) {
    x->length -= count;
    if (x->length > 0) {
        T_memmove(x->value, x->value + count, x->length * 8);
        return 0;
    }
    x->length = 1;
    x->value[0] = 0;
    return 0;
}
