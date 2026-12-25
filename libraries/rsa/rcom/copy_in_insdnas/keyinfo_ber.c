// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > keyinfo_ber.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library, the standard wrapping of a key: a packed
   item that holds which algorithm the key is for (its OID, a standard number naming it, such as rsaEncryption), the
   algorithm's settings, and the key's bytes. Public keys use the wrapping certificates carry (SubjectPublicKeyInfo),
   private keys PKCS #8's (PrivateKeyInfo). The DNAS check (Sony's disc and network check, run before File 2 goes
   online) reads keys in these wrappings; the player sees only the check's progress. Names are RSA's, from the RCOM
   1.1.0 source in open-bn (the published source of Sony's BB Navigator). Words such as packed item and public key
   are explained in libraries/README.md. The two templates (lists that say, item by item, how the wrapping is packed:
   0x30 a container, 6 an OID, 0x302 any item, 3 a bit string, 2 a whole number, 4 a byte string, 0x103 the end of a
   container) fill a list of values, whose first place (0) is not used: the template's places count from 1.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/keyinfo_ber.c

#include "rcom/asn.h"
#include "rcom/berder.h"
#include "rcom/bsafe.h"

/* The templates of SubjectPublicKeyInfo and PrivateKeyInfo, and the version of PrivateKeyInfo
 * (an INTEGER handled as a UINT2), 0. */
int func_006B7DE8();
int func_006B7EE8();
int func_006B7DC8();
int func_006B7EA8();
int func_006B7DA8();
int func_006B7F48();
AsnTemplateEntry keyinfo_ber_PublicKeyInfoTemplate[7] = {
    { 0x30, 0, 0, 0, 0 },
    { 0x30, 0, 0, 0, 0 },
    { 0x6, func_006B7DE8, func_006B7EE8, 1, 0 },
    { 0x302, 0, 0, 2, 0 },
    { 0x103, 0, 0, 0, 0 },
    { 0x3, func_006B7DC8, func_006B7EA8, 3, 0 },
    { 0x103, 0, 0, 0, 0 },
};
AsnTemplateEntry keyinfo_ber_PrivateKeyInfoTemplate[10] = {
    { 0x30, 0, 0, 0, 0 },
    { 0x2, func_006B7DA8, func_006B7F48, 1, 0 },
    { 0x30, 0, 0, 0, 0 },
    { 0x6, func_006B7DE8, func_006B7EE8, 2, 0 },
    { 0x302, 0, 0, 3, 0 },
    { 0x103, 0, 0, 0, 0 },
    { 0x4, func_006B7DE8, func_006B7EE8, 4, 0 },
    { 0x12A0, 0, 0, 0, 0 },
    { 0x103, 0, 0, 0, 0 },
    { 0x103, 0, 0, 0, 0 },
};
unsigned short keyinfo_ber_PrivateKeyInfoVersion = 0;

/* Unpacks a public key from its standard wrapping: which algorithm it is for, the algorithm's settings, and the
   key's bytes (kept in a bit string, which here must have no unused bits). In: where the algorithm's OID, its
   settings and the key go, and the packed bytes. Out: 0, or an error for badly packed data or a bit string with
   unused bits (BE_INPUT_DATA). Runs during the DNAS check, when it reads an RSA public key, as from a certificate.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int DecodePublicKeyInfo(void *algorithmOid, void *algorithmParams, ITEM *out, ITEM *in)
{
    BerBitString val;
    void *values[4];
    int status;

    /* The four places of the value list (16 bytes), cleared; places 1 to 3 get where the OID, the settings and the
       key go. */
    T_memset(values, 0, 16);
    values[1] = algorithmOid;
    values[2] = algorithmParams;
    values[3] = &val;
    status = _A_BSafeError(ASN_Decode(keyinfo_ber_PublicKeyInfoTemplate, 0,
                                      in->data, in->len, 0, values));
    if (status != 0)
        return status;
    /* A key's bit string must be whole bytes: no unused bits at the end. */
    if (val.unused != 0)
        return BE_INPUT_DATA;
    out->data = val.data;
    out->len = val.len;
    return 0;
}

/* Unpacks a private key from its standard wrapping (PKCS #8): which algorithm it is for, the algorithm's settings,
   and the key's bytes. The wrapping's version number must be 0 (the value list's place 1 points at a stored 0, which
   the unpacking checks). Out: 0, or an error for badly packed data. Runs during the DNAS check, when it reads a
   private key.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int DecodePrivateKeyInfo(void *algorithmOid, void *algorithmParams, void *privateKey, ITEM *in)
{
    void *values[5];

    T_memset(values, 0, 20);
    values[1] = &keyinfo_ber_PrivateKeyInfoVersion;
    values[2] = algorithmOid;
    values[3] = algorithmParams;
    values[4] = privateKey;
    return _A_BSafeError(ASN_Decode(keyinfo_ber_PrivateKeyInfoTemplate, 0,
                                    in->data, in->len, 0, values));
}

/* Packs a public key in its standard wrapping (as in certificates) into newly taken memory, with no unused bits in
   its bit string. Out: 0, or an error. Runs during the DNAS check, when an RSA public key is asked for in packed
   form.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int EncodePublicKeyInfoAlloc(void *out, void *algorithmOid, void *algorithmParams, ITEM *in)
{
    BerBitString val;
    void *values[4];

    T_memset(values, 0, 16);
    values[1] = algorithmOid;
    values[2] = algorithmParams;
    val.unused = 0;
    values[3] = &val;
    val.data = in->data;
    val.len = in->len;
    return _A_BSafeError(ASN_EncodeAlloc(keyinfo_ber_PublicKeyInfoTemplate, 0, values, out));
}

/* Packs a private key in its standard wrapping (PKCS #8, version 0) into newly taken memory. Out: 0, or an error.
   Runs during the DNAS check, when a private key is asked for in packed form.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int EncodePrivateKeyInfoAlloc(void *out, void *algorithmOid, void *algorithmParams, void *privateKey)
{
    void *values[5];

    T_memset(values, 0, 20);
    values[1] = &keyinfo_ber_PrivateKeyInfoVersion;
    values[2] = algorithmOid;
    values[3] = algorithmParams;
    values[4] = privateKey;
    return _A_BSafeError(ASN_EncodeAlloc(keyinfo_ber_PrivateKeyInfoTemplate, 0, values, out));
}
