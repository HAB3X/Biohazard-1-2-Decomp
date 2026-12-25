// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BE2470.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_PUBKEY_free: frees a public key info record and its cached key.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE2470.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

extern void ASN1_STRING_free(ASN1_STRING *a);

extern void EVP_PKEY_free(EVP_PKEY *pkey);

extern void X509_ALGOR_free(X509_ALGOR *a);

/* Frees the public-key part of a certificate and the key record made from it.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by X509_CINF_free,
   X509_PUBKEY_set, d2i_X509_PUBKEY and sslcert_do_d2i_PublicKey.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE2470.c func_00BE2470
void X509_PUBKEY_free(X509_PUBKEY *a) {
    if (a == 0) {
        return;
    }
    X509_ALGOR_free(a->algor);
    ASN1_STRING_free((ASN1_STRING *)a->public_key);
    if (a->pkey != 0) {
        EVP_PKEY_free(a->pkey);
    }
    R_free((char *)((char *)a));
}
