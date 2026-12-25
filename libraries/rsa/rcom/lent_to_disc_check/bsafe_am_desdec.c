// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_am_desdec.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_am_desdec.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_am_desdec.c
/*
 * AM_DES_DECRYPT: the DES decryption method.
 */
#include "rcom/bsafe_amtype.h"
#include "rcom/descore.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/bsafe_kitype.h"


/* DES is a standard way to scramble data 8 bytes at a time with a key. One of the DES unscrambler's routines, which the
   library calls from a list: says how much working memory it needs (128 bytes). Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int DESDecryptQuery(unsigned int *contextLen)
{
    *contextLen = 128;
    return 0;
}

/* One of the DES unscrambler's routines, which the library calls from a list: builds the round keys from the key: the
   16 working keys DES makes, one for each pass over a block. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int DESDecryptSetup(DES_LONG *ctx, DES_LONG *key)
{
    DESDecryptInit(ctx, key);
    return 0;
}

/* One of the DES unscrambler's routines, which the library calls from a list: unscrambles one 8-byte block. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int DESDecryptBlock(DES_LONG *ctx, DES_LONG *out, DES_LONG *in)
{
    DES(ctx, out, in);
    return 0;
}

/* One of the DES unscrambler's routines, which the library calls from a list: takes the place of the scrambling
   routine, which this half does not have, and only answers 9 ("not supported"). RSA named it Restart.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int DESDecryptRestart(void)
{
    return 9;
}

/* One of the DES unscrambler's routines, which the library calls from a list: gives its block size, 8 bytes. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int DESDecryptBlockLen(void *ctx, unsigned int *blockLen)
{
    *blockLen = 8;
    return 0;
}

extern A_BlockCipherAlga bsafe_am_desdec_A_DES_DECRYPT_ALGA;

extern B_AlgorithmMethod AM_DES_DECRYPT;
