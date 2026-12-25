// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCD3E8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   ssl_cert_free: drops a reference to a certificate set and, with the last, frees its temporary keys, key pairs and
   chain.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD3E8.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   RSA, DSA, DH: key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two sides
   agree a shared key over an open line; reference count: how many parts of the program still use a record; it is freed
   when that reaches 0; stack (sk_): SSL-C's growable list of pointers. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/mem.h"

extern char D_0071DF38[];

typedef struct stack_st STACK;

typedef struct rsa_st RSA;

extern void RSA_free(RSA *r);

typedef struct dh_st DH;

extern void DH_free(DH *dh);

typedef struct evp_pkey_st EVP_PKEY;

extern void SSLCERT_PKEY_free(EVP_PKEY *pkey);

typedef struct x509_st X509;

extern void SSLCERT_free(X509 *a);

extern int R_locked_add(int *pointer, int amount, int type, char *file, int line);

typedef struct cert_pkey_st {
    X509 *x509;
    EVP_PKEY *privatekey;
} CERT_PKEY;

typedef struct cert_st {
    unsigned char reserved_00[32];
    RSA *rsa_tmp;
    RSA *rsa_tmp2;
    RSA *rsa_tmp3;
    DH *dh_tmp;
    DH *dh_tmp2;
    unsigned char reserved_34[12];
    CERT_PKEY pkeys[5];
    STACK *cert_chain;
    int references;
} CERT;

/* Lets go of a record of a side's own certificates and keys: counts one user out and frees everything when nobody is
   left.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by SSL_free, SSL_CTX_free and 3 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCD3E8.c func_00BCD3E8
void ssl_cert_free(CERT *c) {
    int i;
    /* Count one user out, under the library's lock number 13 (the source file and line, 79, go to the lock's own
       checks). Stop while others still use it. */
    i = R_locked_add(&c->references, -1, 13, D_0071DF38, 79);
    if (i > 0) {
        return;
    }
    /* Free the temporary keys: three RSA and two DH. */
    if (c->rsa_tmp) {
        RSA_free(c->rsa_tmp);
    }
    if (c->rsa_tmp2) {
        RSA_free(c->rsa_tmp2);
    }
    if (c->rsa_tmp3) {
        RSA_free(c->rsa_tmp3);
    }
    if (c->dh_tmp) {
        DH_free(c->dh_tmp);
    }
    if (c->dh_tmp2) {
        DH_free(c->dh_tmp2);
    }
    /* Free each of the 5 certificate and key pairs (one per kind of key) and the chain of extra certificates, then the
       record. */
    for (i = 0; i < 5; i++) {
        if (c->pkeys[i].x509 != ((void *)0)) {
            SSLCERT_free(c->pkeys[i].x509);
        }
        if (c->pkeys[i].privatekey != ((void *)0)) {
            SSLCERT_PKEY_free(c->pkeys[i].privatekey);
        }
    }

    if (c->cert_chain != ((void *)0)) {
        sk_pop_free(c->cert_chain, SSLCERT_free);
    }
    R_free((char *)c);
}
