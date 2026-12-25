// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_am_desedeenc.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library (its BSAFE part), the function table of
   triple DES (DES three times over with three 8-byte keys: scramble with the first, unscramble with the second,
   scramble with the third) for scrambling. The DNAS check (Sony's disc and network check, run before File 2 goes
   online) uses this library to scramble, unscramble and check its data; the player sees only the check's progress.
   Names are RSA's, from the RCOM 1.1.0 source in open-bn (the published source of Sony's BB Navigator). Words such
   as function table, block scrambler and round keys are explained in libraries/README.md. The working memory holds
   three sets of round keys of 128 bytes each (at 0, 128 and 256 bytes in); the key is the three 8-byte keys one
   after another.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_am_desedeenc.c
#include "rcom/descore.h"
#include "rcom/desimpl.h"

/* Says how much working memory triple DES scrambling needs: 384 bytes (three sets of round keys of 128 bytes). Out:
   0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int DESEDEEncryptQuery(unsigned int *contextLen)
{
    *contextLen = 384;
    return 0;
}

/* Works out the three sets of round keys for triple DES: scramble with the first key, unscramble with the second
   (the middle step of triple DES goes the other way, so its set uses the unscrambling set-up), scramble with the
   third. Out: 0. Runs during the DNAS check, when a triple DES scrambler starts.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int DESEDEEncryptSetup(DES_LONG *ctx, DES_LONG *key)
{
    /* ctx counts 4-byte words: +32 is the second set (128 bytes in), +64 the third (256 bytes in); key + 2 and key +
       4 are the second and third keys (8 and 16 bytes in). */
    DESEncryptInit(ctx, key);
    DESDecryptInit(ctx + 32, key + 2);
    DESEncryptInit(ctx + 64, key + 4);
    return 0;
}

/* Scrambles one 8-byte block with triple DES. Out: 0. Runs during the DNAS check, once for each block it scrambles.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int DESEDEEncryptBlock(void *ctx, void *out, void *in)
{
    DES_EDE(ctx, out, in);
    return 0;
}

/* Fills the table's unscrambling place, which a scrambling table cannot do (RSA named this stand-in Restart). Out:
   9, "not supported".
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int DESEDEEncryptRestart(void)
{
    return 9;
}

/* Gives triple DES's block size, 8 bytes. Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int DESEDEEncryptBlockLen(void *ctx, unsigned int *blockLen)
{
    *blockLen = 8;
    return 0;
}
