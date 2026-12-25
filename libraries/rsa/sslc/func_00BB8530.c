// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB8530.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   obj_cmp: orders objects by encoded length, then bytes.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB8530.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

/* match: the calls go through labels so that gcc cannot use its built-in functions */
int memcmp_call(const void *, const void *, size_t) __asm__("memcmp");

extern int memcmp_call(const void *, const void *, size_t);

/* Compares two method names by their packed form: shorter first, then byte by byte.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Nothing calls it by name; it sits in a table
   of functions (in func_00BB8398.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB8530.c func_00BB8530
int obj_cmp(ASN1_OBJECT **ap, ASN1_OBJECT **bp) {
    int j;
    ASN1_OBJECT *a = *ap;
    ASN1_OBJECT *b = *bp;
    j = a->length - b->length;
    if (j) {
        return j;
    }
    return memcmp_call(a->data, b->data, a->length);
}
