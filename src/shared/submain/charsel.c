#include "common.h"
#include "object.h"

/* SUBMAIN: lookups for the select screen. */

extern u8 D_00358EE8[];         /* pairs, 0xFF-terminated */

s32 func_0034B080(s32 x) {
    u8 *p = D_00358EE8;
    s32 v;
    s32 c;

    while ((v = p[0]) != 0xFF) {
        c = p[1];
        p += 2;
        if (c == x) {
            return v;
        }
    }
    return -1;
}

s32 func_0034B0C0(s32 x) {
    u8 *p = D_00358EE8;
    s32 v;
    s32 c;

    while ((v = p[0]) != 0xFF) {
        c = p[1];
        p += 2;
        if ((u8)v == x) {
            return (u8)c;
        }
    }
    return -1;
}

extern u8 D_00389696[];
extern u8 D_002F88B6[];
typedef struct {
    u16 v;
    u8 pad[0x98 - 2];
} Stride98;
extern Stride98 D_0030411A[];

/* 0 only while D_00389696 is set, entry 4 is chosen and its D_0030411A value is 1. */
s32 func_0034CA70(void) {
    if (D_00389696[0] == 0) {
        return 1;
    }
    if (D_002F88B6[0] != 4) {
        return 1;
    }
    return D_0030411A[D_002F88B6[0]].v != 1;
}

#include "object.h"

extern u8 D_00301D60[];         /* the system save */
extern u8 D_003023FC[];         /* items there are, per file */

u8 func_0034D610(u8 n);
#ifdef NON_MATCHING   /* first draft */
/* How much of save file n's item list is found, in percent. */
u8 func_0034D610(u8 n) {
    s32 i;
    s32 found;
    s32 total;
    s32 pct;

    total = D_003023FC[n];
    if (total == 0) {
        return 0;
    }
    found = 0;
    for (i = 0; i < D_00301D60[n + 0x69C]; i++) {
        if ((1 << (i & 0x1F)) & ((s32 *)(D_00301D60 + n * 8 + 0x51C))[i >> 5]) {
            found = (u8)(found + 1);
        }
    }
    pct = (u8)(((u8)found * 100) / total);
    if (pct < 0) {
        return 0;
    } else if (pct > 100) {
        return 100;
    }
    return pct;
}
#endif

#ifdef VERSION_F2
#define STATUS_BIT 0x20
#else
#define STATUS_BIT 0x80
#endif
s32 func_00634640(DrawObjFull *p, s32 a);   /* (GAME.BIN; records.c reads its result as a byte) */

/* Whether player p may be shown: not while func_00634640 or status bit 0x80 (File 2: 0x20) holds, unless flag 0x20000000 is set. */
s32 func_0034D0C0(DrawObjFull *p) {
    if (func_00634640(p, 0) != 0 || (p->unkBA0 & STATUS_BIT)) {
        if (p->unkBA4 & 0x20000000) {
            return 1;
        }
        return 0;
    }
    return 1;
}
