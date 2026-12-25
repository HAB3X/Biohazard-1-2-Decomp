// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BBFA58.c */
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

/* Makes an empty named-value record (24 bytes, all 0) and marks it as made by the library (mark 1), so freeing it frees
   the record too. Out: the record, or nothing when memory runs out.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBFA58.c func_00BBFA58
s32 *R_EITEM_new(void) {
    s32 *item;

    item = R_malloc(0x18);
    if (item == NULL) {
        return NULL;
    }
    memset_call(item, 0, 0x18);
    ((REitem *)item)->flags = 1;
    return item;
}
