#include "common.h"
#include "object.h"
#include "syssave.h"
#include "recordlog.h"
#include "game.h"

/* SUBMAIN: lookups for the select screen, the shares the record pages show, the scores, the documents
   found, the saved game state's restore and the record log's copy. */

/* The item records (D_00389650; items.c clears them), as far as the found bits. */
typedef struct {
    u8 unk0[0x18];
    u32 unk18[8];       /* 0x18: a tally per slot (func_0034CE90 turns it into percentages) */
    u8 unk38[0x44 - 0x38];
    u8 unk44;
    u8 unk45;
    u8 unk46[2];
    s32 found[2];       /* 0x48: a bit per item kind found */
} ItemRecords;

extern ItemRecords D_00389650;
extern u8 D_00389696[];
extern u8 D_003896A4[];             /* (inside D_00389650) kinds of item in the scenario */
extern u8 D_002F88B6[];
extern u8 D_00358EE8[];             /* pairs, 0xFF-terminated */
extern u32 D_0023BE14;              /* players in the game */
extern DrawObjFull D_00476DD0[];
s32 func_00634640(DrawObjFull *p, s32 a);   /* (GAME.BIN; records.c reads its result as a byte) */
void *memset(void *p, s32 c, u32 n);

/* The status bits each kind of player keeps through a save. */
#ifdef VERSION_F2
#define OWN_STATUS 0x400003
#define OTHER_STATUS 0x1400DFB
#else
#define OWN_STATUS 0x1003
#define OTHER_STATUS 0x200057FB
#endif

/* A player as the saved game state keeps it. */
typedef struct {
    u8 unk0[0x14];
    u16 unk14;          /* to o->unk1E2; player 0's is also D_003065AC */
    u8 unk16[2];
    u8 unk18;           /* to o->unkB98 */
    u8 unk19;
    u16 unk1A;          /* to o->unkBB4 */
    u8 unk1C;           /* to o->costume */
    u8 unk1D[3];
    u32 unk20;          /* bits for o->unkBA0 */
    u32 unk24;          /* bits for o->unkBA4 */
    u8 unk28[0x3A - 0x28];
    u8 unk3A;
    u8 unk3B[0x10C - 0x3B];
} SavedPlayer;          /* 0x10C */

#ifndef VERSION_F2
/* The saved copies of D_003614F0's, D_0071A030's, D_003967D0's and D_00395720's entries. */
typedef struct {
    u16 unk0;
    u8 unk2;
    u8 unk3;
    Vec3 pos;           /* 0x04 */
    u16 unk10;
    u16 unk12;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
} SavedThing;           /* 0x20 */

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    s16 unkC;
    u8 unkE;
    s8 unkF;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    u8 unk14;
    u8 unk15[3];
} SavedEnemy;           /* 0x18 */

typedef struct {
    s8 unk0;
    u8 unk1;
    u8 unk2;
    s8 unk3;
    Vec3 pos;           /* 0x04 */
    u16 unk10;
    u16 unk12;
    u32 unk14;
    s16 unk18;
    u16 unk1A;
    s8 unk1C;
    s8 unk1D;
    u16 unk1E;
} SavedItem;            /* 0x20 */

typedef struct {
    s8 unk0;
    u8 unk1;
    s8 unk2;
    s8 unk3;
    u32 unk4;
} SavedDoor;            /* 0x8 */

/* D_003614F0's entries. */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2[2];
    u16 unk4;
    u8 unk6;
    u8 unk7;
    Vec3 pos;           /* 0x08 */
    u16 unk14;
    u8 unk16[0x22 - 0x16];
    u16 unk22;
    u8 unk24[0x38 - 0x24];
    u32 unk38;
    u32 unk3C;
    u32 unk40;
    u8 unk44[0x78 - 0x44];
} ThingView;            /* 0x78 */

typedef struct {
    u8 unk0[0x10];
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u16 unk1C;
    u8 unk1E[2];
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 unk23[0x2A - 0x23];
    u8 unk2A;
    u8 unk2B[3];
    u8 unk2E;
    u8 unk2F[0x40 - 0x2F];
    u8 unk40;
    u8 unk41[4];
    u8 unk45;
    u8 unk46[0x60 - 0x46];
} EnemyView;            /* 0x60 */

