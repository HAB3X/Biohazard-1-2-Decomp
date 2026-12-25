// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAAFD0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_load_cert_file: adds the certificates of a PEM or DER file to the lookup's store and returns how many.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAAFD0.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   - certificate (X.509): a server's signed identity card: its name, its public key, and a signature from someone who
     vouches for it.
   - text-armoured file (PEM), base-64: a key or certificate written as plain letters between BEGIN and END lines;
     base-64 writes any 3 bytes as 4 letters or digits.
   Longer explanations: libraries/README.md.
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

extern int X509_STORE_add_cert(X509_STORE *ctx, X509 *x);

extern X509 *d2i_X509_bio(BIO *bp, X509 *x509);

extern void X509_free(X509 *a);

/* Loads every certificate in a file into a store of trusted certificates. `type` 1: a text-armoured file (letters
   between BEGIN and END lines; it may hold many); 2: plain packed bytes (one certificate). Out: how many were loaded;
   1 when no file is named; 0 on failure.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAAFD0.c func_00BAAFD0
int X509_load_cert_file(X509_LOOKUP *ctx, char *file, int type) {
    int ret = 0;
    BIO *in = (void *)0;
    int i;
    int count = 0;
    X509 *x = (void *)0;
    if (file == ((void *)0)) {
        return 1;
    }
    in = BIO_new(BIO_s_file());
    if ((in == ((void *)0)) || (BIO_ctrl(in, 108, 0x01 | 0x02, file) <= 0)) {
        ERR_put_error(11, 224, 2050, (void *)0, 0);
        goto err;
    }
    if (type == 1) {
        for (;;) {
            x = PEM_read_bio_X509(in, (void *)0, (void *)0);
            if (x == ((void *)0)) {
                if ((((int)(ERR_peek_error() & 0xfffL)) == 108) && (count > 0)) {
                    ERR_clear_error();
                    break;
                } else {
                    ERR_put_error(11, 224, 2057, (void *)0, 0);
                    goto err;
                }
            }
            i = X509_STORE_add_cert(ctx->store_ctx, x);
            if (!i) {
                goto err;
            }
            count++;
            X509_free(x);
            x = (void *)0;
        }

        ret = count;
    } else if (type == 2) {
        x = d2i_X509_bio(in, (void *)0);
        if (x == ((void *)0)) {
            ERR_put_error(11, 224, 2061, (void *)0, 0);
            goto err;
        }
        i = X509_STORE_add_cert(ctx->store_ctx, x);
        if (!i) {
            goto err;
        }
        ret = i;
    } else {
        ERR_put_error(11, 224, 154, (void *)0, 0);
        goto err;
    }
err:
    if (x != ((void *)0)) {
        X509_free(x);
    }

    if (in != ((void *)0)) {
        BIO_free(in);
    }
    return ret;
}
