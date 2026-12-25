// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BE0BD0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_CINF_free: frees a certificate's signed part.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE0BD0.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

extern void ASN1_STRING_free(ASN1_STRING *a);

typedef struct X509_name_st {
    STACK *entries;
    int modified;
    BUF_MEM *bytes;
    unsigned long hash;
} X509_NAME;

typedef struct x509_cinf_st {
    ASN1_STRING *version;
    ASN1_STRING *serialNumber;
    X509_ALGOR *signature;
    X509_NAME *issuer;
    X509_VAL *validity;
    X509_NAME *subject;
    X509_PUBKEY *key;
    ASN1_STRING *issuerUID;
    ASN1_STRING *subjectUID;
    STACK *extensions;
} X509_CINF;

extern void X509_ALGOR_free(X509_ALGOR *a);

extern void X509_VAL_free(X509_VAL *a);

extern void X509_PUBKEY_free(X509_PUBKEY *a);

extern void X509_EXTENSION_free(X509_EXTENSION *a);

extern void X509_NAME_free(X509_NAME *a);

/* Frees the main body of a certificate with all its parts.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by X509_free and
   d2i_X509_CINF.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE0BD0.c func_00BE0BD0
void X509_CINF_free(X509_CINF *a) {
    if (a == 0) {
        return;
    }
    ASN1_STRING_free((ASN1_STRING *)a->version);
    ASN1_STRING_free((ASN1_STRING *)a->serialNumber);
    X509_ALGOR_free(a->signature);
    X509_NAME_free(a->issuer);
    X509_VAL_free(a->validity);
    X509_NAME_free(a->subject);
    X509_PUBKEY_free(a->key);
    ASN1_STRING_free((ASN1_STRING *)a->issuerUID);
    ASN1_STRING_free((ASN1_STRING *)a->subjectUID);
    sk_pop_free(a->extensions, X509_EXTENSION_free);
    R_free((char *)((char *)a));
}
