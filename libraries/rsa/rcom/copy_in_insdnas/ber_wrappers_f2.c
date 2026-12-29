// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > ber_wrappers_f2.c */
/* Source: decompiled for this project from the game's code; no donor.
   The words these comments use are explained in libraries/README.md. */
/* INSDNAS.BIN (File 2): the old BER interface: wrappers that translate the status of the new BER and DER routines
   (_A_BSafeError) and small converters; the same code as netdnas's ber_wrappers.c.
   The adapters (func_006B7DA8 to func_006B7F88) are one family used in packing templates (lists that say how to read
   or write each item of packed data): each calls one reader or writer and turns its error code into the scrambler
   library's numbering (_A_BSafeError). The templates in keyinfo_ber.c and insdnas_rsa_tables_f2.c name them. File 2's
   disc check installer uses them while it checks the game disc with Sony's online disc check (DNAS), before you can
   play online. RSA's name for each reader and writer is given in brackets. */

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
extern s32 func_006B8E98(void *item, void *out);
extern s32 func_006B85C8(void *item, void *out);
extern s32 func_006B87A8(void *item, void *out);
extern s32 DEREncodeUnsignedInt(void *ctx, u32 tag, u8 *tagBytes, BerItem *in);
extern s32 func_006B8868(void *item, void *out);
extern s32 func_006B88E0(void *item, void *out);
extern s32 func_006B8A28(void *item, void *out);
extern s32 func_006B8488(void *ctx, u32 tag, u8 *tagBytes, void *in);
extern s32 func_006B82B8(void *ctx, u32 tag, u8 *tagBytes, void *in);
extern s32 func_006B8200(void *ctx, u32 tag, u8 *tagBytes, void *in);
extern s32 func_006B8B70(void *ctx, u32 tag, u8 *tagBytes, void *in);
extern s32 func_006B8810(void *ctx, u32 tag, u8 *tagBytes, void *in);
extern s32 func_006B8A50(void *ctx, u32 tag, u8 *tagBytes, void *in);
s32 func_006B81E8(void *src, void *dst);
s32 func_006B8620(void *ctx, u32 tag, u8 *tagBytes, u16 *in);

/* Adapter (see the file's top): calls func_006B8760, which reads a 2-byte number that must equal the value the template
   expects (BERConstraintUint2). */
s32 func_006B7DA8(void *item, void *out) {
    return _A_BSafeError(func_006B8760(item, out));
}

/* Adapter (see the file's top): calls func_006B8240, which reads a row of on-off bits (BERDecodeBitString). */
s32 func_006B7DC8(void *item, void *out) {
    return _A_BSafeError(func_006B8240(item, out));
}

/* Adapter (see the file's top): calls the copier of an 8-byte value (func_006B81E8, below). */
s32 func_006B7DE8(void *item, void *out) {
    return _A_BSafeError(func_006B81E8(item, out));
}

/* Adapter (see the file's top): calls func_006B8868, which reads a whole number of zero or more into a fixed space
   (BERDecodeUnsignedInt). */
s32 func_006B7E08(void *item, void *out) {
    return _A_BSafeError(func_006B8868(item, out));
}

/* Adapter (see the file's top): calls func_006B88E0, which notes where the bytes of a whole number of zero or more are
   (BERDecodeUnsignedIntPointer). */
s32 func_006B7E28(void *item, void *out) {
    return _A_BSafeError(func_006B88E0(item, out));
}

/* Adapter (see the file's top): calls func_006B85C8, which reads a 2-byte number (BERDecodeUint2). */
s32 func_006B7E48(void *item, void *out) {
    return _A_BSafeError(func_006B85C8(item, out));
}

/* Adapter (see the file's top): calls func_006B87A8, which reads a 4-byte number (BERDecodeUint4). */
s32 func_006B7E68(void *item, void *out) {
    return _A_BSafeError(func_006B87A8(item, out));
}

/* Adapter (see the file's top): calls func_006B8A28, which reads a date and time with a two-digit year
   (BERDecodeUTCTime). */
