// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BE2DF0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_VAL_new: allocates a validity period.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE2DF0.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/asn1.h"

typedef unsigned int size_t;

extern ASN1_STRING *ASN1_STRING_type_new(int type);

typedef struct X509_val_st {
    ASN1_STRING *notBefore;
    ASN1_STRING *notAfter;
} X509_VAL;

/* Makes an empty validity record with its two dates. Out: the record, or nothing with an error noted.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by X509_CINF_new and
   d2i_X509_VAL.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE2DF0.c func_00BE2DF0
X509_VAL *X509_VAL_new() {
    X509_VAL *ret = (void *)0;
    ASN1_CTX c;
    if ((ret = (X509_VAL *)R_malloc(sizeof(X509_VAL))) == ((void *)0)) {
        c.line = 55;
        goto err2;
    };
    if ((ret->notBefore = (ASN1_STRING *)ASN1_STRING_type_new(23)) == ((void *)0)) {
        return (void *)0;
    }
    if ((ret->notAfter = (ASN1_STRING *)ASN1_STRING_type_new(23)) == ((void *)0)) {
        return (void *)0;
    }
    return ret;
err2:
    ERR_put_error(13, 221, 1 | 32, (void *)0, 0);

    return (void *)0;
}
