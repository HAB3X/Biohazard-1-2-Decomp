// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDE270.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   X509_get_pubkey_parameters: fills in missing key parameters from the first key in the chain that has them.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE270.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   RSA, DSA, DH: key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two sides
   agree a shared key over an open line; stack (sk_): SSL-C's growable list of pointers; error report a/b/c: a note kept
   in a list for a developer (no player sees it); a is the library part, b the function, c the fault, and a fault of
   2048 or more is one passed up from another part (2048 plus that part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

typedef struct stack_st {
    int num;
    char **data;
    unsigned char reserved_08[12];
} STACK;

typedef struct evp_pkey_st EVP_PKEY;

extern int EVP_PKEY_copy_parameters(EVP_PKEY *to, EVP_PKEY *from);

extern int EVP_PKEY_missing_parameters(EVP_PKEY *pkey);

typedef struct x509_st X509;

extern EVP_PKEY *X509_get_pubkey(X509 *x);

/* Fills in the shared numbers a DSA key in a chain lacks, copying them down from the first certificate above it that
   has them. Out: 1, or 0 with an error noted.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by X509_verify_cert.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDE270.c func_00BDE270
int X509_get_pubkey_parameters(EVP_PKEY *pkey, STACK *chain) {
    EVP_PKEY *ktmp = (void *)0;
    EVP_PKEY *ktmp2;
    int i;
    int j;
    /* A key that already has its shared numbers needs nothing. */
    if ((pkey != ((void *)0)) && (!EVP_PKEY_missing_parameters(pkey))) {
        return 1;
    }
    /* Go up the chain of certificates to the first whose key has the shared numbers; a certificate whose key cannot be
       read is a fault. */
    for (i = 0; i < chain->num; i++) {
        ktmp = X509_get_pubkey((X509 *)chain->data[i]);
        if (ktmp == ((void *)0)) {
            /* Error report 11/223/162 (certificates): the certificate's public key could not be read. */
            ERR_put_error(11, 223, 162, (void *)0, 0);
            return 0;
        }
        if (!EVP_PKEY_missing_parameters(ktmp)) {
            break;
        } else {
            ktmp = (void *)0;
        }
    }

    if (ktmp == ((void *)0)) {
        /* Error report 11/223/161 (certificates): no certificate up the chain holds the shared numbers of the key. */
        ERR_put_error(11, 223, 161, (void *)0, 0);
        return 0;
    }
    /* Copy those numbers down into every key below it in the chain, and into the given key. */
    for (j = i - 1; j >= 0; j--) {
        ktmp2 = X509_get_pubkey((X509 *)chain->data[j]);
        EVP_PKEY_copy_parameters(ktmp2, ktmp);
    }

    if (pkey != ((void *)0)) {
        EVP_PKEY_copy_parameters(pkey, ktmp);
    }
    return 1;
}
