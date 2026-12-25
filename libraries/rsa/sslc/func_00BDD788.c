// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDD788.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   X509_STORE_add_cert: adds a certificate to the store's table; fails when an equal one is already there.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD788.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   LHASH: SSL-C's hash table, which grows and shrinks as entries come and go; error report a/b/c: a note kept in a list
   for a developer (no player sees it); a is the library part, b the function, c the fault, and a fault of 2048 or more
   is one passed up from another part (2048 plus that part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"

extern char D_0071F958[];

typedef unsigned int size_t;

extern void R_lock_ctrl(int mode, int type, char *file, int line);

typedef struct lhash_st LHASH;

extern char *lh_insert(LHASH *lh, char *data);

extern char *lh_delete(LHASH *lh, char *data);

typedef struct evp_pkey_st EVP_PKEY;

typedef struct x509_st X509;

typedef struct X509_crl_st X509_CRL;

typedef struct x509_object_st {
    int type;
    union {
        char *ptr;
        X509 *x509;
        X509_CRL *crl;
        EVP_PKEY *pkey;
    } data;
} X509_OBJECT;

typedef struct x509_store_st {
    unsigned char reserved_00[4];
    LHASH *certs;
    unsigned char reserved_08[24];
} X509_STORE;

extern void X509_OBJECT_up_ref_count(X509_OBJECT *a);

extern void X509_OBJECT_free_contents(X509_OBJECT *a);

/* Adds a certificate to a store. Out: 1; 0 when memory runs out or the certificate is already there (both noted as
   errors).
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by X509_load_cert_file.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDD788.c func_00BDD788
int X509_STORE_add_cert(X509_STORE *ctx, X509 *x) {
    X509_OBJECT *obj;
    X509_OBJECT *r;
    int ret = 1;
    if (x == 0) {
        return 0;
    }
    /* Wrap the certificate in a store entry (kind 1, a certificate). */
    obj = (X509_OBJECT *)R_malloc(sizeof(X509_OBJECT));
    if (obj == 0) {
        /* Error report 11/232/33 (certificates): out of memory. */
        ERR_put_error(11, 232, 1 | 32, 0, 0);
        return 0;
    }
    obj->type = 1;
    obj->data.x509 = x;
    /* Lock the store's table (lock number 11; the file name and lines go to the lock's own checks), count one more
       user, and file the entry. */
    R_lock_ctrl(1 | 8, 11, D_0071F958, 72);
    X509_OBJECT_up_ref_count(obj);
    r = (X509_OBJECT *)lh_insert(ctx->certs, (char *)obj);
    /* An entry for the same certificate was there already: take ours out, free it, put the old one back, and answer
       0. */
    if (r != 0) {
        lh_delete(ctx->certs, (char *)obj);
        X509_OBJECT_free_contents(obj);
        R_free((char *)obj);
        lh_insert(ctx->certs, (char *)r);
        /* Error report 11/232/155 (certificates): that certificate is already in the store. */
        ERR_put_error(11, 232, 155, 0, 0);
        ret = 0;
    }
    /* Unlock the table. */
    R_lock_ctrl(2 | 8, 11, D_0071F958, 87);
    return ret;
}
