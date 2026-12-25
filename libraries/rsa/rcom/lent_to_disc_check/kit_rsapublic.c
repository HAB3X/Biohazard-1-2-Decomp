// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > kit_rsapublic.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (kit_rsapublic.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/kit_rsapublic.c
/*
 * KIT_RSAPublic: the key info type of an RSA public key; its MakeInfo takes the modulus and the
 * public exponent of a multi-prime private key.
 */

#include "rcom/aglobal.h"
#include "rcom/bsafe_kitype.h"
#include "rcom/bsafe.h"


extern B_KeyInfoType KIT_RSAPublic;

/* Hands back the descriptor for a key given as an RSA public key (modulus and public exponent). (A key is put into a
   key record, or read back from it, by naming one of these forms.) Out: 1.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int KI_RSAPublic(void **info)
{
    *info = &KIT_RSAPublic;
    return 1;
}

/* Stores an RSA public key, its modulus and public exponent, in a key record. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int KIT_RSAPublicAddInfo(void *ctx, void *header)
{
    void *buf;
    ITEM layout[2];
    ITEM *items[2];
    int status;

    status = B_MemoryPoolAlloc(ctx, &buf, 16);
    if (status != 0)
        return status;

    items[0] = &layout[0];
    items[1] = &layout[1];
    status = AllocAndCopyIntegerItems(buf, header, &layout[0], items, 2, ctx);
    if (status != 0)
        return status;

    return B_InfoCacheAddInfo(ctx, &KIT_RSAPublic, buf);
}

/* Gives the public half of a key record's RSA private key: its modulus and public exponent. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int KIT_RSAPublicMakeInfo(void **out, void *key)
{
    unsigned int *data;
    unsigned int *dst;
    int status = B_KeyGetInfo(key, (void **)&data, &KIT_PKCS_RSAMultiPrimePrivate);
    if (status != 0)
        return status;
    status = B_MemoryPoolAlloc(key, out, 16);
    if (status != 0)
        return status;
    dst = *out;
    dst[0] = data[0];
    dst[1] = data[1];
    dst[2] = data[2];
    dst[3] = data[3];
    return 0;
}
