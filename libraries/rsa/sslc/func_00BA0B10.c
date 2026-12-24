// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA0B10.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_TYPE_set.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA0B10.c.
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */

#include "http/ssleay_091b_types.h"

extern void ASN1_TYPE_component_free(ASN1_TYPE *a);

// src: PES6 src/overlays/https/func_00BA0B10.c func_00BA0B10
void ASN1_TYPE_set(ASN1_TYPE *a, int type, char *value) {
    if (a->value.ptr != 0) {
        ASN1_TYPE_component_free(a);
    }
    a->type = type;
    a->value.ptr = value;
}