s32 func_006B7E88(void *item, void *out) {
    return _A_BSafeError(func_006B8A28(item, out));
}

/* Adapter (see the file's top): calls func_006B8488, which writes a row of on-off bits (DEREncodeBitString). */
s32 func_006B7EA8(void *ctx, u32 tag, u8 *tagBytes, void *in) {
    return _A_BSafeError(func_006B8488(ctx, tag, tagBytes, in));
}

/* Adapter (see the file's top): calls func_006B82B8, which writes a row of named switches, leaving off the "off" ones
   at the end (DEREncodeNamedBitString). */
s32 func_006B7EC8(void *ctx, u32 tag, u8 *tagBytes, void *in) {
    return _A_BSafeError(func_006B82B8(ctx, tag, tagBytes, in));
}

/* Adapter (see the file's top): calls func_006B8200, which writes plain bytes as one value (DEREncodeItem). */
s32 func_006B7EE8(void *ctx, u32 tag, u8 *tagBytes, void *in) {
    return _A_BSafeError(func_006B8200(ctx, tag, tagBytes, in));
}

/* Adapter (see the file's top): calls func_006B8B70, which writes a value that is already packed (DEREncodeFull). */
s32 func_006B7F08(void *ctx, u32 tag, u8 *tagBytes, void *in) {
    return _A_BSafeError(func_006B8B70(ctx, tag, tagBytes, in));
}

/* Adapter (see the file's top): calls DEREncodeUnsignedInt, which writes a whole number with no sign. */
s32 func_006B7F28(void *ctx, u32 tag, u8 *tagBytes, BerItem *in) {
    return _A_BSafeError(DEREncodeUnsignedInt(ctx, tag, tagBytes, in));
}

/* Adapter (see the file's top): calls the writer of a two-byte number (func_006B8620, below). */
s32 func_006B7F48(void *ctx, u32 tag, u8 *tagBytes, u16 *in) {
    return _A_BSafeError(func_006B8620(ctx, tag, tagBytes, in));
}

/* Adapter (see the file's top): calls func_006B8810, which writes a 4-byte number (DEREncodeUint4). */
s32 func_006B7F68(void *ctx, u32 tag, u8 *tagBytes, void *in) {
    return _A_BSafeError(func_006B8810(ctx, tag, tagBytes, in));
}

/* Adapter (see the file's top): calls func_006B8A50, which writes a date and time with a two-digit year
   (DEREncodeUTCTime). */
s32 func_006B7F88(void *ctx, u32 tag, u8 *tagBytes, void *in) {
    return _A_BSafeError(func_006B8A50(ctx, tag, tagBytes, in));
}

/* Copies an 8-byte value out of a packed-item record, from 12 bytes in. Out: 0. func_006B7DE8 calls it. */
s32 func_006B81E8(void *src, void *dst) {
    *(Pk8 *)dst = *(Pk8 *)((u8 *)src + 12);
    return 0;
}

/* For a value the message may leave out: marks it as present (stores 1 in front of it), then reads the
   whole number (it may be below zero) with func_006B8E98. Out: the reader's answer. */
s32 func_006B9210(void *item, s32 *out) {
    *out = 1;
    return func_006B8E98(item, out + 1);
}

/* For a value the message may leave out: marks it as present (stores 1 in front of it), then reads the
   2-byte number with func_006B85C8 (BERDecodeUint2). Out: the reader's answer. */
s32 func_006B9230(void *item, s32 *out) {
    *out = 1;
    return func_006B85C8(item, out + 1);
}

/* For a value the message may leave out: marks it as present (stores 1 in front of it), then reads the
   4-byte number with func_006B87A8 (BERDecodeUint4). Out: the reader's answer. */
s32 func_006B9250(void *item, s32 *out) {
    *out = 1;
    return func_006B87A8(item, out + 1);
}

/* Packs a number from 0 to 65,535 as a two-byte whole number, highest byte first. func_006B7F48 calls it. Nothing is
   written when no value is given. */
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
