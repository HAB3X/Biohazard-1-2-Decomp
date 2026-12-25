// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > kit_rsapublic_ber.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (kit_rsapublic_ber.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/kit_rsapublic_ber.c
/*
 * KIT_RSAPublicBER: the key info type of an RSA public key in a BER SubjectPublicKeyInfo, between
 * the KIT_RSAPublic key and keyinfo_ber.c.
 */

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

/* Hands back the descriptor for a key given as an RSA public key in its packed form, as found in a certificate. (A key
   is put into a key record, or read back from it, by naming one of these forms.) Out: 1.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int KI_RSAPublicBER(void **info)
{
    *info = &KIT_RSAPublicBER;
    return 1;
}

/* Stores an RSA public key that arrives packed, as in a certificate: unpacks it and stores it as an ordinary public
   key. A key whose wrapping names an algorithm other than RSA (by either of RSA's two standard numbers) is refused.
   Out: 0, or an error for wrong data or a key that is not RSA.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
	if (B_ItemEqual(&alg, &kit_rsapublic_ber_OID_rsa) == 0 &&
	    B_ItemEqual(&alg, &kit_rsapublic_ber_OID_rsaAlt) == 0)
		return BE_WRONG_KEY_INFO;
	T_memset(values, 0, 12);
	values[1] = &pub.modulus;
	values[2] = &pub.exponent;
	status = _A_BSafeError(ASN_Decode(kit_rsapublic_ber_RSAPublicBERTemplate, 0, key.data,
					  key.len, 0, values));
	if (status != 0)
		return status;
	return KIT_RSAPublicAddInfo(ctx, &pub);
}

/* Gives a key record's RSA public key in its packed form; the key record keeps the memory. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
		T_memset(values, 0, 12);
		values[1] = &info->modulus;
		values[2] = &info->exponent;
		if ((status = _A_BSafeError(ASN_EncodeAlloc(kit_rsapublic_ber_RSAPublicBERTemplate, 0,
							    values, &buf))) != 0)
			break;
		if ((status = EncodePublicKeyInfoAlloc(item, &kit_rsapublic_ber_OID_rsa,
						       &ASN_NullEncoding, &buf)) != 0)
			break;
		status = B_MemoryPoolAdoptData(key, (void **)&item->data, item->len);
	} while (0);
	T_free(buf.data);
	return status;
}
