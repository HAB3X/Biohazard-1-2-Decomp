// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD73A8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C3FE90 ssl_cipher_methods
#define D_00C3FEB0 ssl_digest_methods
#define func_00BB2990 EVP_enc_null
#define func_00BD73A8 ssl_cipher_get_evp

typedef struct env_md_st EVP_MD;
typedef struct evp_cipher_st EVP_CIPHER;
extern EVP_CIPHER *func_00BB2990(void);
typedef struct ssl_cipher_st {
    unsigned char reserved_00[16];
    unsigned long algorithms;
    unsigned char reserved_18[16];
} SSL_CIPHER;
extern EVP_CIPHER *D_00C3FE90[7];
extern EVP_MD *D_00C3FEB0[2];


// src: PES6 src/overlays/https/func_00BD73A8.c func_00BD73A8
int func_00BD73A8(SSL_CIPHER *c, EVP_CIPHER **enc, EVP_MD **md) {
    int i;
    if (c == ((void *)0))
        return 0;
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

    if ((i < 0) || (i > 7))
        *enc = (void *)0;
    else {
        if (i == 6)
            *enc = func_00BB2990();
        else
            *enc = D_00C3FE90[i];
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

    if ((i < 0) || (i > 2))
        *md = (void *)0;
    else
        *md = D_00C3FEB0[i];
    if (((*enc) != ((void *)0)) && ((*md) != ((void *)0)))
        return 1;
    else
        return 0;
}
