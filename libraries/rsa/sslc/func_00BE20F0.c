// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BE20F0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_EXTENSION_free: frees an extension and whatever its cache holds.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE20F0.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

extern void ASN1_OBJECT_free(ASN1_OBJECT *a);

extern void ASN1_STRING_free(ASN1_STRING *a);

/* Frees a certificate extra.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by
   X509_EXTENSION_create_by_OBJ, X509v3_add_ext, d2i_X509_CINF and others; X509_CINF_free, X509_CRL_INFO_free,
   X509_REVOKED_free and others pass it on to be called.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE20F0.c func_00BE20F0
void X509_EXTENSION_free(X509_EXTENSION *a) {
    if (a == 0) {
        return;
    }
    if ((a->argp != 0) && (a->ex_free != 0)) {
        a->ex_free(a);
    }
    ASN1_OBJECT_free(a->object);
    ASN1_STRING_free((ASN1_STRING *)a->value);
    R_free((char *)((char *)a));
}