typedef struct {
    s8 active;
    u8 unk1;
    u8 unk2;
    s8 unk3;
    u16 unk4;
    s16 unk6;
    Vec3 pos;           /* 0x08 */
    u16 unk14;
    u16 unk16;
    u32 flags;          /* 0x18 */
    u8 unk1C[0x24 - 0x1C];
    u16 unk24;
    u8 unk26[2];
    u16 unk28;
    u8 unk2A;
    u8 unk2B;
    s8 unk2C;
    s8 unk2D;
    u8 unk2E[0x3C - 0x2E];
} ItemView;             /* 0x3C */

typedef struct {
    u8 unk0;
    u8 unk1[2];
    u8 unk3;
    u8 unk4[0x18 - 4];
    u8 unk18;
    u8 unk19;
    u8 unk1A[0x24 - 0x1A];
    u32 unk24;
    u8 unk28[0x3C - 0x28];
} DoorView;             /* 0x3C */
#endif

/* The saved game state (D_002FAD60), as far as this restores it. */
typedef struct {
    u32 time;           /* 0x0000: frames played */
    u8 unk4;
    u8 unk5;
    u16 unk6;
    u16 unk8;
    u8 unkA;
    u8 unkB;            /* players */
    u8 unkC[0xC0];      /* 0x000C: D_0048AC10 */
    u8 unkCC[0xC0];     /* 0x00CC: D_0048ACD0 */
    u8 unk18C[0x40];    /* 0x018C: D_0048AD90 */
    u8 unk1CC[0x40];    /* 0x01CC: D_0048ADD0 */
#ifdef VERSION_F2
    u8 unk20C[0x224 - 0x20C];
    u8 unk225[0x80];    /* File 2: 0x0224: D_0048AEB0 */
    u8 unk2A4[0x1DE4 - 0x2A4];
    SavedPlayer player[3];      /* 0x1DE4 */
#else
    u8 unk20C[0x10];    /* 0x020C: D_0048AE10 */
    u8 unk21C;          /* 0x021C: D_0048AEA4 */
    u8 unk21D;
    u8 unk21E;          /* 0x021E: D_0048AEA9 */
    u8 unk21F;
    u16 unk220;         /* 0x0220: D_0048AEAA */
    u8 unk222[3];
    u8 unk225[0x80];    /* 0x0225: D_0048AEB0 */
    u8 unk2A5[0x80];    /* 0x02A5: D_0048AF30 */
    u8 unk325;
    u8 unk326[0x600];   /* 0x0326: D_0048AFB0 */
    u8 unk926[0x400];   /* 0x0926: D_0048B5B0 */
    u8 unkD26[0x200];   /* 0x0D26: D_0048B9C0 */
    u8 unkF26[2];
    u8 unkF28[0x20];    /* 0x0F28: D_0048BBC0 */
    u16 unkF48;         /* 0x0F48: D_0048BDE0 */
    u8 unkF4A[0x20];    /* 0x0F4A: D_0048BDE2 */
    u8 unkF6A[0x10];    /* 0x0F6A: D_0048BE02 */
    u8 unkF7A[0x1764 - 0xF7A];
    SavedPlayer player[3];      /* 0x1764 */
    SavedThing thing[0x40];     /* 0x1A88 */
    u8 unk2288[0x78];           /* 0x2288: thing kind 0x1D's, kept whole */
    SavedEnemy enemy[0x160];    /* 0x2300 */
    SavedItem item[0x100];      /* 0x4400 */
    SavedDoor door[0x20];       /* 0x6400 */
#endif
} SavedGame;

extern SavedGame D_002FAD60;
extern u8 D_0048AEB0[];
extern u8 D_0048AC10[];
extern u8 D_0048ACD0[];
extern u8 D_0048AD90[];
extern u8 D_0048ADD0[];
extern u16 D_0023BBA0;
extern u8 D_0023BB28;
extern u16 D_003065AA[];
extern u16 D_003065AC[];
extern u16 D_003065AE[];
void *memcpy(void *to, const void *from, u32 n);

