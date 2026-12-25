// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > kit_rsapublic.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library, the key descriptor for an RSA public key:
   its modulus (the huge number the remainders are taken by) and its public power (exponent). The DNAS check (Sony's
   disc and network check, run before File 2 goes online) uses RSA public keys to check signatures; the player sees
   only the check's progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn (the published source of Sony's
   BB Navigator). Words such as descriptor, RSA and public key are explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/kit_rsapublic.c
/* This overlay's C already defines these under their address names. */
#define B_InfoCacheAddInfo func_006BC940
#define B_KeyGetInfo func_006BCA88


#include "rcom/aglobal.h"
#include "rcom/bsafe_kitype.h"
#include "rcom/bsafe.h"

extern B_KeyInfoType KIT_RSAPublic;

/* Hands back the key descriptor for an RSA public key (modulus and public power). A key is put into a key record, or
   read back from it, by naming one of these forms. Out: 1 (key descriptor functions answer 1 when they hand one
   back).
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int KI_RSAPublic(void **info)
{
    *info = &KIT_RSAPublic;
    return 1;
}

/* Stores an RSA public key, its modulus and public power, in the key record's own memory. Out: 0, or BE_ALLOC when
   memory runs out. Runs during the DNAS check, when it gives a key record an RSA public key.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int KIT_RSAPublicAddInfo(void *ctx, void *header)
{
    void *buf;
    ITEM layout[2];
    ITEM *items[2];
    int status;

    status = B_MemoryPoolAlloc(ctx, &buf, sizeof(A_RSA_KEY));
    if (status != 0)
        return status;

    /* A sample two-entry record (modulus first, then the power) tells AllocAndCopyIntegerItems where the two entries
       sit, so it copies both from the caller's key. */
    items[0] = &layout[0];
    items[1] = &layout[1];
    status = AllocAndCopyIntegerItems(buf, header, &layout[0], items, 2, ctx);
    if (status != 0)
        return status;

    return B_InfoCacheAddInfo(ctx, &KIT_RSAPublic, buf);
}

/* Gives the public half of a key record's RSA private key: its modulus and public power, pointed at, not copied.
   Out: 0, or an error. Runs during the DNAS check, when the public key of a stored private key is asked for.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int KIT_RSAPublicMakeInfo(void **out, void *key)
{
    KitMpKey *data;
    A_RSA_KEY *dst;
    int status = B_KeyGetInfo(key, (void **)&data, &KIT_PKCS_RSAMultiPrimePrivate);
    if (status != 0)
        return status;
    status = B_MemoryPoolAlloc(key, out, sizeof(A_RSA_KEY));
    if (status != 0)
        return status;
    dst = *out;
    dst->modulus.data = data->n.data;
    dst->modulus.len = data->n.len;
    dst->exponent.data = data->e.data;
    dst->exponent.len = data->e.len;
    return 0;
}
