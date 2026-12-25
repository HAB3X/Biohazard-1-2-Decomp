// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_am_rc6enc.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_am_rc6enc.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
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


/* RC6 is a standard way to scramble data 16 bytes at a time with a key, in 20 passes (rounds) over each block. One of
   the RC6 scrambler's routines, which the library calls from a list: says how much working memory it needs (196 bytes).
   Out: 0, or 9 ("not supported") unless the number of rounds is 20.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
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

/* One of the RC6 scrambler's routines, which the library calls from a list: builds the round keys (the working keys
   made from the key, a pair for each pass), with the set-up routine made for the key's size (128, 192 or 256 bits, that
   is 16, 24 or 32 bytes) or the general one. Out: 0; 9 ("not supported") when the rounds are not 20; else the set-up's
   error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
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

/* One of the RC6 scrambler's routines, which the library calls from a list: scrambles one 16-byte block. The set-up
   also puts this routine in the unscrambling place, so it is what runs either way. Out: the answer of the routine it
   calls (0 when it worked).
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int RC6EncryptOp(RC6_KEY *ctx, void *out, const void *in)
{
    return ctx->encrypt(ctx, out, in);
}

/* One of the RC6 scrambler's routines, which the library calls from a list: takes the place of the unscrambling
   routine, which this half does not have, and only answers 9 ("not supported"). RSA named it Restart.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int RC6EncryptRestart(void)
{
    return 9;
}

/* One of the RC6 scrambler's routines, which the library calls from a list: gives its block size, 16 bytes. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int RC6EncryptBlockLen(void *ctx, unsigned int *blockLen)
{
    *blockLen = 16;
    return 0;
}

extern A_BlockCipherAlga bsafe_am_rc6enc_A_RC6_ENCRYPT_ALGA;

extern B_AlgorithmMethod AM_RC6_ENCRYPT;
