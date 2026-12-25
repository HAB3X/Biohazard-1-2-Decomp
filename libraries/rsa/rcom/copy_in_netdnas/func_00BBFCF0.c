// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BBFCF0.c */
/* netdnas: frees one named value. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "ssl/netdnas_sslc.h"

/* Frees a named value: its bytes, when the value owns them (mark 2), and the record itself, when the library made it
   (mark 1). Probably SSL-C's R_EITEM_free (SSL-C is RSA's secure-connection library): its instructions are the same as
   the routine of that name in NETHTTP.BIN, the game's secure web program. It keeps its address name because the game's
   symbol list already gives that name to the NETHTTP.BIN copy.
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBFCF0.c func_00BBFCF0
void func_006EFCA8(SslcEitem *item) {
    if ((item->flags & 2) && item->data) {
        func_006F0A40(item->data);
    }
    if (item->flags & 1) {
        func_006F0A40(item);
    }
}
