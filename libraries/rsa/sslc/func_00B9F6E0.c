// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9F6E0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_STRING_cmp.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F6E0.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

/* match: the calls go through labels so that gcc cannot use its built-in functions */
int memcmp_call(const void *, const void *, size_t) __asm__("memcmp");

extern int memcmp_call(const void *, const void *, size_t);

/* Compares two string records: by length, then bytes, then kind. Out: 0 when equal.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9F6E0.c func_00B9F6E0
int ASN1_STRING_cmp(ASN1_STRING *a, ASN1_STRING *b) {
    int i;
    i = a->length - b->length;
    if (i == 0) {
        i = memcmp_call(a->data, b->data, a->length);
        if (i == 0) {
            return a->type - b->type;
        } else {
            return i;
        }
    } else {
        return i;
    }
}
