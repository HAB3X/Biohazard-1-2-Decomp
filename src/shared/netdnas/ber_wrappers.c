// cc: ee-gcc2.96 -O2 -G0
/* The old BER interface: wrappers that translate the status of the new BER and DER routines (func_00717328) and small converters. */

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define BERConstraintUint2 f2_func_00707290
#define BERDecodeBitString f2_func_00706D70
#define BERDecodeUint2 f2_func_007070F8
#define BERDecodeUint4 f2_func_007072D8
#define BERDecodeUnsignedInt f2_func_00707398
#define BERDecodeUnsignedIntPointer f2_func_00707410
#define DEREncodeUint4 f2_func_00707340
#define DEREncodeUnsignedInt f2_func_00707478
#define func_00717328 f2_func_00706830
#define func_007178E0 f2_func_00706DE8
#define func_00717AB0 f2_func_00706FB8
#define func_007184C0 f2_func_007079C8
#endif

#include "pes6/types.h"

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
extern s32 func_007184C0(void *a, s32 *b, void *c, void *d);
extern s32 BERDecodeUint2();
extern s32 BERDecodeUint4();
extern s32 DEREncodeUnsignedInt();
extern s32 BERDecodeUnsignedInt(void *item, void *out);
extern s32 BERDecodeUnsignedIntPointer(void *item, void *out);
extern s32 func_00718050(void *item, void *out);
extern s32 func_00717AB0(void *item, void *out);
extern s32 func_007178E0(void *item, void *out);
extern s32 func_00717828(void *item, void *out);
extern s32 func_00718198(void *item, void *out);
extern s32 func_00717C48();
extern s32 DEREncodeUint4(void *item, void *out);
extern s32 func_00718078(void *item, void *out);

s32 func_007173D0(void *item, void *out) {
    return func_00717328(BERConstraintUint2(item, out));
}

s32 func_007173F0(void *item, void *out) {
    return func_00717328(BERDecodeBitString(item, out));
}

s32 func_00717410(void *item, void *out) {
    return func_00717328(func_00717810(item, out));
}

s32 func_00717430(void *item, void *out) {
    return func_00717328(BERDecodeUnsignedInt(item, out));
}

s32 func_00717450(void *item, void *out) {
    return func_00717328(BERDecodeUnsignedIntPointer(item, out));
}

s32 func_00717470(void *item, void *out) {
    return func_00717328(BERDecodeUint2(item, out));
}

s32 func_00717490(void *item, void *out) {
    return func_00717328(BERDecodeUint4(item, out));
}

s32 func_007174B0(void *item, void *out) {
    return func_00717328(func_00718050(item, out));
}

s32 func_007174D0(void *item, void *out) {
    return func_00717328(func_00717AB0(item, out));
}

s32 func_007174F0(void *item, void *out) {
    return func_00717328(func_007178E0(item, out));
}

s32 func_00717510(void *item, void *out) {
    return func_00717328(func_00717828(item, out));
}

s32 func_00717530(void *item, void *out) {
    return func_00717328(func_00718198(item, out));
}

s32 func_00717550(void *item, void *out) {
    return func_00717328(DEREncodeUnsignedInt(item, out));
}

s32 func_00717570(void *item, void *out) {
    return func_00717328(func_00717C48(item, out));
}

s32 func_00717590(void *item, void *out) {
    return func_00717328(DEREncodeUint4(item, out));
}

s32 func_007175B0(void *item, void *out) {
    return func_00717328(func_00718078(item, out));
}

s32 func_00717810(void *src, void *dst) {
    *(Pk8 *)dst = *(Pk8 *)((u8 *)src + 12);
    return 0;
}

s32 func_00718838(void *a, s32 *b, void *c, void *d) {
    *b = 1;
    return func_007184C0(a, b + 1, c, d);
}

s32 func_00718858(void *a, s32 *b, void *c, void *d) {
    *b = 1;
    return BERDecodeUint2(a, b + 1, c, d);
}

s32 func_00718878(void *a, s32 *b, void *c, void *d) {
    *b = 1;
    return BERDecodeUint4(a, b + 1, c, d);
}

/* Encodes a 16-bit value as two big-endian bytes. */
s32 func_00717C48(void *a, s32 b, s32 c, u16 *p) {
    BerItem item;
    u8 buf[2];
    if (p == 0) return 0;
    buf[1] = (u8)*p;
    buf[0] = *p >> 8;
    item.data = buf;
    item.len = 2;
    return DEREncodeUnsignedInt(a, b, c, &item);
}