#ifndef VERSION_F2
extern ThingView D_003614F0[0x40];
extern EnemyView D_0071A030[];
extern ItemView D_003967D0[0x100];
extern DoorView D_00395720[0x20];
extern u8 D_0048AE10[];
extern u8 D_0048AEA4[];
extern u8 D_0048AEA5[];
extern u16 D_0048AEAA[];
extern u8 D_0048AF30[];
extern u8 D_0048AFB0[];
extern u8 D_0048B5B0[];
extern u8 D_0048B9C0[];
extern u8 D_0048BBC0[];
extern u16 D_0048BDE0[];
extern u8 D_0048BDE2[];
extern u8 D_0048BE02[];
u8 func_00583D60(s16 id);
void func_00635390(DrawObjFull *o, u8 v);
#endif

/* An entry of the saved record log: a RecordNode's values. */
typedef struct {
    u32 time;           /* 0x0 */
    u16 id;             /* 0x4 */
    u8 used;            /* 0x6 */
    u8 unk7;
    u16 unk8;
    u16 unk10;          /* 0xA */
    u16 unk12;          /* 0xC */
    u16 unk14;          /* 0xE */
} SavedRecord;          /* 0x10 */

extern SavedRecord D_008B4C40[];
extern s32 D_0023C28C;

extern f32 D_00359B60[];            /* per D_0048BF60.unkBA % 4 */
extern u32 D_003896A0[];            /* (inside D_00389650) the points scored */
extern u8 D_0048AEA9[];             /* facts collected */
extern f32 D_00359B40[];            /* per flags: unk44 and unk45 still clear */
f32 func_00191BD0(f32 x);
f32 func_0034D790(u8 mode, u8 k);
extern f32 D_00359B50[];            /* per D_0048BF60.unkBA % 4 */
extern f32 D_00359B70[];            /* per how many of players 1 and 2 are down (3 alone, 4 off) */
extern f32 D_00239CF0;
extern u8 D_003896A7[];             /* the time band reached */
extern u8 D_00306647[];
extern s32 *D_00359DB0[];           /* per k: the bands' times, falling (mode 1) */
extern s32 *D_00359DD0[];           /* (the other modes) */
extern s32 *D_00359DF0[];           /* (the other modes, while D_00306647) */
extern f32 D_00359D70[];            /* per band, mode 1 */
extern f32 D_00359D90[];
extern u8 *D_003065DC[];            /* (Options) work buffer */
extern u8 *D_00359EF0[];            /* per document: the items that show it (0xFF ends); NULL ends */
extern u8 D_0035D370[];             /* per item: got */
extern u8 D_0035A1C0[];             /* per document: its flag in D_003896A8 */
extern u16 D_003896A8[];

#ifdef VERSION_F2
#define STATUS_BIT 0x20
#else
#define STATUS_BIT 0x80
#endif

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

#ifndef VERSION_F2
/* 0 only while D_00389696 is set, record 4 is chosen and file 1's second count for it is 1. */
s32 func_0034CA70(void) {
    if (D_00389696[0] == 0) {
        return 1;
    }
    if (D_002F88B6[0] != 4) {
        return 1;
    }
    return D_00301D60.file[1].record[D_002F88B6[0]].unk2 != 1;
}
#endif

/* The other score: func_0034CD10's sum scaled by D_00359B50, D_00359B70, the flags, the time factor
   of k, and D_00239CF0 while D_0048BF60.unkC6 bit 0, rounded. */
