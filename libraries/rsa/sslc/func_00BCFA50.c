// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCFA50.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   SSL_CTX_use_PrivateKey_file: loads a PEM private key from a file into the context.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCFA50.c.
   Words: PEM: a certificate or key written as plain text, between '-----BEGIN' and '-----END' lines; BIO: SSL-C's
   stand-in for a file or a network line, so code reads and writes without caring which; callback: a function handed
   over to be run later, when something happens; error report a/b/c: a note kept in a list for a developer (no player
   sees it); a is the library part, b the function, c the fault, and a fault of 2048 or more is one passed up from
   another part (2048 plus that part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

typedef struct bio_method_st BIO_METHOD;

typedef struct bio_st BIO;

extern BIO_METHOD *BIO_s_file(void);

extern BIO *BIO_new(BIO_METHOD *type);

extern int BIO_free(BIO *a);

extern long BIO_ctrl(BIO *bp, int cmd, long larg, char *parg);

typedef struct evp_pkey_st EVP_PKEY;

extern void SSLCERT_PKEY_free(EVP_PKEY *pkey);

typedef int pem_password_cb(char *buf, int size, int rwflag);

extern EVP_PKEY *PEM_read_bio_PrivateKey(BIO *bp, EVP_PKEY **x, pem_password_cb *);

typedef struct ssl_ctx_st SSL_CTX;

extern struct ssl_ctx_st {
    unsigned char reserved_00[216];
    pem_password_cb *default_passwd_callback;
    unsigned char reserved_dc[44];
};

extern int SSL_CTX_use_PrivateKey(SSL_CTX *ctx, EVP_PKEY *pkey);

/* Loads a settings record's private key from a file, text-armoured or plain packed. Out: 1, or 0 with an error
   noted.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by sceHTTPSOpen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCFA50.c func_00BCFA50
int SSL_CTX_use_PrivateKey_file(SSL_CTX *ctx, const char *file, int type) {
    int j;
    int ret = 0;
    BIO *in;
    EVP_PKEY *pkey = 0;
    /* Open the file through a BIO: command 108 gives it the file name; 0x01 | 0x02 asks to read it and close it at the
       end. */
    in = BIO_new(BIO_s_file());
    if (in == 0) {
        /* Error report 20/176/2055 (SSL): the memory blocks code it called failed. */
        ERR_put_error(20, 176, 2055, 0, 0);
        goto end;
    }
    if (BIO_ctrl(in, 108, 0x01 | 0x02, (char *)file) <= 0) {
        /* Error report 20/176/2050 (SSL): the file and system code it called failed. */
        ERR_put_error(20, 176, 2050, 0, 0);
        goto end;
    }
    /* Only type 1, PEM text, is read here (asking for its password through the settings' callback); any other type is
       refused. */
    if (type == 1) {
        j = 0x809;
        pkey = PEM_read_bio_PrivateKey(in, 0, ctx->default_passwd_callback);
    } else {
        /* Error report 20/176/124 (SSL): the file kind is neither PEM text nor DER. */
        ERR_put_error(20, 176, 124, 0, 0);
        goto end;
    }
    /* No key read: report it (fault 0x809, 2057: the PEM code failed). */
    if (pkey == 0) {
        ERR_put_error(20, 176, j, 0, 0);
        goto end;
    }
    /* Use the key for the settings, let go of our hold on it and close the file. */
    ret = SSL_CTX_use_PrivateKey(ctx, pkey);
    SSLCERT_PKEY_free(pkey);
end:
    if (in != 0) {
        BIO_free(in);
    }

    return ret;
}
