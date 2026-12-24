// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_am_rc6enc.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_am_rc6enc.c).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_am_rc6enc.c
/*
 * AM_RC6_ENCRYPT: the RC6 encryption method.
 */
#include "rcom/bsafe_amtype.h"
#include "rcom/rc6.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/bsafe_kitype.h"


/* Part of the function table of the RC6 block scrambler, scrambling half: says how much working memory it needs (196
   bytes). Out: 0, or 9 unless the number of rounds is 20.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int RC6EncryptQuery(unsigned int *contextLen, void *unused, unsigned int *pver)
{
    if (*pver != 20)
        return 9;
    *contextLen = 196;
    return 0;
}

static int RC6EncryptOp(RC6_KEY *ctx, void *out, const void *in);

/* Part of the function table of the RC6 block scrambler, scrambling half: sets up the round keys, with the set-up
   function made for the key's size (128, 192 or 256 bits) or the general one. Out: 0, or an error.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int RC6EncryptInit(RC6_KEY *ctx, ITEM *key, unsigned int *pver)
{
    int (*initFn)(RC6_KEY *, ITEM *, int) = A_RC6Init_20;
    int keyBits = key->len * 8;
    unsigned int ver = *pver;

    ctx->rounds = ver;
    if (ver != 20)
        return 9;
    ctx->encrypt = A_RC6Encrypt_20;
    ctx->decrypt = RC6EncryptOp;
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

/* Part of the function table of the RC6 block scrambler, scrambling half: scrambles one 16-byte block.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int RC6EncryptOp(RC6_KEY *ctx, void *out, const void *in)
{
    return ctx->encrypt(ctx, out, in);
}

/* Part of the function table of the RC6 block scrambler, scrambling half: stands in the place of what this half
   cannot do (unscrambling). Out: 9, "not supported".
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int RC6EncryptRestart(void)
{
    return 9;
}

/* Part of the function table of the RC6 block scrambler, scrambling half: gives its block size, 16 bytes. Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int RC6EncryptBlockLen(void *ctx, unsigned int *blockLen)
{
    *blockLen = 16;
    return 0;
}

extern A_BlockCipherAlga bsafe_am_rc6enc_A_RC6_ENCRYPT_ALGA;

extern B_AlgorithmMethod AM_RC6_ENCRYPT;
