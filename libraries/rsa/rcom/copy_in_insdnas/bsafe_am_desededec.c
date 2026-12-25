// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_am_desededec.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_am_desededec.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_am_desededec.c
/*
 * AM_DES_EDE_DECRYPT: the triple DES (EDE) decryption method. The context holds three key
 * schedules of 32 words; the key is three 8-byte DES keys.
 */
#include "rcom/descore.h"
#include "rcom/desimpl.h"

/* Part of the function table of triple DES (DES applied three times with three keys), unscrambling half: says how
   much working memory it needs (384 bytes). Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
static int DESEDEDecryptQuery(unsigned int *contextLen)
{
    *contextLen = 384;
    return 0;
}

/* Part of the function table of triple DES, unscrambling half: builds the three sets of round keys in the order that
   undoes the scrambling (third key, second, first). Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
static int DESEDEDecryptSetup(DES_LONG *ctx, DES_LONG *key)
{
    DESDecryptInit(ctx + 64, key);
    DESEncryptInit(ctx + 32, key + 2);
    DESDecryptInit(ctx, key + 4);
    return 0;
}

/* Part of the function table of triple DES, unscrambling half: unscrambles one 8-byte block. Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
static int DESEDEDecryptBlock(void *ctx, void *out, void *in)
{
    DES_EDE(ctx, out, in);
    return 0;
}

/* Part of the function table of triple DES, unscrambling half: stands in the place of what this half cannot do
   (scrambling). Out: 9, "not supported".
   Games: File 2 only.
   Versions: Japanese. */
static int DESEDEDecryptRestart(void)
{
    return 9;
}

/* Part of the function table of triple DES, unscrambling half: gives its block size, 8 bytes. Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
static int DESEDEDecryptBlockLen(void *ctx, unsigned int *blockLen)
{
    *blockLen = 8;
    return 0;
}
