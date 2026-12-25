// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDFBC0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_NAME_ENTRY_create_by_NID: builds a name entry for a numeric identifier.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDFBC0.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

extern void ERR_put_error(s32, s32, s32, s32, s32);

s32 OBJ_nid2obj(s32);

s32 X509_NAME_ENTRY_create_by_OBJ(s32, s32, s32, s32, s32);

/* Makes one part of a certificate name from a number, a text kind and the text. Out: the part, or 0 with an error
   noted.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDFBC0.c func_00BDFBC0
s32 X509_NAME_ENTRY_create_by_NID(s32 entry, s32 nid, s32 type, s32 bytes, s32 length) {
    s32 object;

    object = OBJ_nid2obj(nid);
    if (object == 0) {
        ERR_put_error(0xB, 0xE4, 0xA3, 0, 0);
        return 0;
    }
    return X509_NAME_ENTRY_create_by_OBJ(entry, object, type, bytes, length);
}
