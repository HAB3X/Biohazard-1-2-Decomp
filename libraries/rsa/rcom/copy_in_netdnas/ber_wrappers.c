// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > ber_wrappers.c */
/* Source: decompiled for this project from the game's code; no donor. RSA's names for the first sixteen (OldBERGetUINT2
   and the like) are in open-bn, the published source of Sony's BB Navigator, which has the same library.
   What is here: the DNAS check (Sony's online disc check, which runs before the game goes online) talks to Sony's
   server in "packed" messages. Packing (BER or DER, the standard way) writes each value as a kind number (say "whole
   number" or "date"), its length in bytes, then the value's bytes; unpacking reads them back. A packing template is a
   list that says which values a message holds and in what order; the library walks it and calls one small routine per
   value. The first sixteen routines here are those small routines in their older form: each calls the newer packer or
   unpacker and turns its error number into the number the rest of the scrambling library uses (out-of-memory,
   wrong data, too short, no room). The last five are small packers and unpackers of their own.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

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

/* Template step (older form): unpacks a 2-byte number that must equal the value the template expects, and turns its
   error number into the library's own. Out: 0 when it worked, else the error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007173D0(void *item, void *out) {
    return func_00717328(BERConstraintUint2(item, out));
}

/* Template step (older form): unpacks a row of on-off bits, and turns its error number into the library's own. Out: 0
   when it worked, else the error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007173F0(void *item, void *out) {
    return func_00717328(BERDecodeBitString(item, out));
}

/* Template step (older form): notes where a value's bytes are and how many there are, without unpacking them, and turns
   its error number into the library's own. Out: 0 when it worked, else the error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00717410(void *item, void *out) {
    return func_00717328(func_00717810(item, out));
}

/* Template step (older form): unpacks a whole number of zero or more into the caller's fixed-size space, and turns its
   error number into the library's own. Out: 0 when it worked, else the error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00717430(void *item, void *out) {
    return func_00717328(BERDecodeUnsignedInt(item, out));
}

/* Template step (older form): notes where a whole number of zero or more sits in the message and its length, and turns
   its error number into the library's own. Out: 0 when it worked, else the error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00717450(void *item, void *out) {
    return func_00717328(BERDecodeUnsignedIntPointer(item, out));
}

/* Template step (older form): unpacks a 2-byte number (0 to 65,535), and turns its error number into the library's own.
   Out: 0 when it worked, else the error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00717470(void *item, void *out) {
    return func_00717328(BERDecodeUint2(item, out));
}

/* Template step (older form): unpacks a 4-byte number (0 to about 4 billion), and turns its error number into the
   library's own. Out: 0 when it worked, else the error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00717490(void *item, void *out) {
    return func_00717328(BERDecodeUint4(item, out));
}

/* Template step (older form): unpacks a date and time written with a two-digit year, and turns its error number into
   the library's own. Out: 0 when it worked, else the error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007174B0(void *item, void *out) {
    return func_00717328(func_00718050(item, out));
}

/* Template step (older form): packs a row of on-off bits, and turns its error number into the library's own. Out: 0
   when it worked, else the error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007174D0(void *ctx, u32 tag, u8 *tagBytes, void *in) {
    return func_00717328(func_00717AB0(ctx, tag, tagBytes, in));
}

/* Template step (older form): packs a row of on-off switches with names, leaving off the "off" ones at the end, and
   turns its error number into the library's own. Out: 0 when it worked, else the error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007174F0(void *ctx, u32 tag, u8 *tagBytes, void *in) {
    return func_00717328(func_007178E0(ctx, tag, tagBytes, in));
}

/* Template step (older form): packs bytes the caller gives as one value, and turns its error number into the library's
   own. Out: 0 when it worked, else the error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00717510(void *ctx, u32 tag, u8 *tagBytes, void *in) {
    return func_00717328(func_00717828(ctx, tag, tagBytes, in));
}

/* Template step (older form): copies a value that is already packed straight into the message, and turns its error
   number into the library's own. Out: 0 when it worked, else the error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00717530(void *ctx, u32 tag, u8 *tagBytes, void *in) {
    return func_00717328(func_00718198(ctx, tag, tagBytes, in));
}

/* Template step (older form): packs a whole number of zero or more, and turns its error number into the library's own.
   Out: 0 when it worked, else the error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00717550(void *ctx, u32 tag, u8 *tagBytes, void *in) {
    return func_00717328(DEREncodeUnsignedInt(ctx, tag, tagBytes, in));
}

/* Template step (older form): packs a 2-byte number (0 to 65,535), and turns its error number into the library's own.
   Out: 0 when it worked, else the error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00717570(void *ctx, u32 tag, u8 *tagBytes, void *in) {
    return func_00717328(func_00717C48(ctx, tag, tagBytes, in));
}

/* Template step (older form): packs a 4-byte number (0 to about 4 billion), and turns its error number into the
   library's own. Out: 0 when it worked, else the error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00717590(void *ctx, u32 tag, u8 *tagBytes, void *in) {
    return func_00717328(DEREncodeUint4(ctx, tag, tagBytes, in));
}

/* Template step (older form): packs a date and time written with a two-digit year, and turns its error number into the
   library's own. Out: 0 when it worked, else the error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007175B0(void *ctx, u32 tag, u8 *tagBytes, void *in) {
    return func_00717328(func_00718078(ctx, tag, tagBytes, in));
}

/* Template step: notes where a packed value's bytes start and how many there are (copied from the value's record,
   offset 12 bytes), without unpacking them. Out: 0 (it cannot fail).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00717810(void *item, void *out) {
    *(Pk8 *)out = *(Pk8 *)((u8 *)item + 0xC);
    return 0;
}

/* Template step for a value the message may leave out: sets the caller's "present" mark to 1, then unpacks the whole
   number (it may be below zero) into the space after the mark. Out: 0 when it worked, else the unpacker's error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00718838(void *item, s32 *out) {
    *out = 1;
    return func_007184C0(item, out + 1);
}

/* Template step for a value the message may leave out: sets the caller's "present" mark to 1, then unpacks the 2-byte
   number (0 to 65,535) into the space after the mark. Out: 0 when it worked, else the unpacker's error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00718858(void *item, s32 *out) {
    *out = 1;
    return BERDecodeUint2(item, out + 1);
}

/* Template step for a value the message may leave out: sets the caller's "present" mark to 1, then unpacks the 4-byte
   number (0 to about 4 billion) into the space after the mark. Out: 0 when it worked, else the unpacker's error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00718878(void *item, s32 *out) {
    *out = 1;
    return BERDecodeUint4(item, out + 1);
}

/* Packs a 2-byte number (0 to 65,535) as a whole number in two bytes, the high byte first. When the caller gives no
   number, the message leaves the value out and nothing is written. Out: 0 when it worked, else the packer's error
   number.
   Runs during the DNAS check.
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
