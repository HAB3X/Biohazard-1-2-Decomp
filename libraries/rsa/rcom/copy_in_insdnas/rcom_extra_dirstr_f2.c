// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > rcom_extra_dirstr_f2.c */
/* insdnas: the BER and DER handlers of the ASN.1 DirectoryString choice and the DER encoders of the BIT STRING, from
   the RSA RCOM library (the bodies are the library's own; netdnas builds the same code). The four type names the
   DirectoryString handlers copy into the error field are strings of the overlay's data, named by address.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define BERDecodeDirectoryString func_006B8B90
#define DEREncodeDirectoryString func_006B8CA8
#define DEREncodeNamedBitString func_006B82B8
#define DEREncodeBitString func_006B8488
#define ASN_AddElement func_006B6ED8
#define T_strlen func_006C8E80
#define T_free func_006C8E58

#include "rcom/bsafe.h"
#include "rcom/asn.h"
#include "rcom/berder.h"

char D_006E0340[] = "universalString";
char D_006E0350[] = "bmpString";
char D_006E0360[] = "printableString";
char D_006E0370[] = "t61String";

/* {tag, count, data}: count is in code units, not bytes */
typedef struct DerStringIn {
    unsigned int tag;
    unsigned int count;
    void *data;
} DerStringIn;

/* Reads a packed name text. Names in certificates can be stored in several text kinds (plain, printable, 2-byte or
   4-byte characters); this gives the kind, the number of characters and the bytes. Out: 0; 2184 for a kind that is
   not allowed or a length that does not fit the character size.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 BERDecodeDirectoryString
int BERDecodeDirectoryString(BER_ELEMENT *item, DerStringIn *out)
{
    char *def;
    int status;
    int tag;

    def = 0;
    status = 0;
    tag = item->tag;
    out->tag = tag;

    switch (tag) {
    case 19:
        out->count = item->len;
        out->data = item->data;
        break;
    case 20:
        out->count = item->len;
        out->data = item->data;
        break;
    case 28:
        if (item->len & 3) {
            def = D_006E0340;
            status = 2184;
        } else {
            out->count = item->len / 4;
            out->data = item->data;
        }
        break;
    case 30:
        if (item->len & 1) {
            def = D_006E0350;
            status = 2184;
        } else {
            out->count = item->len / 2;
            out->data = item->data;
        }
        break;
    default:
        status = 2184;
        break;
    }

    if (def != 0) {
        unsigned int len = T_strlen(def);
        char *buf = T_malloc(len + 1);
        item->decodeFieldName = buf;
        if (buf != 0)
            T_memcpy(buf, def, len + 1);
    }

    return status;
}

/* Packs a name text of one of the allowed kinds; the length in bytes is the character count times 1, 2 or 4. Nothing
   is written when no text is given. Out: 0, or an error.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 DEREncodeDirectoryString
int DEREncodeDirectoryString(void *ctx, unsigned int tag, unsigned char *tagBytes, DerStringIn *in)
{
    unsigned int len;
    int status;

    status = 0;
    if (in != 0 && tag == in->tag && in->data != 0) {
        switch (tag) {
        case 28:
            len = in->count * 4;
            break;
        case 30:
            len = in->count * 2;
            break;
        default:
            len = in->count;
            break;
        }
        status = ASN_AddElement(ctx, tag, tagBytes, in->data, len);
    }

    if (status != 0) {
        char *def;

        switch (tag) {
        case 19:
            def = D_006E0360;
            break;
        case 20:
            def = D_006E0370;
            break;
        case 28:
            def = D_006E0340;
            break;
        case 30:
            def = D_006E0350;
            break;
        default:
            def = 0;
            break;
        }
        if (def != 0) {
            char *buf;

            len = T_strlen(def) + 1;
            buf = T_malloc(len);
            ((AsnEncodeCtx *)ctx)->encodeFieldName = buf;
            if (buf != 0)
                T_memcpy(buf, def, len);
        }
    }

    return status;
}

/* Packs a string of named on-off flags, first dropping the zero bits after the last set one, as the strict packing
   rules require. Out: 0, or an error.
   Games: File 2 only.
   Versions: Japanese. */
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
   Games: File 2 only.
   Versions: Japanese. */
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