s32 func_0034CAD0(u8 k) {
    ItemRecords *rec = &D_00389650;
    f32 share;      /* match: this declaration order. */
    f32 group;
    f32 scale;
    f32 points;
    f32 facts;
    f32 extra;
    u8 down;
    u8 flags;
    f32 time;
    f32 rate;
    f32 total;
    s32 score;

    points = D_003896A0[0];
    facts = D_0048AEA9[0] * 10;
    scale = D_00359B50[D_0048BF60.unkBA % 4];
    extra = 0.0f;
    flags = 0;
    if (D_00389696[0] != 0) {
        extra = 500.0f;
        if (D_0023BE14 == 1) {
            down = 3;
        } else {
            down = 0;
            if ((u8)func_00634640(&D_00476DD0[1], 0) == 0) {
                down++;
            }
            if ((u8)func_00634640(&D_00476DD0[2], 0) == 0) {
                down++;
            }
        }
        if (rec->unk44 == 0) {
            flags |= 1;
        }
        if (rec->unk45 == 0) {
            flags |= 2;
        }
    } else {
        down = 4;
    }
    group = D_00359B70[down];
    share = D_00359B40[flags];
    time = func_0034D790(1, k);
    rate = (D_0048BF60.unkC6 & 1) ? D_00239CF0 : 1.0f;
    total = rate * (share * (time * (scale * (group * (extra + (points + facts))))));
    score = total;
    if (!(func_00191BD0(total) < 0.5f)) {
        score++;
    }
    return score;
}

/* The scenario's score: points, 10 a fact (and 500 while D_00389696), scaled by D_00359B60, the time
   factor of k and a bonus, rounded. */
s32 func_0034CD10(u8 k) {
    ItemRecords *rec = &D_00389650;
    f32 scale;     /* match: this declaration order. */
    f32 points;
    f32 facts;
    f32 extra;
    u8 flags;
    f32 time;
    f32 total;
    s32 score;

    points = D_003896A0[0];
    facts = D_0048AEA9[0] * 10;
    scale = D_00359B60[D_0048BF60.unkBA % 4];
    extra = 0.0f;
    flags = 0;
    if (D_00389696[0] != 0) {
        extra = 500.0f;
        if (rec->unk44 == 0) {
            flags |= 1;
        }
        if (rec->unk45 == 0) {
            flags |= 2;
        }
    }
    time = func_0034D790(0, k);
    total = D_00359B40[flags] * (time * (scale * (extra + (points + facts))));
    score = total;
    if (!(func_00191BD0(total) < 0.5f)) {
        score++;
    }
    return score;
}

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

#ifndef VERSION_F2
/* Save file n's ratio of its 48 records' second counts to their first ones, in percent. */
s8 func_0034D020(u8 n) {
    s8 r = 0;
    s32 a;
    s32 b;
    s32 i;

    for (b = 0, a = 0, i = 0; i < 0x30; i++) {
        a += D_00301D60.file[n].record[i].unk0;
        b += D_00301D60.file[n].record[i].unk2;
    }
    if (a != 0) {
        r = b * 100 / a;
    }
    return r;
}
#endif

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

#ifndef VERSION_F2
/* The sum of file n's records' first counts. */
static inline u32 Plays(u8 n) {
    u32 plays = 0;
    s32 i;
    SystemSave *save = &D_00301D60;

    for (i = 0; i < 0x30; i++) {
        plays += save->file[n].record[i].unk0;
    }
    return plays;
}

/* match: Plays with a halfword counter and without the save pointer, as func_0034D120 counts. */
static inline u32 PlaysShort(u8 n) {
    u32 plays = 0;
    s16 i;

    for (i = 0; i < 0x30; i++) {
        plays += D_00301D60.file[n].record[i].unk0;
    }
    return plays;
}

/* File n's eight unk1C88 tallies as percentages into out[1..7]; out[0] gets what is left of 100. All
   stay 0 while the file's records have no first count. */
void func_0034D120(u8 n, u8 *out) {
    u32 total;
    s16 rest;
    s16 i;
    SystemSave *save = &D_00301D60;

    memset(out, 0, 8);
    if (PlaysShort(n) != 0) {
        total = 0;
        for (i = 0; i < 8; i++) {
            total += save->file[n].unk1C88[i];
        }
        rest = 100;
        if (total != 0) {
            for (i = 1; i < 8; i++) {
                out[i] = save->file[n].unk1C88[i] * 100 / total;
                rest -= out[i];
            }
            rest = PERCENT(rest);
        }
        out[0] = rest;
    }
}

