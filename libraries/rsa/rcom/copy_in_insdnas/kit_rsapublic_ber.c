// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > kit_rsapublic_ber.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library, the key descriptor for an RSA public key in
   its packed form, as certificates carry it: the standard wrapping (keyinfo_ber.c) holding a packed pair of whole
   numbers (modulus, public power). The DNAS check (Sony's disc and network check, run before File 2 goes online)
   uses RSA public keys to check signatures; the player sees only the check's progress. Names are RSA's, from the
   RCOM 1.1.0 source in open-bn (the published source of Sony's BB Navigator). Words such as descriptor, packed item
   and public key are explained in libraries/README.md. Two algorithm names (OIDs, standard numbers that name an
   algorithm) are accepted for RSA: rsaEncryption (1.2.840.113549.1.1.1) and the older 2.5.8.1.1.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/kit_rsapublic_ber.c
/* This overlay's C already defines these under their address names. */
#define B_KeyGetInfo func_006BCA88
#define B_MemoryPoolAdoptData func_006BCDD8
#define T_free func_006C8E58


#include "rcom/aglobal.h"
#include "rcom/bsafe_kitype.h"
#include "rcom/asn.h"
#include "rcom/bsafe.h"
#include "rcom/berder.h"

/* KIT_RSAPublicBER, the template of RSAPublicKey (a SEQUENCE of two INTEGERs) and the two
 * algorithm OIDs accepted (rsaEncryption 1.2.840.113549.1.1.1 and 2.5.8.1.1). */
extern B_KeyInfoType KIT_RSAPublicBER;

extern AsnTemplateEntry kit_rsapublic_ber_RSAPublicBERTemplate[];
extern unsigned char kit_rsapublic_ber_OID_rsaValue[];
extern unsigned char kit_rsapublic_ber_OID_rsaAltValue[];
extern ITEM kit_rsapublic_ber_OID_rsaAlt;
extern ITEM kit_rsapublic_ber_OID_rsa;

/* Hands back the key descriptor for an RSA public key in its packed form. A key is put into a key record, or read
   back from it, by naming one of these forms. Out: 1 (key descriptor functions answer 1 when they hand one back).
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int KI_RSAPublicBER(void **info)
{
    *info = &KIT_RSAPublicBER;
    return 1;
}

/* Stores an RSA public key that arrives packed, as in a certificate: unwraps it, checks the algorithm is RSA,
   unpacks the modulus and power, and stores them as an ordinary public key. Out: 0, BE_WRONG_KEY_INFO for another
   algorithm, or an error for badly packed data. Runs during the DNAS check, when it reads a public key from a
   certificate.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int KIT_RSAPublicBERAddInfo(void *ctx, ITEM *in)
{
    A_RSA_KEY pub;
    ITEM key;
    ITEM alg;
    ITEM params;
    void *values[3];
    int status;

    status = DecodePublicKeyInfo(&alg, &params, &key, in);
    if (status != 0)
        return status;
    /* The wrapping must name RSA, by either of its two OIDs. */
    if (B_ItemEqual(&alg, &kit_rsapublic_ber_OID_rsa) == 0 &&
        B_ItemEqual(&alg, &kit_rsapublic_ber_OID_rsaAlt) == 0)
        return BE_WRONG_KEY_INFO;
    /* The value list's three places (12 bytes), cleared; places 1 and 2 get where the modulus and the power go. */
    T_memset(values, 0, 12);
    values[1] = &pub.modulus;
    values[2] = &pub.exponent;
    status = _A_BSafeError(ASN_Decode(kit_rsapublic_ber_RSAPublicBERTemplate, 0, key.data,
                                      key.len, 0, values));
    if (status != 0)
        return status;
    return KIT_RSAPublicAddInfo(ctx, &pub);
}

/* Gives a key record's RSA public key in its packed form, made from the stored public key; the key record keeps the
   memory. Out: 0, or an error. Runs during the DNAS check, when a public key is asked for in packed form.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int KIT_RSAPublicBERMakeInfo(void **out, void *key)
{
    ITEM buf;
    void *values[3];
    A_RSA_KEY *info;
    ITEM *item;
    int status;

    status = B_KeyGetInfo(key, (void **)&info, &KIT_RSAPublic);
    if (status != 0)
        return status;
    status = B_MemoryPoolAlloc(key, out, 8);
    if (status != 0)
        return status;
    item = (ITEM *)*out;
    buf.data = 0;
    do {
        /* Step 1: pack the modulus and the power as a pair of whole numbers. */
        T_memset(values, 0, 12);
        values[1] = &info->modulus;
        values[2] = &info->exponent;
        if ((status = _A_BSafeError(ASN_EncodeAlloc(kit_rsapublic_ber_RSAPublicBERTemplate, 0,
                                                    values, &buf))) != 0)
            break;
        /* Step 2: put the pair in the standard wrapping, naming rsaEncryption with no settings, then hand that
           memory to the key record's pool. */
        if ((status = EncodePublicKeyInfoAlloc(item, &kit_rsapublic_ber_OID_rsa,
                                               &ASN_NullEncoding, &buf)) != 0)
            break;
        status = B_MemoryPoolAdoptData(key, (void **)&item->data, item->len);
    } while (0);
    /* Free the pair's memory; only the wrapped copy is kept. */
    T_free(buf.data);
    return status;
}
