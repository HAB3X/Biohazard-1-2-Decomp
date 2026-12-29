// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB7688.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   OBJ_NAME_init: creates the object-name table once.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7688.c.
   Words: LHASH: SSL-C's hash table, which grows and shrinks as entries come and go; object number (NID): SSL-C's own
   number for one standard name, such as an algorithm or a certificate field. Other words: libraries/README.md. */

#include "http/object_names.h"

extern LHASH *D_00716FC0;

extern unsigned long obj_name_hash(OBJ_NAME *a);

extern int obj_name_cmp(OBJ_NAME *a, OBJ_NAME *b);

/* Makes the table of named methods on first use. Out: 1 when the table exists.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by OBJ_NAME_get and OBJ_NAME_add. */
// src: PES6 src/overlays/https/func_00BB7688.c func_00BB7688
int OBJ_NAME_init(void) {
    if (D_00716FC0 != ((void *)0)) {
        return 1;
    }
    D_00716FC0 = lh_new(obj_name_hash, obj_name_cmp);
    return D_00716FC0 != ((void *)0);
}