/* File n's nine unk1CD0 counts, each in percent of the sum of its records' first counts. */
void func_0034D2B0(u8 n, u8 *out) {
    s32 plays = 0;
    s32 i;
    SystemSave *save = &D_00301D60;

    for (i = 0; i < 0x30; i++) {
        plays += save->file[n].record[i].unk0;
    }
    memset(out, 0, 9);
    if (plays != 0) {
        for (i = 0; i < 9; i++) {
            out[i] = save->file[n].unk1CD0[i] * 100 / plays;
            out[i] = PERCENT(out[i]);
        }
    }
}

/* File n's four unk1CAC tallies as percentages of their sum. */
void func_0034D3C0(u8 n, u8 *out) {
    u32 total = 0;
    s32 i;
    SystemSave *save = &D_00301D60;

    for (i = 0; i < 4; i++) {
        total += save->file[n].unk1CAC[i];
    }
    memset(out, 0, 4);
    if (total != 0) {
        for (i = 0; i < 4; i++) {
            out[i] = save->file[n].unk1CAC[i] * 100 / total;
            out[i] = PERCENT(out[i]);
        }
    }
}

/* File n's unk1CA8 over the sum of its records' first counts, at most 100. */
u8 func_0034D4C0(u8 n) {
    u32 plays = Plays(n);
    u8 r = 0;

    if (plays != 0) {
        r = D_00301D60.file[n].unk1CA8 / plays;
        r = PERCENT(r);
    }
    return r;
}
#endif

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

/* How much of scenario n's item list is found, in percent. */
u8 func_0034D610(u8 n) {
    u8 total = D_00301D60.itemCount[n];
    s32 i;
    u8 found;
    u8 pct;

    if (total == 0) {
        return 0;
    }
    found = 0;
    for (i = 0; i < D_00301D60.itemCount[n]; i++) {
        if (D_00301D60.itemBits[n][i >> 5] & (1 << (i & 0x1F))) {
            found++;
        }
    }
    pct = found * 100 / total;
    return PERCENT(pct);
}

#ifndef VERSION_F2
/* Whether every item of every scenario (five) is found. */
s32 func_0034D6F0(void) {
    s32 i;
    s32 j;
    u16 total;
    u16 found;
    u8 n;

    found = total = 0;
    for (i = 0; i < 5; i++) {
        n = D_00301D60.itemCount[i];
        if (n == 0) {
            return 0;
        }
        total += n;
        for (j = 0; j < n; j++) {
            /* match: the word read on its own. */
            s32 w = D_00301D60.itemBits[i][j >> 5];

            if (w & (1 << (j & 0x1F))) {
                found++;
            }
        }
    }
    return found == total;
}
#endif

/* The factor of the time played (frames) for mode and k: the band is the first whose time it
   reaches. */
f32 func_0034D790(u8 mode, u8 k) {
    s32 *p;

    D_003896A7[0] = 0;
    if (D_00389696[0] != 0) {
        D_003896A7[0]++;
        if (mode == 1) {
            p = D_00359DB0[k];
        } else if (D_00306647[0] != 0) {
            p = D_00359DF0[k];
        } else {
            p = D_00359DD0[k];
        }
        while (D_0048BF60.unk18 < *p) {
            p++;
            D_003896A7[0]++;
        }
    }
    return mode == 1 ? D_00359D70[D_003896A7[0]] : D_00359D90[D_003896A7[0]];
}

#ifndef VERSION_F2
/* Finds the documents the items got show, flags in D_003896A8 the ones new to the system save, and
   adds them to it. */
