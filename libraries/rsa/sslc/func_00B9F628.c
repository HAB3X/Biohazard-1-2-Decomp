// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9F628.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_STRING_type_new.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F628.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/asn1.h"

typedef unsigned int size_t;

/* Makes an empty string record of a given kind. Out: the record, or nothing with an error noted.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9F628.c func_00B9F628
ASN1_STRING *ASN1_STRING_type_new(int type) {
    ASN1_STRING *ret;
    ret = (ASN1_STRING *)R_malloc(sizeof(ASN1_STRING));
    if (ret == ((void *)0)) {
        ERR_put_error(13, 116, 1 | 32, (void *)0, 0);
        return (void *)0;
    }
    ret->length = 0;
    ret->type = type;
    ret->data = (void *)0;
    ret->flags = 0;
    return ret;
}
