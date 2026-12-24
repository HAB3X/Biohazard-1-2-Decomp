// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_am_desenc.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_am_desenc.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_am_desenc.c
/*
 * AM_DES_ENCRYPT: the DES encryption method.
 */
#include "rcom/descore.h"

/* Part of the function table of the DES block scrambler, scrambling half: says how much working memory it needs (128
   bytes). Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0/bsafe_am_desenc.c
static int DESEncryptQuery(unsigned int *contextLen)
{
    *contextLen = 128;
    return 0;
}

/* Part of the function table of the DES block scrambler, scrambling half: builds the round keys from the key. Out:
   0.
   Games: File 2 only.
   Versions: Japanese. */
static int DESEncryptSetup(DES_LONG *ctx, DES_LONG *key)
{
    DESEncryptInit(ctx, key);
    return 0;
}

/* Part of the function table of the DES block scrambler, scrambling half: scrambles one 8-byte block. Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
static int DESEncryptBlock(DES_LONG *ctx, DES_LONG *out, DES_LONG *in)
{
    DES(ctx, out, in);
    return 0;
}

/* Part of the function table of the DES block scrambler, scrambling half: stands in the place of what this half
   cannot do (unscrambling). Out: 9, "not supported".
   Games: File 2 only.
   Versions: Japanese. */
static int DESEncryptRestart(void)
{
    return 9;
}

/* Part of the function table of the DES block scrambler, scrambling half: gives its block size, 8 bytes. Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
static int DESEncryptBlockLen(void *ctx, unsigned int *blockLen)
{
    *blockLen = 8;
    return 0;
}
