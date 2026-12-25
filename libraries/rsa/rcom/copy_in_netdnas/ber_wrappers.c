// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > ber_wrappers.c */
/* Source: decompiled for this project from the game's code; no donor.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* netdnas: the old BER interface of the RSA RCOM library (its OldBER routines): each calls the routine of the new one
   and translates its status with func_00717328. Then a few small BER and DER converters. */

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define BERDecodeBitString f2_func_00706D70
#define func_00717328 f2_func_00706830
#define func_007184C0 f2_func_007079C8
#endif

#include "http/types_5.h"

/* An eight-byte value read and written without alignment. */
typedef struct __attribute__((packed)) {
    u64 v;
} Pk8;

typedef struct {
    u8 *data;
    s32 len;
} BerItem;

extern s32 func_00717328(s32 status);
extern s32 BERConstraintUint2(void *item, void *out);
extern s32 BERDecodeBitString(void *item, void *out);
extern s32 BERDecodeUnsignedInt(void *item, void *out);
extern s32 BERDecodeUnsignedIntPointer(void *item, void *out);
extern s32 BERDecodeUint2(void *item, void *out);
extern s32 BERDecodeUint4(void *item, void *out);
extern s32 func_00718050(void *item, void *out);
extern s32 func_007184C0(void *item, void *out);
extern s32 func_00717AB0(void *ctx, u32 tag, u8 *tagBytes, void *in);
extern s32 func_007178E0(void *ctx, u32 tag, u8 *tagBytes, void *in);
extern s32 func_00717828(void *ctx, u32 tag, u8 *tagBytes, void *in);
extern s32 func_00718198(void *ctx, u32 tag, u8 *tagBytes, void *in);
extern s32 DEREncodeUnsignedInt(void *ctx, u32 tag, u8 *tagBytes, void *in);
extern s32 DEREncodeUint4(void *ctx, u32 tag, u8 *tagBytes, void *in);
extern s32 func_00718078(void *ctx, u32 tag, u8 *tagBytes, void *in);
s32 func_00717810(void *item, void *out);
s32 func_00717C48(void *ctx, u32 tag, u8 *tagBytes, u16 *in);

/* One of a family of small adapters used in packing templates: reads a 16-bit number that must equal an expected
   value and turns the reader's error code into the scrambler library's numbering.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007173D0(void *item, void *out) {
    return func_00717328(BERConstraintUint2(item, out));
}

/* One of a family of small adapters used in packing templates: reads a string of bits and turns the reader's error
   code into the scrambler library's numbering.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007173F0(void *item, void *out) {
    return func_00717328(BERDecodeBitString(item, out));
}

/* One of a family of small adapters used in packing templates: reads an item's contents (their address and length)
   and turns the reader's error code into the scrambler library's numbering.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00717410(void *item, void *out) {
    return func_00717328(func_00717810(item, out));
}

/* One of a family of small adapters used in packing templates: reads a positive whole number into memory and turns
   the reader's error code into the scrambler library's numbering.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00717430(void *item, void *out) {
    return func_00717328(BERDecodeUnsignedInt(item, out));
}

/* One of a family of small adapters used in packing templates: reads a positive whole number's address and length
   and turns the reader's error code into the scrambler library's numbering.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00717450(void *item, void *out) {
    return func_00717328(BERDecodeUnsignedIntPointer(item, out));
}

/* One of a family of small adapters used in packing templates: reads a 16-bit number and turns the reader's error
   code into the scrambler library's numbering.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00717470(void *item, void *out) {
    return func_00717328(BERDecodeUint2(item, out));
}

/* One of a family of small adapters used in packing templates: reads a 32-bit number and turns the reader's error
   code into the scrambler library's numbering.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00717490(void *item, void *out) {
    return func_00717328(BERDecodeUint4(item, out));
}

/* One of a family of small adapters used in packing templates: reads a short-form date and time and turns the
   reader's error code into the scrambler library's numbering.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007174B0(void *item, void *out) {
    return func_00717328(func_00718050(item, out));
}

/* One of a family of small adapters used in packing templates: writes a string of bits and turns the writer's error
   code into the scrambler library's numbering.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007174D0(void *ctx, u32 tag, u8 *tagBytes, void *in) {
    return func_00717328(func_00717AB0(ctx, tag, tagBytes, in));
}

/* One of a family of small adapters used in packing templates: writes a string of named flags, without the zero bits
   at its end and turns the writer's error code into the scrambler library's numbering.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007174F0(void *ctx, u32 tag, u8 *tagBytes, void *in) {
    return func_00717328(func_007178E0(ctx, tag, tagBytes, in));
}

/* One of a family of small adapters used in packing templates: writes an item with the given contents and turns the
   writer's error code into the scrambler library's numbering.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00717510(void *ctx, u32 tag, u8 *tagBytes, void *in) {
    return func_00717328(func_00717828(ctx, tag, tagBytes, in));
}

/* One of a family of small adapters used in packing templates: writes an item that is already packed and turns the
   writer's error code into the scrambler library's numbering.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00717530(void *ctx, u32 tag, u8 *tagBytes, void *in) {
    return func_00717328(func_00718198(ctx, tag, tagBytes, in));
}

/* One of a family of small adapters used in packing templates: writes a positive whole number and turns the writer's
   error code into the scrambler library's numbering.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00717550(void *ctx, u32 tag, u8 *tagBytes, void *in) {
    return func_00717328(DEREncodeUnsignedInt(ctx, tag, tagBytes, in));
}

/* One of a family of small adapters used in packing templates: writes a 16-bit number and turns the writer's error
   code into the scrambler library's numbering.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00717570(void *ctx, u32 tag, u8 *tagBytes, void *in) {
    return func_00717328(func_00717C48(ctx, tag, tagBytes, in));
}

/* One of a family of small adapters used in packing templates: writes a 32-bit number and turns the writer's error
   code into the scrambler library's numbering.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00717590(void *ctx, u32 tag, u8 *tagBytes, void *in) {
    return func_00717328(DEREncodeUint4(ctx, tag, tagBytes, in));
}

/* One of a family of small adapters used in packing templates: writes a short-form date and time and turns the
   writer's error code into the scrambler library's numbering.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007175B0(void *ctx, u32 tag, u8 *tagBytes, void *in) {
    return func_00717328(func_00718078(ctx, tag, tagBytes, in));
}

/* Copies the address and length of a packed item's contents. Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00717810(void *item, void *out) {
    *(Pk8 *)out = *(Pk8 *)((u8 *)item + 0xC);
    return 0;
}

/* Reads an optional packed value: marks it as present (stores 1 in front of it) and reads the rest.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00718838(void *item, s32 *out) {
    *out = 1;
    return func_007184C0(item, out + 1);
}

/* Reads an optional packed 16-bit number: marks it as present and reads it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00718858(void *item, s32 *out) {
    *out = 1;
    return BERDecodeUint2(item, out + 1);
}

/* Reads an optional packed 32-bit number: marks it as present and reads it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00718878(void *item, s32 *out) {
    *out = 1;
    return BERDecodeUint4(item, out + 1);
}

/* Packs a 16-bit number as a two-byte whole number, highest byte first. Nothing is written when no value is given.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00717C48(void *ctx, u32 tag, u8 *tagBytes, u16 *in) {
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
