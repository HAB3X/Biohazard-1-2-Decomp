// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > rcom_extra_bitstr.c */
/* netdnas: packing rows of on-off bits, from RSA's scrambling library (the code is the library's own, as open-bn has
   it). Packing (DER, the strict standard way) writes each value as a kind number, its length, then its bytes. A row of
   bits is packed as one byte that counts the unused bits at the end of the last byte (0 to 7), then the bytes of bits.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#define DEREncodeNamedBitString func_007178E0
#define DEREncodeBitString func_00717AB0
#define ASN_AddElement func_00716500

#include "rcom/bsafe.h"
#include "rcom/asn.h"
#include "rcom/berder.h"

/* Packs a row of named on-off switches (such as what a certificate's key may be used for). The strict rules want the
   "off" bits after the last "on" one left out, so it first trims them, then packs the unused count and the bytes; the
   unused bits of the last byte are written as 0. A row with no switch on is packed as the single byte 0. Out: 0; 2052,
   the bad-value error, for an unused count of 8 or more or a count above 0 with no bytes; or the packer's error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 DEREncodeNamedBitString
int DEREncodeNamedBitString(void *ctx, unsigned int tag, unsigned char *tagBytes, DerBitStringIn *in)
{
    unsigned char unused;
    unsigned char last;
    unsigned int len;
    int status;

    /* Refuse an unused count of 8 or more, or one with no bytes. */
    unused = in->unused;
    if (in->unused != 0) {
        if (unused >= 8 || in->len == 0)
            return BER_ERR_DATA;
    }
    /* Trim "off" bits from the end, one at a time, dropping a whole byte when all 8 of its bits are off, until the
       last bit is "on" or nothing is left. */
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
    /* Nothing was on: pack the single byte 0 (no unused bits, no bytes of bits). */
short_zero:
    unused = 0;
    len = 1;
    return ASN_AddElement(ctx, tag, tagBytes, &unused, len);
    /* Pack the unused count first, marked "more follows" (0x800 added to the kind), then the bytes; the last byte
       has its unused bits set to 0. */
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

/* Packs a row of bits as it is: the unused count, then the bytes, with the unused bits of the last byte set to 0. Out:
   0; 2052, the bad-value error, for an unused count of 8 or more or a count above 0 with no bytes; or the packer's
   error number when a write fails.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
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
