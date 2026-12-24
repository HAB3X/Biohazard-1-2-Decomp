// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_am_desededec.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_am_desededec.c).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_am_desededec.c
/*
 * AM_DES_EDE_DECRYPT: the triple DES (EDE) decryption method. The context holds three key
 * schedules of 32 words; the key is three 8-byte DES keys.
 */
#include "rcom/bsafe_amtype.h"
#include "rcom/descore.h"
#include "rcom/desimpl.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/bsafe_kitype.h"


/* Part of the function table of triple DES (DES applied three times with three keys), unscrambling half: says how
   much working memory it needs (384 bytes). Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int DESEDEDecryptQuery(unsigned int *contextLen)
{
    *contextLen = 384;
    return 0;
}

/* Part of the function table of triple DES, unscrambling half: builds the three sets of round keys in the order that
   undoes the scrambling (third key, second, first). Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int DESEDEDecryptSetup(DES_LONG *ctx, DES_LONG *key)
{
    DESDecryptInit(ctx + 64, key);
    DESEncryptInit(ctx + 32, key + 2);
    DESDecryptInit(ctx, key + 4);
    return 0;
}

/* Part of the function table of triple DES, unscrambling half: unscrambles one 8-byte block. Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int DESEDEDecryptBlock(void *ctx, void *out, void *in)
{
    DES_EDE(ctx, out, in);
    return 0;
}

/* Part of the function table of triple DES, unscrambling half: stands in the place of what this half cannot do
   (scrambling). Out: 9, "not supported".
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int DESEDEDecryptRestart(void)
{
    return 9;
}

/* Part of the function table of triple DES, unscrambling half: gives its block size, 8 bytes. Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int DESEDEDecryptBlockLen(void *ctx, unsigned int *blockLen)
{
    *blockLen = 8;
    return 0;
}

extern A_BlockCipherAlga bsafe_am_desededec_A_DES_EDE_DECRYPT_ALGA;

extern B_AlgorithmMethod AM_DES_EDE_DECRYPT;
