// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB4148.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   EVP_DecryptFinal: decrypts the last block and removes its padding, writing the plain bytes.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB4148.c.
   Words: cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three); error report a/b/c: a note kept in
   a list for a developer (no player sees it); a is the library part, b the function, c the fault, and a fault of 2048
   or more is one passed up from another part (2048 plus that part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

typedef struct evp_cipher_st {
    unsigned char reserved_00[4];
    int block_size;
    unsigned char reserved_08[20];
} EVP_CIPHER;

typedef struct evp_cipher_ctx_st {
    EVP_CIPHER *cipher;
    unsigned char reserved_04[4];
    int buf_len;
    unsigned char reserved_0c[64];
    unsigned char buf[8];
    unsigned char reserved_54[8300];
} EVP_CIPHER_CTX;

extern void EVP_EncryptUpdate(EVP_CIPHER_CTX *ctx, unsigned char *out, int *outl, unsigned char *in, int inl);

/* Finishes unscrambling: checks the filling at the end of the last block and writes out the real bytes before it.
   Out: 1, or 0 with an error noted for a bad ending.
   @bug: a final padding byte of 0 passes the checks and the whole block is returned. SSLeay does the same.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB4148.c func_00BB4148
int EVP_DecryptFinal(EVP_CIPHER_CTX *ctx, unsigned char *out, int *outl) {
    int i;
    int b;
    int n;
    *outl = 0;
    /* Methods that work in blocks (block size over 1 byte) end with a filled-out block; others have nothing left
       over. */
    b = ctx->cipher->block_size;
    if (b > 1) {
        /* The last block must be whole. */
        if (ctx->buf_len != b) {
            /* Error report 6/111/121 (EVP): the last block is not a whole block. */
            ERR_put_error(6, 111, 121, (void *)0, 0);
            return 0;
        }
        /* Unscramble the held-back last block (EVP_EncryptUpdate does both ways). */
        EVP_EncryptUpdate(ctx, ctx->buf, &n, ctx->buf, 0);
        if (n != b) {
            return 0;
        }
        /* Its last byte says how many filling bytes there are, and each of them must hold that same number. */
        n = ctx->buf[b - 1];
        if (n > b) {
            /* Error report 6/111/116 (EVP): the filling at the end is wrong (a wrong key or damaged data). */
            ERR_put_error(6, 111, 116, (void *)0, 0);
            return 0;
        }
        for (i = 0; i < n; i++) {
            if (ctx->buf[--b] != n) {
                /* Error report 6/111/116 (EVP): the filling at the end is wrong (a wrong key or damaged data). */
                ERR_put_error(6, 111, 116, (void *)0, 0);
                return 0;
            }
        }

        /* Copy out the real bytes in front of the filling. */
        n = ctx->cipher->block_size - n;
        for (i = 0; i < n; i++) {
            out[i] = ctx->buf[i];
        }

        *outl = n;
    } else {
        *outl = 0;
    }
    return 1;
}
