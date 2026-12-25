// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAE730.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   d2i_PrivateKey: decodes an RSA or DSA private key of the given type into an EVP key.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAE730.c.
   Words: DER: the plain binary layout of a certificate or key; d2i_ functions read it, i2d_ functions write it; EVP:
   SSL-C's one front door to every scrambling and fingerprint method; RSA, DSA, DH: key-pair methods; RSA and DSA sign
   and lock data with a public and a secret key, DH lets two sides agree a shared key over an open line; error report
   a/b/c: a note kept in a list for a developer (no player sees it); a is the library part, b the function, c the fault,
   and a fault of 2048 or more is one passed up from another part (2048 plus that part's number). Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

typedef struct rsa_st RSA;

extern RSA *d2i_RSAPrivateKey(RSA **a, unsigned char **pp, long length);

typedef struct dsa_st DSA;

extern DSA *d2i_DSAPrivateKey(DSA **a, unsigned char **pp, long length);

typedef struct evp_pkey_st {
    int type;
    int save_type;
    unsigned char reserved_08[4];
    union {
        char *ptr;
        struct rsa_st *rsa;
        struct dsa_st *dsa;
        struct dh_st *dh;
    } pkey;
    unsigned char reserved_10[8];
} EVP_PKEY;

extern int EVP_PKEY_type(int type);

extern EVP_PKEY *EVP_PKEY_new(void);

extern void EVP_PKEY_free(EVP_PKEY *pkey);

/* Reads a packed private key of a stated kind (RSA or DSA) into a key record, making it if none is given. Out: the
   record, or nothing with an error noted.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Nothing calls it by name; it sits in a table
   of functions (in func_00BAB748.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAE730.c func_00BAE730
EVP_PKEY *d2i_PrivateKey(int type, EVP_PKEY **a, unsigned char **pp, long length) {
    EVP_PKEY *ret;
    /* Use the caller's key record, or make a new one. */
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = EVP_PKEY_new()) == ((void *)0)) {
            /* Error report 13/155/2054 (packed data (ASN.1)): the EVP code it called failed. */
            ERR_put_error(13, 155, 2054, (void *)0, 0);
            return (void *)0;
        }
    } else {
        ret = *a;
    }
    /* Keep the kind asked for and its basic kind (EVP_PKEY_type), then read the key by that kind: 6 is RSA, 116 is
       DSA. */
    ret->save_type = type;
    ret->type = EVP_PKEY_type(type);
    switch (ret->type) {
    case 6:
        if ((ret->pkey.rsa = d2i_RSAPrivateKey((void *)0, pp, length)) == ((void *)0)) {
            /* Error report 13/155/2061 (packed data (ASN.1)): the packed data (ASN.1) code it called failed. */
            ERR_put_error(13, 155, 2061, (void *)0, 0);
            goto err;
        }
        break;

    case 116:
        if ((ret->pkey.dsa = d2i_DSAPrivateKey((void *)0, pp, length)) == ((void *)0)) {
            /* Error report 13/155/2061 (packed data (ASN.1)): the packed data (ASN.1) code it called failed. */
            ERR_put_error(13, 155, 2061, (void *)0, 0);
            goto err;
        }
        break;

    default:
        /* Error report 13/155/143 (packed data (ASN.1)): the key kind is not known. */
        ERR_put_error(13, 155, 143, (void *)0, 0);
        goto err;
    }

    /* Done: give the record to the caller's place as well. */
    if (a != ((void *)0)) {
        *a = ret;
    }
    return ret;
/* On a fault, free a record made here (not the caller's). */
err:
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret))) {
        EVP_PKEY_free(ret);
    }

    return (void *)0;
}
