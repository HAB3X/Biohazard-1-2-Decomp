// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > rcom_extra_dirstr_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: four functions of RSA's RCOM library that the library list does not link
   here (the bodies are the library's own; netdnas builds the same code): reading and packing a name text in a
   certificate, and packing bit strings. The DNAS check (Sony's disc and network check, run before File 2 goes
   online) reads certificates in the packed layout; the player sees only the check's progress. Words such as packed
   item and certificate are explained in libraries/README.md. A name text in a certificate may be one of four kinds,
   each with its kind number: 19 printable text (plain letters), 20 T.61 text (an older 1-byte set), 28 universal
   text (4 bytes a character), 30 BMP text (2 bytes a character). The four kind names below are what the error
   details note when a text cannot be read or packed. A kind number with 0x800 added marks one part of an item that
   is packed in several parts. Errors here: 2184 (0x888) a text kind not allowed or of the wrong length; BER_ERR_DATA
   (2052) a bad count of unused bits.
   Games: File 2 only.
   Versions: Japanese. */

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

/* Reads a packed name text: gives its kind, its number of characters and where its bytes are. Out: 0, or 2184 for a
   kind that is not allowed, or a length that is not a whole number of characters. Runs during the DNAS check, when
   it reads the names in a certificate.
   Name: RSA's, from the RCOM source in open-bn.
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

    /* Printable and T.61 text: one byte a character. Universal text: 4 bytes a character; BMP text: 2; a length that
       does not divide is an error. */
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

    /* For a text of the wrong length, note the kind's name in the item's error details, in newly taken memory. */
    if (def != 0) {
        unsigned int len = T_strlen(def);
        char *buf = T_malloc(len + 1);
        item->decodeFieldName = buf;
        if (buf != 0)
            T_memcpy(buf, def, len + 1);
    }

    return status;
}

/* Packs a name text of one of the allowed kinds; the length in bytes is the number of characters times 1, 2 or 4.
   Nothing is written when no text is given, or when it is of another kind than the one asked for. Out: 0, or the
   packing's error. Runs during the DNAS check, when it packs a name.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 DEREncodeDirectoryString
int DEREncodeDirectoryString(void *ctx, unsigned int tag, unsigned char *tagBytes, DerStringIn *in)
{
    unsigned int len;
    int status;

    status = 0;
    /* Pack the text, with its length in bytes from its kind. */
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

    /* On an error, note the kind's name in the packing job's error details, in newly taken memory. */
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

/* Packs a string of named on-off flags (such as what a certificate's key may be used for). The strict packing rules
   (DER, the one exact form signatures need) want no zero bits after the last one bit, so those are dropped first.
   In: the packing job, the kind number and its bytes, and the flags (bytes, their number, and the unused bits at the
   end). Out: 0, BER_ERR_DATA (2052) for a count of unused bits of 8 or more (or any with no bytes), or the packing's
   error. Runs during the DNAS check, when it packs a certificate's flags.
   Name: RSA's, from the RCOM source in open-bn.

   There are three ways out: no one bit at all packs an empty string (just a count byte of 0); a string that ends on
   a whole byte packs the count byte then the bytes; any other packs the count byte, the bytes but the last, then the
   last byte with its unused bits cleared. The bytes after the count go in as parts (0x800 added to the kind number).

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
    /* Walk back from the last bit, counting zero bits as unused (8 make a whole byte to drop), until a one bit. */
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
/* No one bit at all: an empty string, just a count byte of 0. */
short_zero:
    unused = 0;
    len = 1;
    return ASN_AddElement(ctx, tag, tagBytes, &unused, len);
/* Pack the count of unused bits first, as one part. */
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
    /* The bytes but the last as another part, then the last byte with its unused bits cleared. */
    last = in->data[len - 1] & -(1 << unused);
    return ASN_AddElement(ctx, tag, tagBytes, &last, 1);
/* No unused bits: all the bytes as they are. */
plain_full:
    return ASN_AddElement(ctx, tag, tagBytes, in->data, len);
}

/* Packs a string of bits as it is given: a count of unused bits in the last byte, then the bytes (the last one with
   its unused bits cleared). Out: 0, BER_ERR_DATA (2052) for a count of 8 or more (or any with no bytes), or the
   packing's error. Runs during the DNAS check, when it packs a key or a signature.
   Name: RSA's, from the RCOM source in open-bn.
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
    /* The count byte first, as one part (0x800 added to the kind number marks a part). */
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
    /* The bytes but the last as another part, then the last byte with its unused bits cleared to 0. */
    last = in->data[in->len - 1] & -(1 << unused);
    return ASN_AddElement(ctx, tag, tagBytes, &last, 1);
simple:
    return ASN_AddElement(ctx, tag, tagBytes, in->data, in->len);
}
