// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BB9120.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). The library reads and writes keys
   with a tiny script language of its own (OP): a script is a list of numbered steps with stores for numbers, jumps and
   sums, and a script-runner record holds one run: its list of packed values, its stores and the steps it may use.
   Packing writes each value as a kind number, its length, then its bytes.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB9120.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

/* a coding operation's context, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ s32 items; /* the BER items serialising writes */
    /* 0x14 */ char unk_14[0x1C];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ char unk_34[0x9C];
    /* 0xD0 */ s32 unk_D0; /* where parsing stood before its last move */
} OpCtx;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
s32 memset_call(s32 *, s32, s32) __asm__("memset");

extern s32 memset_call(s32 *, s32, s32);

extern void BER_ITEMS_SK_init(void *, s32, s32, s32);

M2C_UNK BER_ITEMS_SK_free(void *);

/* Empties a script-runner record for its next use: frees its list of packed values and starts an empty one, clears its
   run count, clears its note of where reading last moved the list (-1: none), and clears its 128 bytes of number
   stores.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB9120.c func_00BB9120
void OP_CTX_reset(void *ctx) {
    void *itemStack;

    itemStack = ctx + 8;
    BER_ITEMS_SK_free(itemStack);
    BER_ITEMS_SK_init(itemStack, 0, 0, 0);
    ((OpCtx *)ctx)->unk_30 = 0;
    ((OpCtx *)ctx)->unk_D0 = -1;
    memset_call(ctx + 0x48, 0, 0x80);
}
