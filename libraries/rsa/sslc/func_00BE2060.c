// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BE2060.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_EXTENSION_new: allocates an empty extension.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE2060.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/asn1.h"

typedef unsigned int size_t;

extern ASN1_STRING *ASN1_STRING_type_new(int type);

extern ASN1_OBJECT *OBJ_nid2obj(int n);

typedef struct X509_extension_st {
    ASN1_OBJECT *object;
    short critical;
    short netscape_hack;
    ASN1_STRING *value;
    long argl;
    char *argp;
    void (*ex_free)();
} X509_EXTENSION;

/* Makes an empty certificate extra. Out: the record, or nothing with an error noted.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by
   X509_EXTENSION_create_by_OBJ and d2i_X509_EXTENSION.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE2060.c func_00BE2060
X509_EXTENSION *X509_EXTENSION_new() {
    X509_EXTENSION *ret = (void *)0;
    ASN1_CTX c;
    if ((ret = (X509_EXTENSION *)R_malloc(sizeof(X509_EXTENSION))) == ((void *)0)) {
        c.line = 86;
        goto err2;
    };
    ret->object = OBJ_nid2obj(0);
    if ((ret->value = (ASN1_STRING *)ASN1_STRING_type_new(4)) == ((void *)0)) {
        return (void *)0;
    }
    ret->critical = 0;
    ret->netscape_hack = 0;
    ret->argl = 0L;
    ret->argp = (void *)0;
    ret->ex_free = (void *)0;
    return ret;
err2:
    ERR_put_error(13, 208, 1 | 32, (void *)0, 0);

    return (void *)0;
}