void func_0034DFD0(void) {
    u8 *q;
    s32 i = 0;
    u8 **p = D_00359EF0;
    u32 *now;
    u32 *fresh;
    u8 found;
    s32 j;

    now = (u32 *)D_003065DC[0];
    fresh = (u32 *)(D_003065DC[0] + 0x2000);
    memset(now, 0, 0x100);
    memset(fresh, 0, 0x100);
    while ((q = *p) != NULL) {
        if (D_00301D60.unk4094[i >> 5] & (1 << (i & 0x1F))) {
            p++;
            i++;
            continue;
        }
        found = 0;
        for (; *q != 0xFF; q++) {
            if (D_0035D370[*q] != 0) {
                found = 1;
                break;
            }
        }
        if (found) {
            now[i >> 5] |= 1 << (i & 0x1F);
        }
        p++;
        i++;
    }
    for (j = 0; j < 8; j++) {
        fresh[j] = now[j] & (D_00301D60.unk4094[j] ^ now[j]);
    }
    for (i = 0; i < 0x100; i++) {
        if (fresh[i >> 5] & (1 << (i & 0x1F))) {
            D_003896A8[0] |= (u16)(1 << D_0035A1C0[i]);
        }
    }
    for (i = 0; i < 8; i++) {
        D_00301D60.unk4094[i] |= now[i];
    }
}
#endif

/* Takes the first three players and the scene flags back from the saved game state. */
void func_0034E9E0(void) {
    s32 i;
    DrawObjFull *o;
    SavedPlayer *p;

    D_003065AA[0] = D_002FAD60.unk4;
    D_0048BF60.unkBA = D_002FAD60.unk5;
    D_0023BBA0 = D_002FAD60.unk6;
    D_0023BB28 = D_002FAD60.unk8;
    D_003065AC[0] = D_002FAD60.player[0].unk14;
    memcpy(D_0048AEB0, D_002FAD60.unk225, 0x80);
    D_003065AE[0] = D_0048AEB0[D_003065AC[0]];
    D_0048BF60.unk18 = D_002FAD60.time;
    D_0048BF60.unkC6 = D_002FAD60.unkA;
    D_0048BF60.unkBF = D_002FAD60.unkB;
    D_0023BE14 = (u8)D_0048BF60.unkBF;
    memcpy(D_0048AC10, D_002FAD60.unkC, 0xC0);
    memcpy(D_0048ACD0, D_002FAD60.unkCC, 0xC0);
    memcpy(D_0048AD90, D_002FAD60.unk18C, 0x40);
    memcpy(D_0048ADD0, D_002FAD60.unk1CC, 0x40);
    for (o = D_00476DD0, p = D_002FAD60.player, i = 0; i < 3; i++, p++, o++) {
        if (i == 0) {
            o->isNpc = 0;
        } else {
            o->isNpc = 1;
        }
        o->unk1E2 = p->unk14;
        o->unkB98 = p->unk18;
        o->costume = p->unk1C;
        o->unkBB4 = p->unk1A;
        if (i == 0) {
            o->unkBA0 |= p->unk20 & OWN_STATUS;
        } else {
            o->unkBA0 |= p->unk20 & OTHER_STATUS;
        }
        o->unkBA4 |= p->unk24 & 0x1038;
    }
}

#ifndef VERSION_F2
/* Takes the rest of the saved game state back: the flags, the room's things, enemies, items, doors
   and the three players' unk3A. */
