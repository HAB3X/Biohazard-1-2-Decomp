// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD73A8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   ssl_cipher_get_evp: the cipher and digest a cipher suite's algorithm bits select; 0 unless both exist.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD73A8.c.
   Words: digest: a fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways); cipher: one
   way of scrambling data with a key (DES, RC2 and RC4 are three). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct env_md_st EVP_MD;

typedef struct evp_cipher_st EVP_CIPHER;

extern EVP_CIPHER *EVP_enc_null(void);

typedef struct ssl_cipher_st {
    unsigned char reserved_00[16];
    unsigned long algorithms;
    unsigned char reserved_18[16];
} SSL_CIPHER;

extern EVP_CIPHER *ssl_cipher_methods[7];

extern EVP_MD *ssl_digest_methods[2];

/* Finds the scrambling method and the fingerprint method a cipher choice stands for. Out: 1 when both are available,
   0 when not.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD73A8.c func_00BD73A8
int ssl_cipher_get_evp(SSL_CIPHER *c, EVP_CIPHER **enc, EVP_MD **md) {
    int i;
    if (c == ((void *)0)) {
        return 0;
    }
    /* The cipher choice's bits name its scrambling method: 0x400 DES, 0x800 triple DES, 0x1000 RC4, 0x2000 RC2, 0x4000
       IDEA, 0x10000 none. Each is a place in the table ssl_cipher_methods; "none" is the do-nothing method. */
    switch (c->algorithms & 0x0001Fc00L) {
    case 0x00000400L:
        i = 0;
        break;

    case 0x00000800L:
        i = 1;
        break;

    case 0x00001000L:
        i = 2;
        break;

    case 0x00002000L:
        i = 3;
        break;

    case 0x00004000L:
        i = 4;
        break;

    case 0x00010000L:
        i = 6;
        break;
        break;

    default:
        i = -1;
        break;
    }

    if ((i < 0) || (i > 7)) {
        *enc = (void *)0;
    } else {
        if (i == 6) {
            *enc = EVP_enc_null();
        } else {
            *enc = ssl_cipher_methods[i];
        }
    }
    /* The bits 0x20000 (MD5) and 0x40000 (SHA-1) name its fingerprint method, a place in ssl_digest_methods. */
    switch (c->algorithms & 0x00060000L) {
    case 0x00020000L:
        i = 0;
        break;

    case 0x00040000L:
        i = 1;
        break;

    default:
        i = -1;
        break;
    }

    if ((i < 0) || (i > 2)) {
        *md = (void *)0;
    } else {
        *md = ssl_digest_methods[i];
    }
    /* 1 only when both methods are in this build. */
    if (((*enc) != ((void *)0)) && ((*md) != ((void *)0))) {
        return 1;
    } else {
        return 0;
    }
}
