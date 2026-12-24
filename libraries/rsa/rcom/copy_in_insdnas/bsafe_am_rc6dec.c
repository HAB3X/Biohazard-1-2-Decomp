// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_am_rc6dec.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_am_rc6dec.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_am_rc6dec.c
/*
 * AM_RC6_DECRYPT: the RC6 decryption method.
 */
#include "rcom/rc6.h"
#include "rcom/bsafe_aitype.h"

/* Part of the function table of the RC6 block scrambler, unscrambling half: says how much working memory it needs
   (196 bytes). Out: 0, or 9 unless the number of rounds is 20.
   Games: File 2 only.
   Versions: Japanese. */
static int RC6DecryptQuery(unsigned int *contextLen, void *unused, unsigned int *pver)
{
    if (*pver != 20)
        return 9;
    *contextLen = 196;
    return 0;
}

static int RC6DecryptRestart(void);

/* Part of the function table of the RC6 block scrambler, unscrambling half: sets up the round keys, with the set-up
   function made for the key's size (128, 192 or 256 bits) or the general one. Out: 0, or an error.
   Games: File 2 only.
   Versions: Japanese. */
static int RC6DecryptInit(RC6_KEY *ctx, ITEM *key, unsigned int *pver)
{
    int (*initFn)(RC6_KEY *, ITEM *, int) = A_RC6Init_20;
    int keyBits = key->len * 8;
    unsigned int ver = *pver;

    ctx->rounds = ver;
    if (ver != 20)
        return 9;
    ctx->encrypt = RC6DecryptRestart;
    ctx->decrypt = A_RC6Decrypt_20;
    switch (keyBits) {
    case 128:
        initFn = A_RC6Init_20_128;
        break;
    case 192:
        initFn = A_RC6Init_20_192;
        break;
    case 256:
        initFn = A_RC6Init_20_256;
        break;
    }
    return initFn(ctx, key, ver);
}

/* Part of the function table of the RC6 block scrambler, unscrambling half: unscrambles one 16-byte block.
   Games: File 2 only.
   Versions: Japanese. */
static int RC6DecryptOp(RC6_KEY *ctx, void *out, const void *in)
{
    return ctx->decrypt(ctx, out, in);
}

/* Part of the function table of the RC6 block scrambler, unscrambling half: stands in the place of what this half
   cannot do (scrambling). Out: 9, "not supported".
   Games: File 2 only.
   Versions: Japanese. */
static int RC6DecryptRestart(void)
{
    return 9;
}

/* Part of the function table of the RC6 block scrambler, unscrambling half: gives its block size, 16 bytes. Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
static int RC6DecryptBlockLen(void *ctx, unsigned int *blockLen)
{
    *blockLen = 16;
    return 0;
}
