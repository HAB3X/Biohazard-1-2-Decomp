// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB7F30.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   cleanup3: drops one reference to an added object (counted in its nid during OBJ_cleanup) and frees the table
   entry.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7F30.c.
   Words: object number (NID): SSL-C's own number for one standard name, such as an algorithm or a certificate field.
   Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/asn1.h"

extern void ASN1_OBJECT_free(ASN1_OBJECT *a);

typedef struct added_obj_st {
    int type;
    ASN1_OBJECT *obj;
} ADDED_OBJ;

/* Last pass of emptying the table of added names: OBJ_cleanup runs three passes, and the second
   (cleanup2) counts into each name's number field how many entries point at it. This pass takes one off for each entry
   and frees the name with its last one.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Nothing calls it by name; it sits in a table
   of functions (in func_00BB7F70.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB7F30.c func_00BB7F30
void cleanup3(ADDED_OBJ *a) {
    if ((--a->obj->nid) == 0) {
        ASN1_OBJECT_free(a->obj);
    }
    R_free((char *)a);
}
