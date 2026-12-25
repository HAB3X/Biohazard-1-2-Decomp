// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BBFA58_1.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). A named value is a record of two
   name numbers, a kind and some bytes; the library keeps the numbers of a key this way.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBFA58.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

/* R_EITEM, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ s32 flags; /* 1: allocated */
} REitem;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
s32 memset_call(s32 *, s32, s32) __asm__("memset");

extern s32 memset_call(s32 *, s32, s32);

s32 *R_malloc(M2C_UNK);

/* Makes an empty list of named values. Its code is the same as R_EITEM_new's: one empty 24-byte record, marked as made
   by the library (mark 1); the library uses this record as the start of the list. Out: the record, or nothing when
   memory runs out.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBFA58.c func_00BBFA58
s32 *R_EITEMS_new(void) {
    s32 *items;

    items = R_malloc(0x18);
    if (items == NULL) {
        return NULL;
    }
    memset_call(items, 0, 0x18);
    ((REitem *)items)->flags = 1;
    return items;
}
