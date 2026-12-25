// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BB9180.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). The library reads and writes keys
   with a tiny script language of its own (OP): a script is a list of numbered steps with stores for numbers, jumps and
   sums, and a script-runner record holds one run: its list of packed values, its stores and the steps it may use.
   Packing writes each value as a kind number, its length, then its bytes.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB9180.c.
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

s32 BER_ITEMS_encode(s32, s32, s64 *, s32);

s64 BER_ITEMS_recalc_length(s32);

/* Writes a script-runner record's tree of packed values out as bytes. First works out the total length and gives it to
   the caller; with no output place given it stops there. Out: 0 when it worked, else an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB9180.c func_00BB9180
s32 OP_CTX_encode(void *ctx, s32 out, s64 *outLength, s32 outSize) {
    s64 length;

    length = BER_ITEMS_recalc_length(((OpCtx *)ctx)->items);
    if (outLength != NULL) {
        *outLength = length;
    }
    if (out == 0) {
        return 0;
    }
    return BER_ITEMS_encode(((OpCtx *)ctx)->items, out, outLength, outSize);
}
