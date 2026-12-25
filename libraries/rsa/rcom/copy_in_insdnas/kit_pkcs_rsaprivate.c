// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > kit_pkcs_rsaprivate.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library, the key descriptors for an RSA private key:
   the usual form with two secret primes (PKCS #1), and the form with any number of primes. The library stores both
   in the many-prime form. The DNAS check (Sony's disc and network check, run before File 2 goes online) uses the
   library to scramble, unscramble and check its data; the player sees only the check's progress. Names are RSA's,
   from the RCOM 1.1.0 source in open-bn (the published source of Sony's BB Navigator). Words such as descriptor,
   private key and joining the answers (CRT) are explained in libraries/README.md. A private key's parts: the modulus
   (n), the public power (e), the private power (d); for each secret prime the prime and its own smaller power; and
   the joining numbers (one fewer than the primes), each the inverse of a prime, which the fast private-key sum uses
   to join its answers.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/kit_pkcs_rsaprivate.c
/* This overlay's C already defines these under their address names. */
#define B_InfoCacheAddInfo func_006BC940
#define B_KeyGetInfo func_006BCA88
#define T_free func_006C8E58


#include "rcom/aglobal.h"
#include "rcom/bsafe_kitype.h"
#include "rcom/bsafe.h"

extern B_KeyInfoType KIT_PKCS_RSAPrivate;
extern B_KeyInfoType KIT_PKCS_RSAMultiPrimePrivate;

/* Hands back the key descriptor for an RSA private key with two secret primes. A key is put into a key record, or
   read back from it, by naming one of these forms. Out: 1 (key descriptor functions answer 1 when they hand one
   back).
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int KI_PKCS_RSAPrivate(void **info)
{
    *info = &KIT_PKCS_RSAPrivate;
    return 1;
}

/* Hands back the key descriptor for an RSA private key with any number of secret primes. Out: 1 (key descriptor
   functions answer 1 when they hand one back).
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int KI_PKCS_RSAMultiPrimePrivate(void **info)
{
    *info = &KIT_PKCS_RSAMultiPrimePrivate;
    return 1;
}

/* Stores a two-prime RSA private key by handing it on as a many-prime key with two primes: the modulus, the two
   powers, the two primes, their two powers and the one joining number are pointed at in the caller's key, not
   copied. Out: 0, or an error from KIT_PKCS_RSAMultiPrimeAddInfo.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int KIT_PKCS_RSAPrivateAddInfo(void *ctx, KitRsaPrivateKey *header)
{
    KitMpKey mp;

    mp.n.data = header->modulus.data;
    mp.n.len = header->modulus.len;
    mp.e.data = header->publicExponent.data;
    mp.e.len = header->publicExponent.len;
    mp.d.data = header->privateExponent.data;
    mp.d.len = header->privateExponent.len;
    mp.primeCount = 2;
    mp.primes = header->prime;
    mp.exps = header->primeExponent;
    mp.coeffs = &header->coefficient;

    return KIT_PKCS_RSAMultiPrimeAddInfo(ctx, &mp);
}

/* Stores an RSA private key with several secret primes in the key record's own memory: the modulus, the two powers,
   then for each prime the prime itself and its power, and the joining numbers (one fewer than the primes). Out: 0,
   or BE_ALLOC when memory runs out. Runs during the DNAS check, when it gives a key record a private key.
   Name: RSA's, from the RCOM source in open-bn.

   Step map: 1 make two lists of 3 * primes + 2 places (3 for n, e and d, then the primes, their powers and the
   joining numbers), one pointing into the caller's key and one into the new copy; 2 take memory for the copy and its
   three lists; 3 fill the two lists; 4 copy each part; 5 free the two lists and note the copy in the key record.

   Games: File 2 only.
   Versions: Japanese. */
int KIT_PKCS_RSAMultiPrimeAddInfo(void *ctx, KitMpKey *header)
{
    KitMpKey *info;
    ITEM **src;
    ITEM **dst;
    int status;
    int n;
    int i, k;

    info = 0;
    dst = 0;
    /* Step 1: places for n, e and d, then primes + powers + (primes - 1) joining numbers. */
    n = 3 * header->primeCount + 2;

    do {
        status = BE_ALLOC;
        if ((src = (ITEM **)T_malloc(n * sizeof(ITEM *))) == 0)
            break;
        if ((dst = (ITEM **)T_malloc(n * sizeof(ITEM *))) == 0)
            break;
        /* Step 2: the copy, and its lists of primes, powers and joining numbers (one fewer). */
        if ((status = B_MemoryPoolAlloc(ctx, (void **)&info, sizeof(KitMpKey))) != 0)
            break;
        if ((status = B_MemoryPoolAlloc(ctx, (void **)&info->primes,
                                   header->primeCount * sizeof(ITEM))) != 0)
            break;
        if ((status = B_MemoryPoolAlloc(ctx, (void **)&info->exps,
                                   header->primeCount * sizeof(ITEM))) != 0)
            break;
        if ((status = B_MemoryPoolAlloc(ctx, (void **)&info->coeffs,
                                   (header->primeCount - 1U) * sizeof(ITEM))) != 0)
            break;

        /* Step 3: the first three places are n, e and d. */
        src[0] = &header->n;
        src[1] = &header->e;
        src[2] = &header->d;
        dst[0] = &info->n;
        dst[1] = &info->e;
        dst[2] = &info->d;

        k = 3;
        i = 0;
        /* For each prime: the prime, then its power (primes places on); then a joining number (twice that on), for
           every prime but the last. */
        for (;;) {
            src[k] = &header->primes[i];
            dst[k] = &info->primes[i];
            src[k + header->primeCount] = &header->exps[i];
            dst[k + header->primeCount] = &info->exps[i];
            if (i == header->primeCount - 1)
                break;
            src[k + 2 * header->primeCount] = &header->coeffs[i];
            dst[k + 2 * header->primeCount] = &info->coeffs[i];
            k++;
            i++;
        }
        info->primeCount = header->primeCount;

        /* Step 4: copy each part into the key record's memory, without zero bytes in front. */
        for (k = 0; k < n; k++) {
            status = AllocAndCopyIntegerItems(dst[k], src[k], src[0], src, 1, ctx);
            if (status != 0)
                break;
        }
    } while (0);

    /* Step 5: free the two lists; on success note the copy in the key record. */
    T_free(src);
    T_free(dst);
    if (status != 0)
        return status;
    return B_InfoCacheAddInfo(ctx, &KIT_PKCS_RSAMultiPrimePrivate, info);
}

/* Gives a key record's RSA private key in the two-prime form, worked out from the stored many-prime form; the key
   must have exactly two primes. The parts are pointed at, not copied. Out: 0, BE_KEY_INFO for a key with another
   number of primes, or BE_ALLOC. Runs during the DNAS check, when the two-prime form of a private key is asked for.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int KIT_PKCS_RSAPrivateMakeInfo(KitRsaPrivateKey **out, void *key)
{
    KitMpKey *data;
    KitRsaPrivateKey *dst;
    int status = B_KeyGetInfo(key, (void **)&data, &KIT_PKCS_RSAMultiPrimePrivate);
    if (status != 0)
        return status;
    if (data->primeCount != 2)
        return BE_KEY_INFO;
    if ((status = B_MemoryPoolAlloc(key, (void **)out, sizeof(KitRsaPrivateKey))) != 0)
        return status;
    dst = *out;
    dst->modulus.data = data->n.data;
    dst->modulus.len = data->n.len;
    dst->publicExponent.data = data->e.data;
    dst->publicExponent.len = data->e.len;
    dst->privateExponent.data = data->d.data;
    dst->privateExponent.len = data->d.len;
    dst->prime[0].data = data->primes[0].data;
    dst->prime[0].len = data->primes[0].len;
    dst->prime[1].data = data->primes[1].data;
    dst->prime[1].len = data->primes[1].len;
    dst->primeExponent[0].data = data->exps[0].data;
    dst->primeExponent[0].len = data->exps[0].len;
    dst->primeExponent[1].data = data->exps[1].data;
    dst->primeExponent[1].len = data->exps[1].len;
    dst->coefficient.data = data->coeffs[0].data;
    dst->coefficient.len = data->coeffs[0].len;
    return 0;
}

/* A many-prime private key cannot be worked out from any other form, so this always answers BE_KEY_INFO ("the key is
   not in a form that can give this one"; BE_WRONG_KEY_INFO, a different error, is for a key of the wrong size).
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int KIT_PKCS_RSAMultiPrimeMakeInfo(void)
{
    return BE_KEY_INFO;
}
