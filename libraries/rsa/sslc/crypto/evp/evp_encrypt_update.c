// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > evp > evp_encrypt_update.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (evp_encrypt_update.c). EVP_CIPHER_CTX_set_cipher and
   EVP_EncryptUpdate of SSL-C, not in SSLeay 0.9.0b.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - scrambling method (cipher: DES, triple DES, RC2, RC4): a way of scrambling data with a key so only a key holder can
     read it.
   - block: the fixed-size piece of data a method works on at a time (8 bytes for DES and RC2, 64 for MD5 and SHA-1).
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   - match: note, Code: note: notes for programmers on why a line is spelled as it is: only that spelling rebuilds the
     game's exact code.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* crypto/evp/evp_enc2.c */
#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "nethttp/sslc-2.1.0/crypto/evp/evp.h"

/* match: the method's scrambling function gives an answer that this code never reads; calling it as giving nothing
   rebuilds the same code. */
/* Feeds `inl` bytes in for scrambling (`outl` gets how many came out): the method works on whole blocks (8 bytes for
   DES), so whole blocks come out now and a part block waits in the record for more.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/evp/evp_encrypt_update.c EVP_EncryptUpdate
void EVP_EncryptUpdate(ctx, out, outl, in, inl) EVP_CIPHER_CTX *ctx;
unsigned char *out;
int *outl;
unsigned char *in;
int inl;
{
    int bl, i, b;

    bl = ctx->buf_len;
    b = ctx->cipher->block_size;
    *outl = 0;
    if (inl == 0) {
        if (bl != b) {
            return;
        }
    }
    if (bl != 0) {
        if ((bl + inl) < b) {
            memcpy(&(ctx->buf[bl]), in, inl);
            ctx->buf_len += inl;
            return;
        } else {
            i = b - bl;
            if (i != 0) {
                memcpy(&(ctx->buf[bl]), in, i);
            }
            ((void (*)())ctx->cipher->do_cipher)(ctx, out, ctx->buf, b);
            inl -= i;
            in += i;
            out += b;
            *outl += b;
        }
    }
    bl = inl % b;
    inl -= bl;
    if (inl > 0) {
        ((void (*)())ctx->cipher->do_cipher)(ctx, out, in, inl);
        *outl += inl;
    }
    if (bl != 0) {
        memcpy(ctx->buf, &(in[inl]), bl);
    }
    ctx->buf_len = bl;
}
