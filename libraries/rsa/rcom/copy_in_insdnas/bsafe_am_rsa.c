// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_am_rsa.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library (its BSAFE part), the function table of RSA,
   used for both directions. The DNAS check (Sony's disc and network check, run before File 2 goes online) uses this
   library to scramble, unscramble and check its data; the player sees only the check's progress. Names are RSA's,
   from the RCOM 1.1.0 source in open-bn (the published source of Sony's BB Navigator). Words such as function table,
   RSA, public key, power sum and record are explained in libraries/README.md. Error numbers here are the inner ones
   (7 wrong modulus length), listed in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_am_rsa.c
#include "rcom/bsafe.h"
#include "rcom/alg.h"
#include "rcom/bsafe_kitype.h"

/* Says how much working memory RSA needs: 64 bytes. Out: 0, or 7 ("wrong modulus length") for a key of more than
   2,048 bits. Runs during the DNAS check, when an RSA scrambler starts.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int PKCSRSAQuery(unsigned int *contextLen, ITEM *key)
{
    if (A_IntegerBits(key->data, key->len) > 2048)
        return 7;
    *contextLen = 64;
    return 0;
}

/* Sets up the RSA working record: first its table of big-number sums, where the seven zeros pick the library's own
   sums in all seven places (a caller could give its own instead), then the key. Out: 0, or ALG_RSAInit's error. Runs
   during the DNAS check, when an RSA scrambler starts.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int PKCSRSAInit(ALG_RSAContext *ctx, A_RSA_KEY *info)
{
    A_SetModularOperations(ctx->modOps, 0, 0, 0, 0, 0, 0, 0);
    return ALG_RSAInit(ctx, info);
}

/* Does the RSA power sum on the data: each block of the key's size goes in and comes out as one number. The last
   value is the cancel check (a function long sums call now and then, so a caller can stop them). Out: 0, or an
   error. Runs during the DNAS check, when it scrambles or checks data with RSA.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int PKCSRSAUpdate(ALG_RSAContext *ctx, unsigned char *out, unsigned int *outLen, int maxOutLen,
                         const unsigned char *in, unsigned int inLen, void *surrender)
{
    return ALG_RSAUpdate(ctx, out, outLen, maxOutLen, in, inLen, surrender);
}

/* Finishes RSA: there is no more output, so the output length is 0. Out: ALG_RSAFinal's answer (0, or an error when
   part of a block was left). Runs during the DNAS check, when an RSA message ends.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int PKCSRSAFinal(ALG_RSAContext *ctx, void *out, unsigned int *outLen, void *maxOutLen)
{
    *outLen = 0;
    return ALG_RSAFinal(ctx);
}

/* Says how long the output will be for an input of a given length: rounded up to whole blocks (the key's size in
   bytes). Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Gives the block size, the key's size in bytes. Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int PKCSRSABlockLen(unsigned int *ctx, unsigned int *blockLen)
{
    *blockLen = *ctx;
    return 0;
}

/* Arranges for the RSA working record (its working memory) to be cleaned up by ALG_RSAContextDestroy when it is
   freed. Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int PKCSRSASetContextDestructor(BsafePoolEntry *entry)
{
    entry->destructor = (BsafeDestructorFn)ALG_RSAContextDestroy;
    return 0;
}
