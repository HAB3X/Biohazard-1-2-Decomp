// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > rcom_extra_dirstr.c */
/* netdnas: reading and packing name texts, from RSA's scrambling library (the code is the library's own, as open-bn has
   it). Names in certificates (a certificate is a signed record that proves a server is who it says it is) can be stored
   as one of four text kinds, each with its own kind number: 19 printable text, 20 an older text set (T.61), both 1 byte
   a character; 30 text of 2-byte characters (BMP); 28 text of 4-byte characters (universal). On failure the routines
   keep the kind's name ("bmpString" and so on, the four texts below) for the error report. The words these comments use
   are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#define BERDecodeDirectoryString func_007181B8
#define DEREncodeDirectoryString func_007182D0
#define ASN_AddElement func_00716500

#ifdef VERSION_F2
/* File 2's lists name this routine after File 2's address. */
#define T_malloc func_00714330
#define T_strlen func_007143E8
#endif

#include "rcom/bsafe.h"
#include "rcom/asn.h"
#include "rcom/berder.h"

char D_00779A30[] = "universalString";
char D_00779A40[] = "bmpString";
char D_00779A50[] = "printableString";
char D_00779A60[] = "t61String";

/* {tag, count, data}: count is in code units, not bytes */
typedef struct DerStringIn {
    unsigned int tag;
    unsigned int count;
    void *data;
} DerStringIn;

/* Reads a packed name text: gives its kind number, its count of characters and where its bytes are. Out: 0; or 2184,
   the bad-name-text error, for a kind that is not one of the four, or a 4-byte or 2-byte text whose length is not a
   whole number of characters (the kind's name is then kept for the error report).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

    /* 19 and 20 (1-byte characters): one character a byte. 28 (4-byte) and 30 (2-byte): the length must divide
       evenly. */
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
            def = D_00779A30;
            status = 2184;
        } else {
            out->count = item->len / 4;
            out->data = item->data;
        }
        break;
    case 30:
        if (item->len & 1) {
            def = D_00779A40;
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

    /* Keep a copy of the kind's name for the error report. */
    if (def != 0) {
        unsigned int len = T_strlen(def);
        char *buf = T_malloc(len + 1);
        item->decodeFieldName = buf;
        if (buf != 0)
            T_memcpy(buf, def, len + 1);
    }

    return status;
}

/* Packs a name text of the kind number the packing template expects: its length in bytes is the character count times 4
   (kind 28), 2 (kind 30) or 1 (the others). Nothing is written when no text is given or it is of another kind. When the
   write fails, it keeps the kind's name for the error report. Out: 0, or the packer's error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
            def = D_00779A50;
            break;
        case 20:
            def = D_00779A60;
            break;
        case 28:
            def = D_00779A30;
            break;
        case 30:
            def = D_00779A40;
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
