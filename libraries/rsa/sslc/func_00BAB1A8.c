// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAB1A8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   X509_load_crl_file: adds the revocation lists of a PEM or DER file to the lookup's store and returns how many.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAB1A8.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   revocation list (CRL): a signed list of certificates withdrawn before they ran out; PEM: a certificate or key written
   as plain text, between '-----BEGIN' and '-----END' lines; DER: the plain binary layout of a certificate or key; d2i_
   functions read it, i2d_ functions write it; BIO: SSL-C's stand-in for a file or a network line, so code reads and
   writes without caring which; error report a/b/c: a note kept in a list for a developer (no player sees it); a is the
   library part, b the function, c the fault, and a fault of 2048 or more is one passed up from another part (2048 plus
   that part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

typedef struct bio_method_st BIO_METHOD;

typedef struct bio_st BIO;

extern BIO_METHOD *BIO_s_file(void);

extern BIO *BIO_new(BIO_METHOD *type);

extern int BIO_free(BIO *a);

extern long BIO_ctrl(BIO *bp, int cmd, long larg, char *parg);

extern unsigned long ERR_peek_error(void);

extern void ERR_clear_error(void);

typedef struct x509_st X509;

typedef struct x509_store_st X509_STORE;

typedef struct x509_lookup_st {
    unsigned char reserved_00[16];
    X509_STORE *store_ctx;
} X509_LOOKUP;

extern int X509_STORE_add_crl(X509_STORE *ctx, X509 *x);

extern X509 *d2i_X509_CRL_bio(BIO *bp, X509 *x509);

extern void X509_CRL_free(X509 *a);

/* Loads every list of withdrawn certificates in a file into a store, text-armoured or plain. Out: how many were
   loaded (1 for a DER file); 0 on failure. With no file name it loads nothing and still gives 1.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Nothing in the game calls it; it came with
   the library.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAB1A8.c func_00BAB1A8
int X509_load_crl_file(X509_LOOKUP *ctx, char *file, int type) {
    int ret = 0;
    BIO *in = (void *)0;
    int i;
    int count = 0;
    X509 *x = (void *)0;
    /* No file name: nothing is loaded, yet the answer is 1, as if one list had been loaded. */
    if (file == ((void *)0)) {
        return 1;
    }
    /* Open the file through a BIO: command 108 gives it the file name; 0x01 | 0x02 asks to read it and close it at the
       end. */
    in = BIO_new(BIO_s_file());
    if ((in == ((void *)0)) || (BIO_ctrl(in, 108, 0x01 | 0x02, file) <= 0)) {
        /* Error report 11/225/2050 (certificates): the file and system code it called failed. */
        ERR_put_error(11, 225, 2050, (void *)0, 0);
        goto err;
    }
    /* Type 1, PEM text: read list after list until the file ends. Running out (PEM fault 108: no more '-----BEGIN'
       lines) after at least one list is the normal end; anything else is a fault. */
    if (type == 1) {
        for (;;) {
            x = PEM_read_bio_X509_CRL(in, (void *)0, (void *)0);
            if (x == ((void *)0)) {
                if ((((int)(ERR_peek_error() & 0xfffL)) == 108) && (count > 0)) {
                    ERR_clear_error();
                    break;
                } else {
                    /* Error report 11/225/2057 (certificates): the PEM text code it called failed. */
                    ERR_put_error(11, 225, 2057, (void *)0, 0);
                    goto err;
                }
            }
            /* Add this list to the lookup's store, then free our copy (the store keeps its own). */
            i = X509_STORE_add_crl(ctx->store_ctx, x);
            if (!i) {
                goto err;
            }
            count++;
            X509_CRL_free(x);
            x = (void *)0;
        }

        ret = count;
    } else if (type == 2) {
        /* Type 2, DER: the file holds one list in binary; the answer is the store's answer (1). */
        x = d2i_X509_CRL_bio(in, (void *)0);
        if (x == ((void *)0)) {
            /* Error report 11/225/2061 (certificates): the packed data (ASN.1) code it called failed. */
            ERR_put_error(11, 225, 2061, (void *)0, 0);
            goto err;
        }
        i = X509_STORE_add_crl(ctx->store_ctx, x);
        if (!i) {
            goto err;
        }
        ret = i;
    } else {
        /* Any other type is not a file kind this code knows. */
        /* Error report 11/225/154 (certificates): the file kind is neither PEM text nor DER. */
        ERR_put_error(11, 225, 154, (void *)0, 0);
        goto err;
    }
/* Every way out passes here: free the list still held and close the file. */
err:
    if (x != ((void *)0)) {
        X509_CRL_free(x);
    }

    if (in != ((void *)0)) {
        BIO_free(in);
    }
    return ret;
}
