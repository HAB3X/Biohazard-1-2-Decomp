// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > ber_wrappers_f2.c */
/* Source: decompiled for this project from the game's code; no donor.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
/* INSDNAS.BIN (File 2): the old BER interface: wrappers that translate the status of the new BER and DER routines
   (_A_BSafeError) and small converters; the same code as netdnas's ber_wrappers.c.
   The adapters (func_006B7DA8 to func_006B7F88) are one family used in packing templates (lists that say how to read
   or write each item of packed data): each calls one reader or writer and turns its error code into the scrambler
   library's numbering (_A_BSafeError). Which kind of value most readers handle is not known yet: they are still in
   assembly. File 2's disc check installer uses them while it checks the game disc with Sony's online disc check
   (DNAS), before you can play online; no C in the tree calls them by name. */

#include "http/types_5.h"

/* An eight-byte value read and written without alignment. */
typedef struct __attribute__((packed)) {
    u64 v;
} Pk8;

/* Bytes to encode. */
typedef struct {
    u8 *data;
    s32 len;
} BerItem;

extern s32 _A_BSafeError(s32 status);
extern s32 func_006B8760(void *item, void *out);
extern s32 func_006B8240(void *item, void *out);
extern s32 func_006B8E98(void *a, s32 *b, void *c, void *d);
extern s32 func_006B85C8();
extern s32 func_006B87A8();
extern s32 DEREncodeUnsignedInt(void *ctx, u32 tag, u8 *tagBytes, BerItem *in);
extern s32 func_006B8868(void *item, void *out);
extern s32 func_006B88E0(void *item, void *out);
extern s32 func_006B8A28(void *item, void *out);
extern s32 func_006B8488(void *ctx, u32 tag, u8 *tagBytes, void *in);
extern s32 func_006B82B8(void *ctx, u32 tag, u8 *tagBytes, void *in);
extern s32 func_006B8200(void *item, void *out);
extern s32 func_006B8B70(void *item, void *out);
extern s32 func_006B8810(void *item, void *out);
extern s32 func_006B8A50(void *item, void *out);
s32 func_006B81E8(void *src, void *dst);
s32 func_006B8620(void *ctx, u32 tag, u8 *tagBytes, u16 *in);

/* Adapter (see the file's top): calls the reader func_006B8760 (kind of value not known yet).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006B7DA8(void *item, void *out) {
    return _A_BSafeError(func_006B8760(item, out));
}

/* Adapter (see the file's top): calls the reader func_006B8240 (kind of value not known yet).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006B7DC8(void *item, void *out) {
    return _A_BSafeError(func_006B8240(item, out));
}

/* Adapter (see the file's top): calls the copier of an 8-byte value (func_006B81E8, below).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006B7DE8(void *item, void *out) {
    return _A_BSafeError(func_006B81E8(item, out));
}

/* Adapter (see the file's top): calls the reader func_006B8868 (kind of value not known yet).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006B7E08(void *item, void *out) {
    return _A_BSafeError(func_006B8868(item, out));
}

/* Adapter (see the file's top): calls the reader func_006B88E0 (kind of value not known yet).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006B7E28(void *item, void *out) {
    return _A_BSafeError(func_006B88E0(item, out));
}

/* Adapter (see the file's top): calls the reader func_006B85C8 (kind of value not known yet).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006B7E48(void *item, void *out) {
    return _A_BSafeError(func_006B85C8(item, out));
}

/* Adapter (see the file's top): calls the reader func_006B87A8 (kind of value not known yet).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006B7E68(void *item, void *out) {
    return _A_BSafeError(func_006B87A8(item, out));
}

/* Adapter (see the file's top): calls the reader func_006B8A28 (kind of value not known yet).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006B7E88(void *item, void *out) {
    return _A_BSafeError(func_006B8A28(item, out));
}

/* Adapter (see the file's top): calls the writer func_006B8488 (kind of value not known yet).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006B7EA8(void *ctx, u32 tag, u8 *tagBytes, void *in) {
    return _A_BSafeError(func_006B8488(ctx, tag, tagBytes, in));
}

/* Adapter (see the file's top): calls the writer func_006B82B8 (kind of value not known yet).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006B7EC8(void *ctx, u32 tag, u8 *tagBytes, void *in) {
    return _A_BSafeError(func_006B82B8(ctx, tag, tagBytes, in));
}

/* Adapter (see the file's top): calls the reader func_006B8200 (kind of value not known yet).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006B7EE8(void *item, void *out) {
    return _A_BSafeError(func_006B8200(item, out));
}

/* Adapter (see the file's top): calls the reader func_006B8B70 (kind of value not known yet).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006B7F08(void *item, void *out) {
    return _A_BSafeError(func_006B8B70(item, out));
}

/* Adapter (see the file's top): calls DEREncodeUnsignedInt, which writes a whole number with no sign.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006B7F28(void *ctx, u32 tag, u8 *tagBytes, BerItem *in) {
    return _A_BSafeError(DEREncodeUnsignedInt(ctx, tag, tagBytes, in));
}

/* Adapter (see the file's top): calls the writer of a two-byte number (func_006B8620, below).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006B7F48(void *ctx, u32 tag, u8 *tagBytes, u16 *in) {
    return _A_BSafeError(func_006B8620(ctx, tag, tagBytes, in));
}

/* Adapter (see the file's top): calls the reader func_006B8810 (kind of value not known yet).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006B7F68(void *item, void *out) {
    return _A_BSafeError(func_006B8810(item, out));
}

/* Adapter (see the file's top): calls the reader func_006B8A50 (kind of value not known yet).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006B7F88(void *item, void *out) {
    return _A_BSafeError(func_006B8A50(item, out));
}

/* Copies an 8-byte value out of a packed-item record, from 12 bytes in. Out: 0. func_006B7DE8 calls it.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006B81E8(void *src, void *dst) {
    *(Pk8 *)dst = *(Pk8 *)((u8 *)src + 12);
    return 0;
}

/* Marks a value as present (stores 1 in front of it) and then reads it with the reader func_006B8E98 (its kind of value
   not known yet). Out: the reader's answer.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006B9210(void *a, s32 *b, void *c, void *d) {
    *b = 1;
    return func_006B8E98(a, b + 1, c, d);
}

/* Marks a value as present (stores 1 in front of it) and then reads it with the reader func_006B85C8 (its kind of value
   not known yet). Out: the reader's answer.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006B9230(void *a, s32 *b, void *c, void *d) {
    *b = 1;
    return func_006B85C8(a, b + 1, c, d);
}

/* Marks a value as present (stores 1 in front of it) and then reads it with the reader func_006B87A8 (its kind of value
   not known yet). Out: the reader's answer.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006B9250(void *a, s32 *b, void *c, void *d) {
    *b = 1;
    return func_006B87A8(a, b + 1, c, d);
}

/* Packs a number from 0 to 65,535 as a two-byte whole number, highest byte first. func_006B7F48 calls it. Nothing is
   written when no value is given.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006B8620(void *ctx, u32 tag, u8 *tagBytes, u16 *in) {
    BerItem item;
    u8 buf[2];

    if (in == 0) {
        return 0;
    }
    buf[1] = (u8)*in;
    buf[0] = *in >> 8;
    item.data = buf;
    item.len = 2;
    return DEREncodeUnsignedInt(ctx, tag, tagBytes, &item);
}
