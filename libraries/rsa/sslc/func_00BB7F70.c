// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB7F70.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   OBJ_cleanup: frees every object added at run time.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7F70.c.
   Words: LHASH: SSL-C's hash table, which grows and shrinks as entries come and go; object number (NID): SSL-C's own
   number for one standard name, such as an algorithm or a certificate field. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern void lh_free(LHASH *lh);

typedef struct added_obj_st {
    int type;
    ASN1_OBJECT *obj;
} ADDED_OBJ;

extern LHASH *added;

extern void cleanup1(ADDED_OBJ *a);

extern void cleanup2(ADDED_OBJ *a);

extern void cleanup3(ADDED_OBJ *a);

/* Empties and frees the table of added method names, in three passes.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by SSL_library_cleanup.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB7F70.c func_00BB7F70
void OBJ_cleanup(void) {
    if (added == 0) {
        return;
    }
    added->down_load = 0;
    lh_doall(added, cleanup1);
    lh_doall(added, cleanup2);
    lh_doall(added, cleanup3);
    lh_free(added);
    added = (void *)0;
}
