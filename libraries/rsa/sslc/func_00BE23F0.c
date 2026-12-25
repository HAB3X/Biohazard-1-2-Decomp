// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BE23F0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_PUBKEY_new: allocates a public key info record.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE23F0.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"

typedef unsigned int size_t;

typedef struct asn1_ctx_st {
    unsigned char *p;
    int eos;
    int error;
    int inf;
    int tag;
    int xclass;
    long slen;
    unsigned char *max;
    unsigned char *q;
    unsigned char **pp;
    int line;
} ASN1_CTX;

typedef struct asn1_string_st ASN1_STRING;

extern ASN1_STRING *ASN1_STRING_type_new(int type);

typedef struct X509_algor_st X509_ALGOR;

typedef struct X509_pubkey_st {
    X509_ALGOR *algor;
    ASN1_STRING *public_key;
    struct evp_pkey_st *pkey;
} X509_PUBKEY;

extern X509_ALGOR *X509_ALGOR_new(void);

/* Makes an empty public-key part of a certificate. Out: the record, or nothing with an error noted.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by X509_CINF_new,
   X509_PUBKEY_set and d2i_X509_PUBKEY.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE23F0.c func_00BE23F0
X509_PUBKEY *X509_PUBKEY_new() {
    X509_PUBKEY *ret = (void *)0;
    ASN1_CTX c;
    if ((ret = (X509_PUBKEY *)R_malloc(sizeof(X509_PUBKEY))) == ((void *)0)) {
        c.line = 66;
        goto err2;
    };
    if ((ret->algor = X509_ALGOR_new()) == ((void *)0)) {
        return (void *)0;
    }
    if ((ret->public_key = (ASN1_STRING *)ASN1_STRING_type_new(3)) == ((void *)0)) {
        return (void *)0;
    }
    ret->pkey = (void *)0;
    return ret;
err2:
    ERR_put_error(13, 215, 1 | 32, (void *)0, 0);

    return (void *)0;
}
