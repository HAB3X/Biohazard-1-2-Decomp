// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BC9B70.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   ssl_rsa_public_encrypt: encrypts with the RSA public key of the peer certificate.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC9B70.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   RSA, DSA, DH: key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two sides
   agree a shared key over an open line; error report a/b/c: a note kept in a list for a developer (no player sees it);
   a is the library part, b the function, c the fault, and a fault of 2048 or more is one passed up from another part
   (2048 plus that part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

typedef struct rsa_st RSA;

extern int RSA_public_encrypt(int flen, unsigned char *from, unsigned char *to, RSA *rsa, int padding);

typedef struct evp_pkey_st {
    int type;
    unsigned char reserved_04[8];
    union {
        char *ptr;
        struct rsa_st *rsa;
        struct dsa_st *dsa;
        struct dh_st *dh;
    } pkey;
    unsigned char reserved_10[8];
} EVP_PKEY;

typedef struct x509_st X509;

extern EVP_PKEY *SSLCERT_get_pubkey(X509 *x);

typedef struct cert_pkey_st {
    X509 *x509;
    unsigned char reserved_04[4];
} CERT_PKEY;

typedef struct cert_st {
    unsigned char reserved_00[4];
    CERT_PKEY *key;
    unsigned char reserved_08[88];
} CERT;

/* Scrambles a block with the RSA public key of the other side's certificate. Out: the result's length, or -1 with an
   error noted.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC9B70.c func_00BC9B70
int ssl_rsa_public_encrypt(CERT *c, int len, unsigned char *from, unsigned char *to, int padding) {
    EVP_PKEY *pkey = (void *)0;
    int i = -1;
    if (((c == ((void *)0)) || (c->key->x509 == ((void *)0))) ||
        ((pkey = SSLCERT_get_pubkey(c->key->x509)) == ((void *)0))) {
        /* Error report 20/188/192 (SSL): there is no public key. */
        ERR_put_error(20, 188, 192, (void *)0, 0);
        return -1;
    }
    if (pkey->type != 6) {
        /* Error report 20/188/209 (SSL): the public key is not an RSA key. */
        ERR_put_error(20, 188, 209, (void *)0, 0);
        goto end;
    }
    i = RSA_public_encrypt(len, from, to, pkey->pkey.rsa, padding);
    if (i < 0) {
        /* Error report 20/188/2052 (SSL): the RSA keys code it called failed. */
        ERR_put_error(20, 188, 2052, (void *)0, 0);
    }
end:
    return i;
}
