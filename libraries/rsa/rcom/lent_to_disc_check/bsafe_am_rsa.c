// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_am_rsa.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_am_rsa.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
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


/* RSA scrambles data with a key pair: a public key that anyone may have, and a private key kept secret. One of the
   routines of RSA with a public key, which the library calls from a list: says how much working memory it needs (64
   bytes). Out: 0, or 7 for a key of more than 2,048 bits (256 bytes).
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int PKCSRSAQuery(unsigned int *contextLen, ITEM *key)
{
    if (A_IntegerBits(key->data, key->len) > 2048)
        return 7;
    *contextLen = 64;
    return 0;
}

/* One of the routines of RSA with a public key, which the library calls from a list: sets up the RSA working record
   (the memory it keeps while it runs) with the library's own big-number sums. Out: 0, or the set-up's error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int PKCSRSAInit(ALG_RSAContext *ctx, A_RSA_KEY *info)
{
    A_SetModularOperations(ctx->modOps, 0, 0, 0, 0, 0, 0, 0);
    return ALG_RSAInit(ctx, info);
}

/* One of the routines of RSA with a public key, which the library calls from a list: works the key's sum on the data
   (raises it to the key's power, keeping the remainder after dividing by the key's number). Out: 0, or the sum's error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int PKCSRSAUpdate(ALG_RSAContext *ctx, unsigned char *out, unsigned int *outLen, int maxOutLen,
                         const unsigned char *in, unsigned int inLen, void *surrender)
{
    return ALG_RSAUpdate(ctx, out, outLen, maxOutLen, in, inLen, surrender);
}

/* One of the routines of RSA with a public key, which the library calls from a list: finishes; there is no more output.
   Out: 0, or the finish's error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int PKCSRSAFinal(ALG_RSAContext *ctx, void *out, unsigned int *outLen, void *maxOutLen)
{
    *outLen = 0;
    return ALG_RSAFinal(ctx);
}

/* One of the routines of RSA with a public key, which the library calls from a list: says how long the output will be
   for a given input, rounded up to whole blocks. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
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

/* One of the routines of RSA with a public key, which the library calls from a list: gives the block size, which is the
   key's size in bytes. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int PKCSRSABlockLen(unsigned int *ctx, unsigned int *blockLen)
{
    *blockLen = *ctx;
    return 0;
}

/* One of the routines of RSA with a public key, which the library calls from a list: arranges for the RSA working
   record to be wiped when its memory is freed. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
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
