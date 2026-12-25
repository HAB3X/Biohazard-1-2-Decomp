// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_am_rc6dec.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library (its BSAFE part), the function table of RC6
   (a block scrambler RSA made, with 16-byte blocks) for unscrambling. The DNAS check (Sony's disc and network check,
   run before File 2 goes online) uses this library to scramble, unscramble and check its data; the player sees only
   the check's progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn (the published source of Sony's BB
   Navigator). Words such as function table, block scrambler, round and round keys are explained in
   libraries/README.md. A block scrambler's function table has a place for scrambling one block and a place for
   unscrambling one; a table made for one direction puts a "not supported" stand-in in the other place.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_am_rc6dec.c
#include "rcom/rc6.h"
#include "rcom/bsafe_aitype.h"

/* Says how much working memory RC6 unscrambling needs: 196 bytes (its round keys and settings). Only 20 rounds are
   supported. Out: 0, or 9 ("not supported") for any other number of rounds.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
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

/* Sets RC6 up for unscrambling: stores the number of rounds, which must be 20, fills the record's two block places,
   and works out the round keys with the set-up made for the key's size (128, 192 or 256 bits) or the general one.
   Out: 0, 9 ("not supported") for another number of rounds, or the set-up's error.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int RC6DecryptInit(RC6_KEY *ctx, ITEM *key, unsigned int *pver)
{
    int (*initFn)(RC6_KEY *, ITEM *, int) = A_RC6Init_20;
    int keyBits = key->len * 8;
    unsigned int ver = *pver;

    /* Keep the number of rounds; only 20 is supported. */
    ctx->rounds = ver;
    if (ver != 20)
        return 9;
    /* The scrambling place gets the "not supported" stand-in; the unscrambling place gets RC6's 20-round
       unscrambler. */
    ctx->encrypt = RC6DecryptRestart;
    ctx->decrypt = A_RC6Decrypt_20;
    /* Pick the round-key set-up made for this key size; other sizes use the general one. */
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

/* Unscrambles one 16-byte block through the unscrambling place the set-up filled. Out: 0, or the unscrambler's
   error.
   Runs during the DNAS check, once for each block it unscrambles.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int RC6DecryptOp(RC6_KEY *ctx, void *out, const void *in)
{
    return ctx->decrypt(ctx, out, in);
}

/* Fills the scrambling places (in the table and in the record), which an unscrambling RC6 cannot do (RSA named this
   stand-in Restart). Out: 9, "not supported".
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int RC6DecryptRestart(void)
{
    return 9;
}

/* Gives RC6's block size, 16 bytes. Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int RC6DecryptBlockLen(void *ctx, unsigned int *blockLen)
{
    *blockLen = 16;
    return 0;
}
