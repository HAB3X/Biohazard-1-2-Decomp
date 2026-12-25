// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDD8A8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   X509_STORE_add_crl: adds a revocation list to the store's table.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD8A8.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   revocation list (CRL): a signed list of certificates withdrawn before they ran out; LHASH: SSL-C's hash table, which
   grows and shrinks as entries come and go; error report a/b/c: a note kept in a list for a developer (no player sees
   it); a is the library part, b the function, c the fault, and a fault of 2048 or more is one passed up from another
   part (2048 plus that part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"

extern char D_0071F988[];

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

/* Adds a list of withdrawn certificates to a store. Out: 1; 0 when memory runs out or it is already there.
   @bug: obj's type and data are never filled in with the revocation list x, so an uninitialised record is referenced
   and inserted into the table.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by X509_load_crl_file.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDD8A8.c func_00BDD8A8
int X509_STORE_add_crl(X509_STORE *ctx, X509_CRL *x) {
    X509_OBJECT *obj;
    X509_OBJECT *r;
    int ret = 1;
    if (x == 0) {
        return 0;
    }
    /* Get a store entry for the list (its kind and contents are never set: see the bug in the opening). */
    obj = (X509_OBJECT *)R_malloc(sizeof(X509_OBJECT));
    if (obj == 0) {
        /* Error report 11/233/33 (certificates): out of memory. */
        ERR_put_error(11, 233, 1 | 32, 0, 0);
        return 0;
    }
    /* Lock the store's table (lock number 11; the file name and lines go to the lock's own checks), count one more
       user, and file the entry. */
    R_lock_ctrl(1 | 8, 11, D_0071F988, 113);
    X509_OBJECT_up_ref_count(obj);
    r = (X509_OBJECT *)lh_insert(ctx->certs, (char *)obj);
    /* An entry that compares the same was there already: take ours out, free it, put the old one back, and answer 0. */
    if (r != 0) {
        lh_delete(ctx->certs, (char *)obj);
        X509_OBJECT_free_contents(obj);
        R_free((char *)obj);
        lh_insert(ctx->certs, (char *)r);
        /* Error report 11/233/155 (certificates): that certificate is already in the store. */
        ERR_put_error(11, 233, 155, 0, 0);
        ret = 0;
    }
    /* Unlock the table. */
    R_lock_ctrl(2 | 8, 11, D_0071F988, 128);
    return ret;
}
