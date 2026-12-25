// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BBFBC8.c */
/* netdnas: copies one named value. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "ssl/netdnas_sslc.h"

extern s32 func_006EFA70(SslcEitem *item, s32 key1, s32 key2, void *data, u32 length, u32 flags); /* R_EITEM_set */

/* Copies one named value (a record of two name numbers, a kind and some bytes) into another record. The bytes are
   copied too when either side is marked as owning its bytes (mark 2); otherwise the new record points at the same
   bytes. Out: 0 when it worked, else an error number. Probably SSL-C's R_EITEM_copy (SSL-C is RSA's secure-connection
   library): its instructions are the same as the routine of that name in NETHTTP.BIN, the game's secure web program. It
   keeps its address name because the game's symbol list already gives that name to the NETHTTP.BIN copy.
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBFBC8.c func_00BBFBC8
s32 func_006EFB80(SslcEitem *destination, const SslcEitem *source, u32 flags) {
    u32 copy = (source->flags & 2) || (flags & 2) ? 2 : 0;
    s32 status;

    status = func_006EFA70(destination, source->key1, source->key2, source->data, source->length, copy);
    destination->type = source->type;
    return status;
}
