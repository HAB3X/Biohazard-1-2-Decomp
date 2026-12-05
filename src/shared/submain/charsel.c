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

extern u32 D_0023BE14;           /* players in the game */
extern DrawObjFull D_00476DD0[];
s32 func_00634640(DrawObjFull *p, s32 a);

/* The item records (D_00389650; items.c clears them), as far as the found bits. */
typedef struct {
    u8 unk0[0x18];
    u32 unk18[8];       /* 0x18: a tally per slot (func_0034CE90 turns it into percentages) */
    u8 unk38[0x48 - 0x38];
    s32 found[2];       /* 0x48: a bit per item kind found */
} ItemRecords;

extern ItemRecords D_00389650;
extern u8 D_003896A4[];             /* (inside D_00389650) kinds of item in the scenario */

/* Each slot's share of D_00389650.unk18 in percent into out[1..7]; out[0] gets what is left of 100. */
void func_0034CE90(u8 *out) {
    ItemRecords *rec = &D_00389650;
    u32 total = 0;
    s16 i;
    s16 rest;

    memset(out, 0, 8);
    for (i = 0; i < 8; i++) {
        total += rec->unk18[i];
    }
    rest = 100;
    if (total != 0) {
        for (i = 1; i < 8; i++) {
            out[i] = rec->unk18[i] * 100 / total;
            rest -= out[i];
            if (rest < 0) {
                rest = 0;
            }
        }
    }
    out[0] = rest;
}

/* How many players are in play (none unless D_00389696 is set). */
s8 func_0034CF90(void) {
    u32 i;
    s8 n = 0;

    if (D_00389696[0] != 0) {
        for (i = 0; i < D_0023BE14; i++) {
            /* match: this caller masks the result to a byte; the s32 declaration alone drops the andi. */
            if ((u8)func_00634640(&D_00476DD0[i], 0) == 0) {
                n++;
            }
        }
    }
    return n;
}

extern u8 D_00301D60[];         /* the system save */
extern u8 D_003023FC[];         /* items there are, per file */

/* Save file n's ratio of the 0x30 records' second counts to their first ones, in percent. */
s8 func_0034D020(u8 n) {
    s8 r = 0;
    s32 a;
    s32 b;
    s32 i;

    for (b = 0, a = 0, i = 0; i < 0x30; i++) {
        a += *(u16 *)(D_00301D60 + n * 0x1CE4 + i * 0x98 + 0x6D4);
        b += *(u16 *)(D_00301D60 + n * 0x1CE4 + i * 0x98 + 0x6D6);
    }
    if (a != 0) {
        r = b * 100 / a;
    }
    return r;
}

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

/* The percent of the scenario's item kinds found (D_00389650.found); 100 when it has none. */
u8 func_0034D570(void) {
    s32 i;
    u8 n = 0;

    for (i = 0; i < 0x40; i++) {
        if (D_00389650.found[i >> 5] & (1 << (i & 0x1F))) {
            n++;
        }
    }
    if (D_003896A4[0]) {
        return n * 100 / D_003896A4[0];
    }
    return 100;
}

#ifndef VERSION_F2
/* Whether every item of every file (five, D_00301D60 + 0x69C items each) is found. */
s32 func_0034D6F0(void) {
    s32 i;
    s32 j;
    u16 total;
    u16 found;
    u8 n;

    found = total = 0;
    for (i = 0; i < 5; i++) {
        n = D_00301D60[i + 0x69C];
        if (n == 0) {
            return 0;
        }
        total += n;
        for (j = 0; j < n; j++) {
            /* match: the word read on its own, its offset in this order. */
            s32 w = *(s32 *)(D_00301D60 + i * 8 + (j >> 5) * 4 + 0x51C);

            if (w & (1 << (j & 0x1F))) {
                found++;
            }
        }
    }
    return found == total;
}
#endif
