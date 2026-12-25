// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BBFD50.c */
/* netdnas: makes an empty named value. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "ssl/netdnas_sslc.h"

extern void *memset(void *destination, int fill, u32 size);

/* Makes an empty named-value record (two name numbers, a kind and some bytes, all 0), marked as made by the library
   (mark 1) so that freeing it frees the record too. Out: the record, or 0 when memory runs out. Probably SSL-C's
   R_EITEM_new (SSL-C is RSA's secure-connection library): its instructions are the same as the routine of that name in
   NETHTTP.BIN, the game's secure web program, where routines with the same instructions are told apart by their order,
   which is the same here. It keeps its address name because the game's symbol list already gives that name to the
   NETHTTP.BIN copy.
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBFD50.c func_00BBFD50
SslcEitem *func_006EFA10(void) {
    SslcEitem *record = func_006F09F0(sizeof(*record));

    if (!record) {
        return 0;
    }
    memset(record, 0, sizeof(*record));
    record->flags = 1;
    return record;
}
