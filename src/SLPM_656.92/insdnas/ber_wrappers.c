// cc: ee-gcc2.96 -O2 -G0
/* insdnas: the same code as netdnas's ber_wrappers.c, at insdnas's addresses. */

#include "pes6/types.h"

/* An eight-byte value read and written without alignment. */
typedef struct __attribute__((packed)) {
    u64 v;
} Pk8;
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
extern s32 DEREncodeUnsignedInt();
extern s32 func_006B8868(void *item, void *out);
extern s32 func_006B88E0(void *item, void *out);
extern s32 func_006B8A28(void *item, void *out);
extern s32 func_006B8488(void *item, void *out);
extern s32 func_006B82B8(void *item, void *out);
extern s32 func_006B8200(void *item, void *out);
extern s32 func_006B8B70(void *item, void *out);
extern s32 func_006B8810(void *item, void *out);
extern s32 func_006B8A50(void *item, void *out);

s32 func_006B7DA8(void *item, void *out) {
    return _A_BSafeError(func_006B8760(item, out));
}

s32 func_006B7DC8(void *item, void *out) {
    return _A_BSafeError(func_006B8240(item, out));
}

s32 func_006B7DE8(void *item, void *out) {
    return _A_BSafeError(func_006B81E8(item, out));
}

s32 func_006B7E08(void *item, void *out) {
    return _A_BSafeError(func_006B8868(item, out));
}

s32 func_006B7E28(void *item, void *out) {
    return _A_BSafeError(func_006B88E0(item, out));
}

s32 func_006B7E48(void *item, void *out) {
    return _A_BSafeError(func_006B85C8(item, out));
}

s32 func_006B7E68(void *item, void *out) {
    return _A_BSafeError(func_006B87A8(item, out));
}

s32 func_006B7E88(void *item, void *out) {
    return _A_BSafeError(func_006B8A28(item, out));
}

s32 func_006B7EA8(void *item, void *out) {
    return _A_BSafeError(func_006B8488(item, out));
}

s32 func_006B7EC8(void *item, void *out) {
    return _A_BSafeError(func_006B82B8(item, out));
}

s32 func_006B7EE8(void *item, void *out) {
    return _A_BSafeError(func_006B8200(item, out));
}

s32 func_006B7F08(void *item, void *out) {
    return _A_BSafeError(func_006B8B70(item, out));
}

s32 func_006B7F28(void *item, void *out) {
    return _A_BSafeError(DEREncodeUnsignedInt(item, out));
}

s32 func_006B7F48(void *item, void *out) {
    return _A_BSafeError(func_006B8620(item, out));
}

s32 func_006B7F68(void *item, void *out) {
    return _A_BSafeError(func_006B8810(item, out));
}

s32 func_006B7F88(void *item, void *out) {
    return _A_BSafeError(func_006B8A50(item, out));
}

s32 func_006B81E8(void *src, void *dst) {
    *(Pk8 *)dst = *(Pk8 *)((u8 *)src + 12);
    return 0;
}

s32 func_006B9210(void *a, s32 *b, void *c, void *d) {
    *b = 1;
    return func_006B8E98(a, b + 1, c, d);
}

s32 func_006B9230(void *a, s32 *b, void *c, void *d) {
    *b = 1;
    return func_006B85C8(a, b + 1, c, d);
}

s32 func_006B9250(void *a, s32 *b, void *c, void *d) {
    *b = 1;
    return func_006B87A8(a, b + 1, c, d);
}

/* Encodes a 16-bit value as two big-endian bytes. */
s32 func_006B8620(void *a, s32 b, s32 c, u16 *p) {
    BerItem item;
    u8 buf[2];
    if (p == 0) return 0;
    buf[1] = (u8)*p;
    buf[0] = *p >> 8;
    item.data = buf;
    item.len = 2;
    return DEREncodeUnsignedInt(a, b, c, &item);
}
