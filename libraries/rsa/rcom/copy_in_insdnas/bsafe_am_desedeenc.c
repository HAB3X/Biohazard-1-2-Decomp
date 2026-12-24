// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_am_desedeenc.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_am_desedeenc.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_am_desedeenc.c
/*
 * AM_DES_EDE_ENCRYPT: the triple DES (EDE) encryption method. The context holds three key
 * schedules of 32 words; the key is three 8-byte DES keys.
 */
#include "rcom/descore.h"
#include "rcom/desimpl.h"

/* Part of the function table of triple DES, scrambling half: says how much working memory it needs (384 bytes). Out:
   0.
   Games: File 2 only.
   Versions: Japanese. */
static int DESEDEEncryptQuery(unsigned int *contextLen)
{
    *contextLen = 384;
    return 0;
}

/* Part of the function table of triple DES, scrambling half: builds the three sets of round keys (first key, second,
   third). Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
static int DESEDEEncryptSetup(DES_LONG *ctx, DES_LONG *key)
{
    DESEncryptInit(ctx, key);
    DESDecryptInit(ctx + 32, key + 2);
    DESEncryptInit(ctx + 64, key + 4);
    return 0;
}

/* Part of the function table of triple DES, scrambling half: scrambles one 8-byte block. Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
static int DESEDEEncryptBlock(void *ctx, void *out, void *in)
{
    DES_EDE(ctx, out, in);
    return 0;
}

/* Part of the function table of triple DES, scrambling half: stands in the place of what this half cannot do
   (unscrambling). Out: 9, "not supported".
   Games: File 2 only.
   Versions: Japanese. */
static int DESEDEEncryptRestart(void)
{
    return 9;
}

/* Part of the function table of triple DES, scrambling half: gives its block size, 8 bytes. Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
static int DESEDEEncryptBlockLen(void *ctx, unsigned int *blockLen)
{
    *blockLen = 8;
    return 0;
}
