// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > evp > evp_md_init.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (evp_md_init.c).
   EVP_MD_CTX_init: sizes and clears a digest context's state.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - fingerprint (digest: MD5, SHA-1): a short sum worked out from data; any change to the data changes the sum.
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   - #line lines: they set the source line number the error notes carry; the game's code holds those numbers, so they
     must stay.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "nethttp/sslc-2.1.0/crypto/evp/evp.h"

/* Gives a fingerprint working record the memory its method needs. Out: 1, or 0 when memory runs out.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/evp/evp_md_init.c EVP_MD_CTX_init
#line 11

int EVP_MD_CTX_init(ctx)
EVP_MD_CTX *ctx;
{
    ctx->flags = 0;
    if (ctx->digest != NULL) {
        if (ctx->md_data_size != ctx->digest->ctx_size) {
            if (ctx->md_data != NULL) {
                memset(ctx->md_data, 0, ctx->md_data_size);
                R_free(ctx->md_data);
            }
            ctx->md_data = (char *)R_malloc(ctx->digest->ctx_size);
            if (ctx->md_data == NULL) {
#line 71 /* the line number is part of the binary */
                EVPerr(EVP_F_EVP_MD_CTX_INIT, ERR_R_MALLOC_FAILURE);
                return (0);
            }
            ctx->md_data_size = ctx->digest->ctx_size;
        }
    }
    if (ctx->md_data != NULL) {
        memset(ctx->md_data, 0, ctx->md_data_size);
    }
    return (1);
}
