// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BB9180.c */
/* netdnas: writes a list of packed values out as bytes. The words these comments use are explained in
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "ssl/netdnas_sslc.h"

extern u64 func_006D21B8(void *items);                                             /* BER_ITEMS_recalc_length */
extern s32 func_006D17C0(void *items, void *output, u64 *written, u64 capacity);   /* BER_ITEMS_encode */

/* Writes a key job's packed values (each a kind number, a length and its bytes, some holding others) out as bytes.
   First works out the total length and gives it to the caller; with no output space given it stops there. Out: 0 when
   it worked, else an error number. Probably SSL-C's OP_CTX_encode (SSL-C is RSA's secure-connection library): its
   instructions are the same as the routine of that name in NETHTTP.BIN, the game's secure web program. It keeps its
   address name because the game's symbol list already gives that name to the NETHTTP.BIN copy.
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB9180.c func_00BB9180
s32 func_006E9170(void *context, void *output, u64 *written, u64 capacity) {
    SslcOpCtx *writer = context;
    u64 length = func_006D21B8(writer->unk10);

    if (written) {
        *written = length;
    }
    if (!output) {
        return 0;
    }
    return func_006D17C0(writer->unk10, output, written, capacity);
}
