// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > rcom_extra_bitstr.c */
/* netdnas: the DER encoders of the ASN.1 BIT STRING, from the RSA RCOM library (the bodies are the library's own).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#define DEREncodeNamedBitString func_007178E0
#define DEREncodeBitString func_00717AB0
#define ASN_AddElement func_00716500

#include "rcom/bsafe.h"
#include "rcom/asn.h"
#include "rcom/berder.h"

/* Packs a string of named on-off flags, first dropping the zero bits after the last set one, as the strict packing
   rules require. Out: 0, or an error.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 DEREncodeNamedBitString
int DEREncodeNamedBitString(void *ctx, unsigned int tag, unsigned char *tagBytes, DerBitStringIn *in)
{
    unsigned char unused;
    unsigned char last;
    unsigned int len;
    int status;

    unused = in->unused;
    if (in->unused != 0) {
        if (unused >= 8 || in->len == 0)
            return BER_ERR_DATA;
    }
    len = in->len;
    for (;;) {
        if (len == 0)
            goto short_zero;
        if ((in->data[len - 1] >> unused) & 1)
            break;
        unused = unused + 1;
        if (unused == 8) {
            unused = 0;
            len = len - 1;
        }
    }
    if (len != 0)
        goto emit;
short_zero:
    unused = 0;
    len = 1;
    return ASN_AddElement(ctx, tag, tagBytes, &unused, len);
emit:
    status = ASN_AddElement(ctx, tag | 0x800, tagBytes, &unused, 1);
    if (status != 0)
        return status;
    if (unused == 0)
        goto plain_full;
    if (len >= 2) {
        status = ASN_AddElement(ctx, tag | 0x800, tagBytes, in->data, len - 1);
        if (status != 0)
            return status;
    }
    last = in->data[len - 1] & -(1 << unused);
    return ASN_AddElement(ctx, tag, tagBytes, &last, 1);
plain_full:
    return ASN_AddElement(ctx, tag, tagBytes, in->data, len);
}

/* Packs a string of bits: a count of unused bits in the last byte, then the bytes. Out: 0; 2052 for a count of 8 or
   more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 DEREncodeBitString
int DEREncodeBitString(void *ctx, unsigned int tag, unsigned char *tagBytes, DerBitStringIn *in)
{
    unsigned char unused;
    unsigned char last;
    int status;

    unused = in->unused;
    if (in->unused != 0) {
        if (unused >= 8 || in->len == 0)
            return BER_ERR_DATA;
    }
    status = ASN_AddElement(ctx, tag | 0x800, tagBytes, &unused, 1);
    if (status != 0)
        return status;
    if (unused == 0)
        goto simple;
    if (in->len >= 2) {
        status = ASN_AddElement(ctx, tag | 0x800, tagBytes, in->data, in->len - 1);
        if (status != 0)
            return status;
    }
    last = in->data[in->len - 1] & -(1 << unused);
    return ASN_AddElement(ctx, tag, tagBytes, &last, 1);
simple:
    return ASN_AddElement(ctx, tag, tagBytes, in->data, in->len);
}
