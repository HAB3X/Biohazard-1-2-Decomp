// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > kit_pkcs_rsaprivate.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (kit_pkcs_rsaprivate.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/kit_pkcs_rsaprivate.c
/*
 * KIT_PKCS_RSAPrivate and KIT_PKCS_RSAMultiPrimePrivate: the key info types of an RSA private key.
 * KIT_PKCS_RSAPrivateAddInfo turns a two-prime key into the multi-prime form (the arrays point into
 * the caller's key) and calls KIT_PKCS_RSAMultiPrimeAddInfo.
 */

#include "rcom/aglobal.h"
#include "rcom/bsafe_kitype.h"


#include "rcom/bsafe.h"

extern B_KeyInfoType KIT_PKCS_RSAPrivate;
extern B_KeyInfoType KIT_PKCS_RSAMultiPrimePrivate;

/* Hands back the descriptor for a key given as an RSA private key with two secret primes. (A key is put into a key
   record, or read back from it, by naming one of these forms.) Out: 1.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int KI_PKCS_RSAPrivate(void **info)
{
    *info = &KIT_PKCS_RSAPrivate;
    return 1;
}

/* Hands back the descriptor for a key given as an RSA private key with any number of secret primes. (A key is put into
   a key record, or read back from it, by naming one of these forms.) Out: 1.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int KI_PKCS_RSAMultiPrimePrivate(void **info)
{
    *info = &KIT_PKCS_RSAMultiPrimePrivate;
    return 1;
}

/* Stores a two-prime RSA private key, by handing it on as a many-prime key with two primes. Out: the answer of
   KIT_PKCS_RSAMultiPrimeAddInfo (0, or an error).
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Stores an RSA private key with several secret primes: copies the modulus, the two exponents, and for each prime the
   prime itself, its exponent and its joining number, into the key record's own memory. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
    n = 3 * header->primeCount + 2;

    do {
        status = BE_ALLOC;
        if ((src = (ITEM **)T_malloc(n * sizeof(ITEM *))) == 0)
            break;
        if ((dst = (ITEM **)T_malloc(n * sizeof(ITEM *))) == 0)
            break;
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

        src[0] = &header->n;
        src[1] = &header->e;
        src[2] = &header->d;
        dst[0] = &info->n;
        dst[1] = &info->e;
        dst[2] = &info->d;

        k = 3;
        i = 0;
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

        for (k = 0; k < n; k++) {
            status = AllocAndCopyIntegerItems(dst[k], src[k], src[0], src, 1, ctx);
            if (status != 0)
                break;
        }
    } while (0);

    T_free(src);
    T_free(dst);
    if (status != 0)
        return status;
    return B_InfoCacheAddInfo(ctx, &KIT_PKCS_RSAMultiPrimePrivate, info);
}

/* Gives a key record's RSA private key in the two-prime form; the key must have exactly two primes. Out: 0, or an
   error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int KIT_PKCS_RSAPrivateMakeInfo(KitRsaPrivateKey **out, void *key)
{
    KitMpKey *data;
    KitRsaPrivateKey *dst;
    int status = B_KeyGetInfo(key, (void **)&data, &KIT_PKCS_RSAMultiPrimePrivate);
    if (status != 0)
        return status;
    if (data->primeCount != 2)
        return BE_KEY_INFO;
    if ((status = B_MemoryPoolAlloc(key, (void **)out, 64)) != 0)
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

/* A many-prime private key cannot be made from any other form: always answers the "wrong key" error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int KIT_PKCS_RSAMultiPrimeMakeInfo(void)
{
    return BE_KEY_INFO;
}
