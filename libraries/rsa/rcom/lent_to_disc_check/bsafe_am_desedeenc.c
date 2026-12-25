// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_am_desedeenc.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_am_desedeenc.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_am_desedeenc.c
/*
 * AM_DES_EDE_ENCRYPT: the triple DES (EDE) encryption method. The context holds three key
 * schedules of 32 words; the key is three 8-byte DES keys.
 */
#include "rcom/bsafe_amtype.h"
#include "rcom/descore.h"
#include "rcom/desimpl.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/bsafe_kitype.h"


/* Triple DES scrambles each 8-byte block with DES (a standard scrambler) three times, with three keys. One of the
   triple DES scrambler's routines, which the library calls from a list: says how much working memory it needs (384
   bytes). Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int DESEDEEncryptQuery(unsigned int *contextLen)
{
    *contextLen = 384;
    return 0;
}

/* One of the triple DES scrambler's routines, which the library calls from a list: builds the three sets of round keys
   (the 16 working keys DES makes from each key): first key, second, third. The second set is built the unscrambling
   way, because triple DES scrambles, unscrambles, then scrambles again. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int DESEDEEncryptSetup(DES_LONG *ctx, DES_LONG *key)
{
    DESEncryptInit(ctx, key);
    DESDecryptInit(ctx + 32, key + 2);
    DESEncryptInit(ctx + 64, key + 4);
    return 0;
}

/* One of the triple DES scrambler's routines, which the library calls from a list: scrambles one 8-byte block. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int DESEDEEncryptBlock(void *ctx, void *out, void *in)
{
    DES_EDE(ctx, out, in);
    return 0;
}

/* One of the triple DES scrambler's routines, which the library calls from a list: takes the place of the unscrambling
   routine, which this half does not have, and only answers 9 ("not supported"). RSA named it Restart.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int DESEDEEncryptRestart(void)
{
    return 9;
}

/* One of the triple DES scrambler's routines, which the library calls from a list: gives its block size, 8 bytes. Out:
   0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int DESEDEEncryptBlockLen(void *ctx, unsigned int *blockLen)
{
    *blockLen = 8;
    return 0;
}

extern A_BlockCipherAlga bsafe_am_desedeenc_A_DES_EDE_ENCRYPT_ALGA;

extern B_AlgorithmMethod AM_DES_EDE_ENCRYPT;
