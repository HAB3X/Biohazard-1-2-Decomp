// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BB91F8.c */
/* netdnas: reads packed bytes into a key job's list of values. The words these comments use are explained in
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "ssl/netdnas_sslc.h"

extern s32 func_006D2378(s32 *stack, void *buffer, s32 length, s32 mode); /* BER_parse */

/* Reads packed bytes (values stored as a kind number, a length and their bytes) into a key job's list of values. When
   the reading moved the list to new memory, it keeps a note of the old place. Out: 0 when it worked, else an error
   number. Probably SSL-C's OP_CTX_decode (SSL-C is RSA's secure-connection library): its instructions are the same as
   the routine of that name in NETHTTP.BIN, the game's secure web program. It keeps its address name because the game's
   symbol list already gives that name to the NETHTTP.BIN copy.
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB91F8.c func_00BB91F8
s32 func_006E91E8(SslcOpCtx *op, void *buffer, s32 length, s32 mode) {
    s32 before = op->unk08;
    s32 result = func_006D2378(&op->unk08, buffer, length, mode);
    if (result == 0 && before != op->unk08) {
        op->unkD0 = before;
    }
    return result;
}
