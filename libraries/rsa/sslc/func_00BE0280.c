// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BE0280.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_ALGOR_free: frees an algorithm identifier.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE0280.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

extern void ASN1_TYPE_free(ASN1_TYPE *a);

extern void ASN1_OBJECT_free(ASN1_OBJECT *a);

/* Frees a method record.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by X509_CINF_free,
   X509_CRL_INFO_free, X509_CRL_free and others.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE0280.c func_00BE0280
void X509_ALGOR_free(X509_ALGOR *a) {
    if (a == 0) {
        return;
    }
    ASN1_OBJECT_free(a->algorithm);
    ASN1_TYPE_free(a->parameter);
    R_free((char *)((char *)a));
}
