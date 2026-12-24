// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_am_rsa.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_am_rsa.c).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_am_rsa.c
/*
 * AM_RSA_ENCRYPT and AM_RSA_DECRYPT: the PKCS RSA methods, one table for both.
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_amtype.h"
#include "rcom/alg.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/bsafe_kitype.h"


/* Part of the function table of RSA with a public key: says how much working memory it needs (64 bytes). Out: 0, or
   7 for a key of more than 2,048 bits.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int PKCSRSAQuery(unsigned int *contextLen, ITEM *key)
{
    if (A_IntegerBits(key->data, key->len) > 2048)
        return 7;
    *contextLen = 64;
    return 0;
}

/* Part of the function table of RSA with a public key: sets up the RSA working record with the library's own
   big-number sums.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int PKCSRSAInit(ALG_RSAContext *ctx, A_RSA_KEY *info)
{
    A_SetModularOperations(ctx->modOps, 0, 0, 0, 0, 0, 0, 0);
    return ALG_RSAInit(ctx, info);
}

/* Part of the function table of RSA with a public key: does the RSA sum on the data.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int PKCSRSAUpdate(ALG_RSAContext *ctx, unsigned char *out, unsigned int *outLen, int maxOutLen,
                         const unsigned char *in, unsigned int inLen, void *surrender)
{
    return ALG_RSAUpdate(ctx, out, outLen, maxOutLen, in, inLen, surrender);
}

/* Part of the function table of RSA with a public key: finishes; there is no more output.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int PKCSRSAFinal(ALG_RSAContext *ctx, void *out, unsigned int *outLen, void *maxOutLen)
{
    *outLen = 0;
    return ALG_RSAFinal(ctx);
}

/* Part of the function table of RSA with a public key: says how long the output will be for a given input, rounded
   up to whole blocks. Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int PKCSRSAOutputLen(unsigned int *ctx, unsigned int *outLen, unsigned int inLen)
{
    unsigned int blockLen = *ctx;

    if (inLen % blockLen != 0) {
        inLen += blockLen - inLen % blockLen;
        *outLen = inLen;
    } else {
        *outLen = inLen;
    }
    return 0;
}

/* Part of the function table of RSA with a public key: gives the block size, which is the key's size in bytes. Out:
   0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int PKCSRSABlockLen(unsigned int *ctx, unsigned int *blockLen)
{
    *blockLen = *ctx;
    return 0;
}

/* Part of the function table of RSA with a public key: arranges for the RSA working record to be cleaned up with its
   memory. Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int PKCSRSASetContextDestructor(BsafePoolEntry *entry)
{
    entry->destructor = (BsafeDestructorFn)ALG_RSAContextDestroy;
    return 0;
}


extern A_PublicKeyAlga bsafe_am_rsa_A_PKCS_RSA_ALGA;

extern B_AlgorithmMethod AM_RSA_DECRYPT;
extern B_AlgorithmMethod AM_RSA_ENCRYPT;
