// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > evp > evp_enc2.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (evp_enc2.c). EVP_CIPHER_CTX_set_cipher and EVP_EncryptUpdate of
   SSL-C, not in SSLeay 0.9.0b.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - scrambling method (cipher: DES, triple DES, RC2, RC4): a way of scrambling data with a key so only a key holder can
     read it.
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   - #line lines: they set the source line number the error notes carry; the game's code holds those numbers, so they
     must stay.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* crypto/evp/evp_enc2.c */
#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "nethttp/sslc-2.1.0/crypto/evp/evp.h"

/* Ties a scrambling working record to a method (`cipher`). The old method's key data is wiped to zeros, and its memory
   is freed when the new method needs a different size; the new method's key data area is then made and cleared. The
   record's own key length and spare number go back to 0. Out: 1, or 0 when memory runs out (an error noted).
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/evp/evp_enc2.c EVP_CIPHER_CTX_set_cipher
#line 12

int EVP_CIPHER_CTX_set_cipher(ctx, cipher)
EVP_CIPHER_CTX *ctx;
EVP_CIPHER *cipher;
{
    if (ctx->cipher != NULL) {
        if (ctx->cipher_data != NULL) {
            memset(ctx->cipher_data, 0, ctx->cipher_data_size);
        }
        if ((cipher == NULL) || (ctx->cipher_data_size != cipher->ctx_size)) {
            R_free(ctx->cipher_data);
            ctx->cipher_data = NULL;
        }
    }
    if ((cipher != NULL) && (ctx->cipher_data == NULL) && (cipher->ctx_size > 0)) {
        if ((ctx->cipher_data = (char *)R_malloc(cipher->ctx_size)) == NULL) {
#line 95 /* the line number is part of the binary */
            EVPerr(EVP_F_EVP_CIPHER_CTX_SET_CIPHER, ERR_R_MALLOC_FAILURE);
            return (0);
        }
    }
    if (cipher != NULL) {
        ctx->cipher_data_size = cipher->ctx_size;
        if (cipher->ctx_size > 0) {
            memset(ctx->cipher_data, 0, cipher->ctx_size);
        }
        ctx->cipher = cipher;
    }
    ctx->key_len = 0;
    ctx->ex_long = 0;
    return (1);
}