void func_0034EBC0(void) {
    ItemView *it;       /* match: this declaration order. */
    s32 i;
    EnemyView *e;
    ThingView *t;
    SavedEnemy *se;
    SavedThing *st;
    DoorView *d;
    SavedItem *si;
    SavedDoor *sd;

    memcpy(D_0048AC10, D_002FAD60.unkC, 0xC0);
    memcpy(D_0048ACD0, D_002FAD60.unkCC, 0xC0);
    memcpy(D_0048AD90, D_002FAD60.unk18C, 0x40);
    memcpy(D_0048ADD0, D_002FAD60.unk1CC, 0x40);
    memcpy(D_0048AE10, D_002FAD60.unk20C, 0x10);
    D_0048AEA4[0] = D_002FAD60.unk21C;
    D_0048AEA5[0] = D_002FAD60.unk21D;
    D_0048AEA9[0] = D_002FAD60.unk21E;
    D_0048AEAA[0] = D_002FAD60.unk220;
    memcpy(D_0048AF30, D_002FAD60.unk2A5, 0x80);
    memcpy(D_0048AFB0, D_002FAD60.unk326, 0x600);
    memcpy(D_0048B5B0, D_002FAD60.unk926, 0x400);
    memcpy(D_0048B9C0, D_002FAD60.unkD26, 0x200);
    memcpy(D_0048BBC0, D_002FAD60.unkF28, 0x40);
    D_0048BDE0[0] = D_002FAD60.unkF48;
    memcpy(D_0048BDE2, D_002FAD60.unkF4A, 0x20);
    memcpy(D_0048BE02, D_002FAD60.unkF6A, 0x10);
    for (t = D_003614F0, st = D_002FAD60.thing, i = 0; i < 0x40; i++, t++, st++) {
        if (t->unk0 != 0) {
            if (D_003065AA[0] == 1 && t->unk4 == 0x1D) {
                memcpy(t, D_002FAD60.unk2288, 0x78);
                continue;
            }
            t->unk4 = st->unk0;
            t->unk7 = st->unk2;
            t->unk1 = st->unk3;
            t->pos = st->pos;
            t->unk14 = st->unk10;
            t->unk22 = st->unk12;
            t->unk38 = st->unk14;
            t->unk3C = st->unk18;
            t->unk40 = st->unk1C;
        }
    }
    for (e = D_0071A030, se = D_002FAD60.enemy, i = 0; i < D_0048BF60.unkBE; i++, se++, e++) {
        e->unk10 = se->unk0;
        e->unk14 = se->unk4;
        e->unk18 = se->unk8;
        e->unk1C = se->unkC;
        e->unk20 = se->unkE;
        e->unk21 = se->unkF;
        e->unk22 = se->unk10;
        e->unk2A = se->unk11;
        e->unk2E = se->unk12;
        e->unk40 = se->unk13;
        e->unk45 = se->unk14;
    }
    for (it = D_003967D0, si = D_002FAD60.item, i = 0; i < 0x100; i++, it++, si++) {
        it->active = si->unk0;
        it->unk1 = si->unk1;
        it->unk2 = si->unk2;
        it->unk3 = si->unk3;
        it->pos = si->pos;
        it->unk4 = si->unk10;
        it->unk6 = si->unk12;
        it->unk2B = func_00583D60(it->unk6);
        it->flags = (it->flags & 0xDFD5F3FE) | (si->unk14 & 0x202A0C01);
        it->unk24 = si->unk18;
        it->unk28 = si->unk1A;
        it->unk2C = si->unk1C;
        it->unk2D = si->unk1D;
        if (it->unk3 == 0) {
            it->unk14 = 0;
            it->unk16 = si->unk1E;
        }
    }
    for (i = 0; i < 3; i++) {
        func_00635390(&D_00476DD0[i], D_002FAD60.player[i].unk3A);
    }
    for (d = D_00395720, sd = D_002FAD60.door, i = 0; i < 0x20; i++, sd++, d++) {
        d->unk0 = sd->unk0;
        d->unk3 = sd->unk1;
        d->unk18 = sd->unk2;
        d->unk19 = sd->unk3;
        d->unk24 = (d->unk24 & ~0x403D) | (sd->unk4 & 0x403D);
    }
}
#endif

static inline void SaveRecordNode(SavedRecord *s, RecordNode *n) {
    s->time = n->time;
    s->id = n->id;
    s->used = n->used;
    s->unk10 = n->unk10;
    s->unk12 = n->unk12;
    s->unk14 = n->unk14;
}

/* Copies the record log into D_008B4C40 (D_0023C28C entries); of its entries with id 0x26 only the
   last, put at the end. */
void func_0034D8B0(void) {
    RecordNode *n;
    RecordNode *last;
    SavedRecord *s = D_008B4C40;
    u8 found;

    memset(s, 0, 0x800);
    D_0023C28C = 0;
    found = 0;
    if (D_0023BD30 != 0x80) {
        n = D_0023BD38;
        while (n != NULL) {
            if (n->id == 0x26) {
                last = n;
                n = n->next;
                found = 1;
            } else {
                SaveRecordNode(s, n);
                s++;
                n = n->next;
                D_0023C28C++;
            }
        }
        if (found) {
            SaveRecordNode(s, last);
            D_0023C28C++;
        }
    }
}
