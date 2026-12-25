// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BD73A8.c */
/* netdnas: picks the cipher and the digest for an SSL cipher suite from the bits of its algorithm word. Returns 1 when
   both are found. SSL-C 2.1.0, the overlay's SSL library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
      src/overlays/https/func_00BD73A8.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - symbol, likely: line: a symbol is a name the game's name lists give a function; a "likely:" line is our best guess
     of the library's name for a function still named by its address.
   - fingerprint (digest: MD5, SHA-1): a short sum worked out from data; any change to the data changes the sum.
   - scrambling method (cipher: DES, triple DES, RC2, RC4): a way of scrambling data with a key so only a key holder can
     read it.
   - bit: one binary digit, 0 or 1; 8 bits make a byte.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define D_00758A80 f2_D_00744880
#define func_006E2E58 func_006D2590
#define D_00758A60 f2_D_00744860
#endif


typedef struct env_md_st EVP_MD;
typedef struct evp_cipher_st EVP_CIPHER;

/* the layout this binary uses: algorithms is at 0x10, where the SSLeay 0.9.1b header has it at 0xC */
typedef struct ssl_cipher_st {
    unsigned char unk00[0x10]; /* 0x00 */
    unsigned long algorithms;  /* 0x10 */
    unsigned char unk18[0x10]; /* 0x18 */
} SSL_CIPHER;

extern EVP_CIPHER *func_006E2E58(void); /* likely EVP_enc_null */
extern EVP_CIPHER *D_00758A60[7];       /* ciphers by index; filled in at run time */
extern EVP_MD *D_00758A80[2];           /* digests by index; filled in at run time */

/* The two size checks (above 7, above 2) would let one number past the end of each table through (the tables hold 7
   and 2 entries); the choices below never give those numbers, so nothing goes wrong. */
/* Finds the scrambling method and the fingerprint method that one cipher choice of a secure connection stands for.
   The choice keeps them as marks: 0x400 DES, 0x800 triple DES, 0x1000 RC4, 0x2000 RC2, 0x4000 IDEA, 0x10000 no
   scrambling (which takes the do-nothing method); 0x20000 MD5, 0x40000 SHA-1 (SSLeay's numbers). Each mark picks an
   entry of the library's tables of methods. Out: 1 when both methods are there, 0 when not.
   Likely library name: ssl_cipher_get_evp (SSLeay's ssl_ciph.c function, with the same marks).
   Part of the DNAS disc check's own copy of the library, used when you go online; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD73A8.c func_00BD73A8
int func_00706FC0(SSL_CIPHER *c, EVP_CIPHER **enc, EVP_MD **md) {
    int i;
    if (c == 0) {
        return 0;
    }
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

    default:
        i = -1;
        break;
    }

    if ((i < 0) || (i > 7)) {
        *enc = 0;
    } else {
        if (i == 6) {
            *enc = func_006E2E58();
        } else {
            *enc = D_00758A60[i];
        }
    }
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
        *md = 0;
    } else {
        *md = D_00758A80[i];
    }
    if (((*enc) != 0) && ((*md) != 0)) {
        return 1;
    } else {
        return 0;
    }
}
