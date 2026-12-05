#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"

/* GAME.BIN: setting up a game from what the select screens chose (D_002F88B0). */

extern u8 D_002F88B0[0x30];
extern DrawObjFull D_00476DD0[8];   /* the players */
extern u32 D_0023BE14;              /* characters in the game */
extern s8 D_0023BB28;
s32 func_001AF500(void);
u16 func_001ADEF0(s32 which);

void func_005BA5A0(void);
void func_005BA5A0(void) {
    Options *opt = &D_00306590;
    GameState *g = &D_0048BF60;
    u8 *sel = D_002F88B0;
    DrawObjFull *o;
    s32 i;

    if (func_001AF500() == 0) {
        g->unk62 = 1;
    }
    o = D_00476DD0;
    g->unkC6 = sel[1];
    opt->unk1A = sel[3];
    for (i = 0; i < sel[4]; i++, o++) {
        o->unkB98 = sel[8 + i];
        o->costume = sel[0xC + i];
        o->unkBB4 = ((s16 *)sel)[8 + i];
        o->isNpc = 0;
    }
    for (i = 0; i < sel[5]; i++, o++) {
        o->unkB98 = sel[0x18 + i];
        o->costume = sel[0x1A + i];
        o->unkBB4 = ((s16 *)sel)[0xE + i];
        o->isNpc = 1;
    }
    D_0023BE14 = sel[4] + sel[5];
    D_0048BF60.unkBF = D_0023BE14;
    g->unkBA = sel[2];
    D_0023BB28 = func_001ADEF0(3) & 3;
}

extern u8 D_00718B40[0x980];
extern u8 D_0023BF78[2];
extern s32 D_00718AC0[2][0x10];

void func_00685470(void) {
    s32 i;
    s32 j;

    memset(D_00718B40, 0, sizeof(D_00718B40));
    memset(D_0023BF78, 0, sizeof(D_0023BF78));
    for (i = 0; i < 2; i++) {
        for (j = 0xF; j >= 0; j--) {
            D_00718AC0[i][j] = 0;
        }
    }
}

typedef struct {
    s16 a;
    s16 b;
} Pair16;

typedef struct {
    u8 unk0[0xE4];
    s32 unkE4[0x20];
    u8 unk164[0xA3C - 0x164];
} Work7194C0;

extern Work7194C0 D_007194C0;
extern Pair16 D_00717B20[0x3E8];
extern s32 D_0023BF74;
extern s32 D_0023BF70;

typedef struct {
    u8 unk0[0xDB0];
    s32 unkDB0;
    s32 unkDB4;
    s32 unkDB8;
    s16 unkDBC;
    s16 unkDBE;
    s8 unkDC0;
    s8 unkDC1;
    s16 unkDC2;
    s8 unkDC4;
    s8 unkDC5;
    s8 unkDC6;
    s8 unkDC7;
    u8 unkDC8[0x10E0 - 0xDC8];
} PlayerDB0;

void func_00685280(void);
void func_00685280(void) {
    s32 i;
    PlayerDB0 *p;
    u32 cnt;
    u32 n;

    memset(&D_007194C0, 0, sizeof(D_007194C0));
    func_00685470();
    for (i = 0x1F; i >= 0; i--) {
        D_007194C0.unkE4[i] = -1;
    }
    for (i = 0; i < 0x3E8; i++) {
        D_00717B20[i].a = -1;
        D_00717B20[i].b = 0;
    }
    cnt = D_0023BE14;
    D_0023BF74 = 0;
    D_0023BF70 = 0;
    for (n = 0; n < cnt; n++) {
        p = &((PlayerDB0 *)D_00476DD0)[n];
        p->unkDB4 = 0;
        p->unkDB8 = 0;
        p->unkDBC = 0;
        p->unkDBE = 0;
        p->unkDC0 = 0;
        p->unkDC1 = 0;
        p->unkDC2 = 0;
        p->unkDC4 = 0;
        p->unkDC5 = 0;
        p->unkDC6 = 0;
        p->unkDC7 = 0;
        p->unkDB0 = 0;
    }
}

/* The same without clearing D_007194C0. */
void func_00685380(void);
void func_00685380(void) {
    s32 i;
    PlayerDB0 *p;
    u32 cnt;
    u32 n;

    func_00685470();
    for (i = 0x1F; i >= 0; i--) {
        D_007194C0.unkE4[i] = -1;
    }
    for (i = 0; i < 0x3E8; i++) {
        D_00717B20[i].a = -1;
        D_00717B20[i].b = 0;
    }
    cnt = D_0023BE14;
    D_0023BF74 = 0;
    D_0023BF70 = 0;
    for (n = 0; n < cnt; n++) {
        p = &((PlayerDB0 *)D_00476DD0)[n];
        p->unkDB4 = 0;
        p->unkDB8 = 0;
        p->unkDBC = 0;
        p->unkDBE = 0;
        p->unkDC0 = 0;
        p->unkDC1 = 0;
        p->unkDC2 = 0;
        p->unkDC4 = 0;
        p->unkDC5 = 0;
        p->unkDC6 = 0;
        p->unkDC7 = 0;
        p->unkDB0 = 0;
    }
}

extern u8 D_0048BE24[0x40];

void func_0064EF00(void) {
    memset(D_0048BE24, 0, sizeof(D_0048BE24));
}

extern u8 D_0048AE20[0x10];
extern u8 D_0048AE30[0x10];
extern u8 D_0048AE70[0x10];
extern u8 D_0048AE50[0x10];

void func_0064EE90(void) {
    memset(D_0048AE20, 0xFF, sizeof(D_0048AE20));
    memset(D_0048AE30, 0, sizeof(D_0048AE30));
    memset(D_0048AE70, 0, sizeof(D_0048AE70));
    memset(D_0048AE50, -1, sizeof(D_0048AE50));
    func_0064EF00();
}

extern u8 D_0048AEA4[];
extern s8 D_0023BD84;
extern s8 D_0023BD85;
void func_005BA390(void);
s32 func_001AF510(void);

void func_005BA6D0(void) {
    func_005BA390();
    func_005BA5A0();
    func_00685280();
    D_0048BF60.unk36 = 1;
    D_0048AEA4[0] = 0xFF;
    D_0023BD84 = 0;
    D_0023BD85 = 0;
    func_0064EE90();
    func_001AF510();
}

void func_001AB970(u16 scenario);
void func_001D6E30(u16 scenario);
void func_001AA600(s32 scenario);
void func_001AA640(void);
void func_001D7720(void);
void func_00688640(void);
void load_asset_with_callback(void);
void func_0034B100(void);
void func_001D7090(void);
s32 func_001B6980(s32 slot);

/* Per-scenario set-up. */
void func_005BA750(void) {
    func_001AB970(D_00306590.unk1A);
    func_001D6E30(D_00306590.unk1A);
    func_001AA600(D_00306590.unk1A);
    func_001AA640();
    func_001D7720();
    func_00688640();
    load_asset_with_callback();
    func_0034B100();
    if (func_001B6980(0x58) == 0) {
        func_001D7090();
    }
}

/* The scenario's enemy placements (em_set/e%03d.emd, or sgl_e%03d.emd offline): records of 0x60
   bytes for this difficulty and this game's variant (0-3), copied into D_0071A030 by room. */

typedef struct {
    u8 unk0[2];
    u8 type;            /* 0x02: 0xFF ends the file */
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[2];
    s32 unk8;
    s32 unkC;
    s32 pos[3];         /* 0x10 */
    u8 room;            /* 0x1C */
    u8 unk1D;
    u8 variant;         /* 0x1E */
    u8 unk1F;
    u8 unk20;
    s8 unk21;
    u8 unk22;
    u8 unk23;
    u8 unk24;
    u8 unk25;
    u8 unk26;
    u8 unk27[10];       /* 0x27 */
    u8 unk31;
    u8 unk32;
    u8 hpIndex;         /* 0x33 */
    u8 unk34[6];        /* 0x34 */
    u8 unk3A;
    u8 unk3B[6];        /* 0x3B */
    u8 unk41;
    u8 unk42;
    u8 unk43;
    u8 unk44;
    u8 unk45[3];        /* 0x45 */
    u8 unk48;
    u8 difficulties;    /* 0x49: a bit per difficulty */
    u8 unk4A;
    u8 unk4B;
    u8 unk4C[0x60 - 0x4C];
} EnemyRec;

typedef struct {
    s8 index;           /* 0x00 */
    u8 unk1;
    u8 type;            /* 0x02 */
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[2];
    s32 unk8;
    s32 unkC;
    f32 pos[3];         /* 0x10 */
    s16 hp;             /* 0x1C */
    s16 hpMax;          /* 0x1E */
    u8 unk20;
    u8 unk21;
    u8 room;            /* 0x22 */
    u8 unk23[3];
    u8 unk26;           /* 0x26 */
    s8 unk27;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 unk2F[10];       /* 0x2F */
    s8 unk39;
    s8 unk3A;
    u8 unk3B;
    s16 unk3C;          /* 0x3C */
    u8 unk3E[2];
    s8 unk40;           /* 0x40 */
    u8 unk41;
    s8 unk42;           /* 0x42 */
    u8 unk43;
    u8 unk44;
    s8 unk45;
    u8 unk46;
    u8 unk47;
    u8 unk48[6];        /* 0x48 */
    u8 unk4E[6];        /* 0x4E */
    u8 unk54;
    u8 unk55;
    u8 unk56;
    u8 unk57[3];        /* 0x57 */
    u8 unk5A;
    u8 unk5B;
    u8 unk5C;
    u8 unk5D;
    u8 unk5E[2];
} EnemySlot;            /* 0x60 */

extern EnemySlot D_0071A030[0x100];
extern u8 D_00386310[0x100];
extern s8 D_007200B0[0x80];         /* each room's first slot */
extern s8 D_00720030[0x80];         /* each room's number of slots */
extern s16 D_006F5EC0[][4][8];      /* hit points by type, difficulty and index */
extern s16 D_006F4F40[][4][8];
extern u8 D_0023AFD0[];
extern char D_0070BFB0[];           /* "data/rom/scene/em_set/sgl_e%03d.emd" */
extern char D_0070BFE0[];           /* "data/rom/scene/em_set/e%03d.emd" */
extern s8 D_0048C01E[];
s32 sprintf(char *buf, const char *fmt, ...);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
s32 is_idle(void);
u8 func_00688C10(void);
void func_0064F690(u8 type, s16 id);
void func_00689DF0(EnemySlot *s);
void func_001B1DE0(void);

#ifdef NON_MATCHING   /* first draft */
void func_00688640(void) {
    char name[0x100];
    s32 *file;
    EnemyRec *r;
    EnemySlot *s;
    s16 i;
    s16 n;
    s8 count;
    u16 room;
    u16 slot8;
    u16 variant;
    u8 diff;
    s16 hp;

    memset(D_0071A030, 0, sizeof(D_0071A030));
    for (i = 0; i < 0x100; i++) {
        D_00386310[i] = 0xFF;
    }
    file = (s32 *)D_00306590.unk4C;
    for (i = 0; i < 0x100; i++) {
        name[i] = 0;
    }
    if (is_idle() == 1) {
        sprintf(name, D_0070BFB0, D_00306590.unk1A);
    } else {
        sprintf(name, D_0070BFE0, D_00306590.unk1A);
    }
    if (gfx_decode_image_dispatch(name, file, 0x10001, 0) == 0) {
        return;
    }
    diff = 1 << D_0048BF60.unkBA;
    r = (EnemyRec *)&file[file[0] / 4];
    for (i = 0; i < 0x80; i++) {
        D_007200B0[i] = 0;
        D_00720030[i] = 0;
    }
    n = 0;
    count = 0;
    room = 0xFF;
    slot8 = func_001ADEF0(0) & 7;
    variant = func_001ADEF0(2) & 3;
    if (is_idle() == 1) {
        variant = D_0048BF60.unkBA & 3;
    }
    for (; r->type != 0xFF; r++) {
        if (r->variant != variant || !(r->difficulties & diff)) {
            continue;
        }
        s = &D_0071A030[n];
        s->index = count;
        s->unk27 = count;
        s->type = r->type;
        s->pos[0] = r->pos[0];
        s->pos[1] = r->pos[1];
        s->pos[2] = r->pos[2];
        s->unk8 = r->unk8;
        s->unkC = r->unkC;
        s->unk3 = r->unk3;
        s->unk4 = r->unk22;
        s->unk5 = r->unk4;
        s->room = r->room;
        s->unk29 = r->unk1F;
        s->unk2A = r->unk20;
        s->unk2B = r->unk5;
        s->unk3A = r->unk21;
        s->unk2D = r->unk23;
        s->unk41 = r->unk24;
        s->unk43 = r->unk25;
        s->unk44 = r->unk26;
        s->unk45 = 0;
        for (i = 0; i < 10; i++) {
            s->unk2F[i] = r->unk27[i];
        }
        hp = 0x7FFF;
        if (r->hpIndex < 8) {
            if (func_00688C10()) {
                hp = D_006F5EC0[s->type][D_0048BF60.unkBA & 3][r->hpIndex];
            } else {
                hp = D_006F4F40[s->type][D_0048BF60.unkBA & 3][r->hpIndex];
            }
            s->hp = hp;
        } else {
            s->hp = 0x7FFF;
        }
        s->hpMax = hp;
        s->unk3C = r->unk44;
        s->unk20 = r->unk3A;
        s->unk26 = r->unk1D;
        s->unk46 = r->unk31;
        s->unk47 = r->unk32;
        s->unk48[0] = r->unk34[0];
        s->unk48[1] = r->unk34[1];
        s->unk48[2] = r->unk34[2];
        s->unk48[3] = r->unk34[3];
        s->unk48[4] = r->unk34[4];
        s->unk48[5] = r->unk34[5];
        s->unk4E[0] = r->unk3B[0];
        s->unk4E[1] = r->unk3B[1];
        s->unk4E[2] = r->unk3B[2];
        s->unk4E[3] = r->unk3B[3];
        s->unk4E[4] = r->unk3B[4];
        s->unk4E[5] = r->unk3B[5];
        s->unk55 = r->unk42;
        s->unk56 = r->unk43;
        s->unk57[0] = r->unk45[0];
        s->unk57[1] = r->unk45[1];
        s->unk57[2] = r->unk45[2];
        if (s->unk57[0] != 0) {
            s->unk57[0] += 0x31;
        }
        if (s->unk57[1] != 0) {
            s->unk57[1] += 0x31;
        }
        if (s->unk57[2] != 0) {
            s->unk57[2] += 0x31;
        }
        s->unk5A = r->unk48;
        s->unk5B = r->difficulties;
        s->unk5C = D_0023AFD0[r->unk4A];
        s->unk5D = r->unk4B;
        if (r->room != room) {
            room = r->room;
            D_007200B0[room] = n;
        }
        s->index = n;
        if (s->unk26 != 0) {
            func_0064F690(2, n);
        }
        n++;
        count++;
        D_00720030[room]++;
        s->unk42 = slot8;
        slot8 = (slot8 + 1) & 7;
        if (s->unk26 != 0) {
            func_00689DF0(s);
        }
    }
    D_0048C01E[0] = n;
    func_001B1DE0();
}
#endif

/* Which loaded enemy model set (2) holds a type, and its index per room. */
/* The scene data (D_0048AC10) as this file reads it: the two set types are at 0xDA0 (D_0048B9B0). */
extern struct { u8 pad[0xDA0]; u16 types[2]; } D_0048AC10;
extern u16 D_0048B7B0[2][0x80];

u16 func_00577730(s8 type, s16 room);
u16 func_00577730(s8 type, s16 room) {
    s8 i;

    for (i = 0; i < 2; i++) {
        if (type == D_0048AC10.types[i]) {
            return D_0048B7B0[i][room];
        }
    }
    return 0xFFFF;
}

extern s8 **D_006FD570[];           /* by scenario: by model index: by unk5D: rooms (-1 ends) */

s8 *func_006A1ED0(EnemySlot *s) {
    u16 m = func_00577730((s8)s->type, s->room);
    s8 **t;
    s8 *list;

    if (m == 0xFFFF) {
        return NULL;
    }
    t = (s8 **)D_006FD570[D_00306590.unk1A][m];
    if (t == NULL) {
        return NULL;
    }
    list = t[s->unk5D];
    if (list == NULL) {
        return NULL;
    }
    if (list[0] < 0) {
        return NULL;
    }
    return list;
}

s8 func_006A1F80(s8 room, s8 *list);
s8 func_006A1F80(s8 room, s8 *list) {
    s8 i;
    s8 r;

    i = 0;
    r = -1;
    for (; list[i] >= 0; i++) {
        if (room == list[i]) {
            r = i;
            break;
        }
    }
    return r;
}
/* The rooms either side of `at` in ring (out[0] before, out[2] after, out[1] o's own 0x22), with
   wrap-around and 0 meaning o's own. */
void func_006A2D30(u8 *o, s8 *ring, s8 at, s8 *out);
void func_006A2D30(u8 *o, s8 *ring, s8 at, s8 *out) {
    s8 i;

    out[1] = o[0x22];
    i = at - 1;
    if (i < 0) {
        for (i = 0; ring[(s8)(s32)i] > 0; i++) {
        }
    }
    if ((out[0] = ring[(s8)(s32)i]) <= 0) {
        if (out[0] == 0) {
            out[0] = out[1];
        } else {
            out[0] = ring[(s8)(s32)i - 1];
        }
    }
    if ((out[2] = ring[at + 1]) <= 0) {
        if (out[2] == 0) {
            out[2] = out[1];
        } else {
            out[2] = ring[0];
        }
    }
}



void func_00689DF0(EnemySlot *s) {
    s8 *list;
    s8 r = -1;

    if ((list = func_006A1ED0(s)) != NULL) {
        r = func_006A1F80(s->room, list);
        if (r < 0) {
            r = -1;
        }
    }
    s->unk40 = r;
}

/* The room's items, then (offline, with the start option's bit 0) the ones left alone get
   unk24 = 1. */
#include "item.h"
void func_00561640(void);
void func_00561970(u16 room);
void func_00561B60(u16 room);
void func_00561CE0(u16 room);
void func_00562100(void);
s32 func_00583EA0(u8 i, s32 mask);
s32 is_idle(void);

void func_00561870(void) {
    u16 room = D_00306590.unk1A;
    s32 i;
    ItemSlot *e;

    func_00561640();
    if (is_idle() == 1) {
        func_00561B60(room);
    } else {
        func_00561970(room);
    }
    func_00561CE0(room);
    if (is_idle() == 1 && (D_0048BF60.unkC6 & 1)) {
        for (i = 0, e = D_003967D0; i < 0x100; i++, e++) {
            if (e->active != 0 && e->unk6 != 0x20 && func_00583EA0(i, 1) != 0
                && func_00583EA0(i, 0x6000) != 0 && e->unk24 <= 0) {
                e->unk24 = 1;
            }
        }
    }
    func_00562100();
}

/* Ten message strings (D_006D5F20's ids) copied out, at most 38 characters each. */
extern u16 D_006D5F20[10];
extern char *D_0070E280[10];
extern char D_0070E2B0[10][0x28];
char *func_001C0020(s32 id);
u32 strlen(const char *s);

void func_00574B40(void) {
    s32 n;
    s32 i;
    char *src;
    s32 j;
    char *dst;

    for (i = 0; i < 10; i++) {
        src = func_001C0020(D_006D5F20[i]);
        n = strlen(src);
        if (n >= 0x27) {
            n = 0x26;
        }
        dst = D_0070E2B0[i];
        D_0070E280[i] = dst;
        for (j = 0; j < n; j++) {
            *dst++ = *src++;
        }
        *dst = 0;
    }
}

void func_00574C40(s32 msg, u16 color, s32 mode);
void func_00574E70(u16 color);

/* func_00574C40 in mode 0. */
void func_00574C00(s32 msg, u16 color);
void func_00574C00(s32 msg, u16 color) {
    func_00574C40(msg, color, 0);
}

/* func_00574C40 in mode 0, then func_00574E70. */
void func_00574C10(s32 msg, u16 color);
void func_00574C10(s32 msg, u16 color) {
    func_00574C40(msg, color, 0);
    func_00574E70(color);
}

void func_001B3720(s32 a, s32 x, s32 y, u16 color, s32 size, u8 *text);

/* Draws the first one or two of n text lines at x, y (the second 0x16 lower) in color. */
void func_00574D30(u8 **lines, s16 color, u8 n, s32 x, s32 y);
void func_00574D30(u8 **lines, s16 color, u8 n, s32 x, s32 y) {
    if (n--) {
        func_001B3720(0, x, y, color, 0x18, lines[0]);
        if (n) {
            func_001B3720(0, x, y + 0x16, color, 0x18, lines[1]);
        }
    }
}

/* A job as func_00574ED0 sees it. */
typedef struct {
    u8 unk0[4];
    s8 result;          /* 0x04 */
    u8 unk5[0xC - 0x5];
    s16 side;           /* 0x0C */
    u8 unkE[2];
    s16 timer;          /* 0x10 */
} SideJob;

void func_00575030(SideJob *j);
void func_0058A880(s32 a, SideJob *j, void (*fn)(SideJob *j));

/* Shows side's message lines (D_0070E280: both marked 0x37) for 15 frames, run by func_00575030. */
void func_00574ED0(SideJob *j, s8 side);
void func_00574ED0(SideJob *j, s8 side) {
    j->side = side;
    j->timer = 0xF;
    D_0070E280[side][2] = 0x37;
    D_0070E280[side ^ 1][2] = 0x37;
    func_0058A880(0, j, func_00575030);
}

extern s32 D_003063E0[];        /* buttons pressed */
extern s32 D_00387650[];        /* (the job hooks: hook 0's first word) */
void DemoCameraRequest(s32 id, s32 bank);

/* The yes/no choice of job j: after its timer, up and down (or the 0x10 button) pick a side,
   with a sound; the 0x20 button takes it (yes for side 0, else no). Returns the result. */
s8 func_00574F30(SideJob *j, s8 yes, s8 no);
s8 func_00574F30(SideJob *j, s8 yes, s8 no) {
    u8 old;

    if (j->timer != 0) {
        j->timer--;
        return j->result;
    }
    old = j->side;
    if (*(s32 *)D_0048BF60.unkC0 & 0x20) {
        if (j->side == 0) {
            j->result = yes;
        } else {
            j->result = no;
        }
        DemoCameraRequest(0xC, 0);
    } else {
        if (*(s32 *)D_0048BF60.unkC0 & 0x10) {
            j->side = 1;
        } else if (D_003063E0[0] & 8) {
            j->side = 1;
        } else if (D_003063E0[0] & 4) {
            j->side = 0;
        }
        if (j->side != old) {
            DemoCameraRequest(0xB, 0);
        }
    }
    D_00387650[0] = 1;
    func_0058A880(0, j, func_00575030);
    return j->result;
}


/* The room's doors (door%03d.dat). */
typedef struct {
    u8 *buf;            /* 0x00 */
    u8 *unk4;           /* 0x04 */
    u8 *unk8;           /* 0x08: the file's body (after a 0x10 header) */
    s32 unkC;           /* 0x0C */
    s32 unk10;
    s32 size;           /* 0x14 */
    u8 *end;            /* 0x18: 0x80 bytes cleared after the file */
} DoorData;

extern DoorData D_00720990;
extern char D_0070DA80[];   /* "data\rom\scene\item_msg\door%03d.dat" */
extern char D_0070DAA8[];   /* "door%03d.dat" */
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
s32 func_001A96E0(const char *name, void *buf);

void func_006AB120(void);
#ifdef NON_MATCHING   /* the d->buf load is scheduled before the branch join */
void func_006AB120(void) {
    char name[0x100];
    DoorData *d;
    u8 *buf;

    if (D_00306590.door == NULL) {
        return;
    }
    memset(D_00306590.door, 0, 0x4000);
    memset(&D_00720990, 0, sizeof(D_00720990));
    D_00720990.buf = D_00306590.door;
    d = &D_00720990;
    if (D_00306590.unk17 == 0) {
        sprintf(name, D_0070DA80, D_00306590.unk1A);
        d->size = gfx_decode_image_dispatch(name, D_00720990.buf, 1, 0);
    } else {
        sprintf(name, D_0070DAA8, D_00306590.unk1A);
        d->size = func_001A96E0(name, D_00720990.buf);
    }
    buf = d->buf;
    d->unk4 = ((u8 **)buf)[0];
    d->unkC = ((s32 *)buf)[1];
    d->unk8 = buf + 0x10;
    d->unk4 = (u8 *)((u32)d->unk4 + (u32)d->unk8);
    d->end = d->buf + d->size;
    memset(d->end, 0, 0x80);
}
#endif

extern u32 D_0048BBC0[];
void func_0064F710(u8 type, s32 id);

/* Script op: enemy group args[0] back (its bit in D_0048BBC0 cleared; the marks of its enemies
   gone). */
s32 func_006623C0(u32 *args) {
    EnemySlot *s = D_0071A030;
    u32 n = args[0];
    s32 i;

    D_0048BBC0[n >> 5] &= ~(1 << (n & 0x1F));
    for (i = 0; i < 0x100; i++, s++) {
        if (s->unk26 != 0 && s->unk4 == n) {
            func_0064F710(2, i);
        }
    }
    return 0;
}

void func_0064F390(u8 i, s8 v);

/* The enemy of group (its number sub in it): unk2E = v, told on. */
void func_00578AA0(u8 group, u8 sub, s8 v);
void func_00578AA0(u8 group, u8 sub, s8 v) {
    s16 i;
    EnemySlot *s = D_0071A030;

    for (i = 0; i < D_0048BF60.unkBE; i++, s++) {
        if (s->unk4 == group && s->unk2D == sub) {
            s->unk2E = v;
            func_0064F390(i, v);
            return;
        }
    }
}

extern s16 D_006FD620[];        /* per enemy type */

s8 func_005CD380(f32 *pos, s8 a, s8 b, s8 c);
s8 func_005CD130(f32 *pos, s8 a, s8 b, s8 c, s8 d);
void func_005773B0(EnemyRec *e, f32 *pos, s32 a, s32 b, s8 c);

/* What func_006A2240 fills in. */
typedef struct {
    u8 unk0[0x10];
    s16 unk10;          /* 0x10 */
    s16 unk12;          /* 0x12: a countdown */
    u8 unk14[2];
    s16 unk16;          /* 0x16 */
    u8 unk18;           /* 0x18 */
} EnemyPlace;

/* Sets t's countdown (unk12) to ten times the slot's unk3C, or 150 when that is not positive. */
void func_006A2010(EnemySlot *e, EnemyPlace *t) {
    s16 n = e->unk3C * 10;

    t->unk12 = n;
    if (n <= 0) {
        t->unk12 = 150;
    }
}

/* The slot's type's entry in D_006FD620. */
s16 func_006A2040(EnemySlot *e) {
    return D_006FD620[e->type];
}

/* Whether the slot's unk44 is 1. */
s8 func_006A2080(EnemySlot *e) {
    s8 r = 0;

    if (e->unk44 == 1) {
        r = 1;
    }
    return r;
}

/* Places t from record e: its unk10 and unk16 from the record's position and v (func_005CD380,
   func_005CD130), its countdown, then func_005773B0. */
void func_006A2240(EnemyRec *e, EnemyPlace *t, s32 a, s32 b, s8 *v, s32 c) {
    f32 pos[3];

    pos[0] = e->pos[0];
    pos[1] = e->pos[1];
    pos[2] = e->pos[2];
    t->unk10 = func_005CD380(pos, v[1], v[2], v[0]);
    t->unk16 = func_005CD130(pos, v[1], v[2], v[0], (s8)t->unk10);
    func_006A2010((EnemySlot *)e, t);
    func_005773B0(e, pos, a, b, (s8)c);
    t->unk18 = 0;
}

void func_006A2870(void);
extern s8 D_0048BF88[];

/* Sets t's unk18 from record e: 8 when its unk2E is 0; 0x14 or 0x15 (by func_006A2080) with bit
   0 of unk45, 0x16 with bit 1; otherwise 10 when D_0048BF88 is set, after func_006A2870. */
s32 func_006A2330(EnemyRec *e, EnemyPlace *t) {
    if (e->unk27[7] == 0) {
        t->unk18 = 8;
    } else if (e->unk45[0] & 1) {
        if (func_006A2080((EnemySlot *)e)) {
            t->unk18 = 0x14;
        } else {
            t->unk18 = 0x15;
        }
    } else if (e->unk45[0] & 2) {
        t->unk18 = 0x16;
    } else {
        func_006A2870();
        if (D_0048BF88[0] != 0) {
            t->unk18 = 10;
        }
    }
    return 0;
}

/* Draws the two lines D_0070E280[0] and [1] at (0x188, 0x198) and (0x1D0, 0x198) in color. */
#ifdef NON_MATCHING   /* the original masks color on entry (1 off): it matches when func_001B3720 takes an s32 color, which breaks func_00574D30 */
void func_00574E70(u16 color) {
    func_001B3720(0, 0x188, 0x198, color, 0x18, (u8 *)D_0070E280[0]);
    func_001B3720(0, 0x1D0, 0x198, color, 0x18, (u8 *)D_0070E280[1]);
}
#endif

/* Steps e's unk40 through list; back to 0 at a negative entry. */
void func_006A1FE0(EnemyRec *e, s8 *list) {
    e->unk3B[5]++;
    if (list[e->unk3B[5]] < 0) {
        e->unk3B[5] = 0;
    }
}

typedef struct {
    s16 x0, y0, x1, y1;
    u32 color;
} SpriteBox;

void net_flps0004(SpriteBox *b);

/* Draws a box in color round w by h cells of 24 at x, y. */
void func_005750B0(s16 x, s16 y, s16 w, s16 h, u32 color) {
    SpriteBox b;

    b.x0 = x - 3;
    b.y0 = y - 1;
    b.x1 = x + w * 24 + 5;
    b.y1 = y + h * 24 + 3;
    b.color = color;
    net_flps0004(&b);
}

/* Whether record e has bit 0 of unk45, unk44 at 1 and its set's timer off (0xFF). */
s8 func_006A20A0(EnemyRec *e) {
    s8 r = 0;

    if ((e->unk45[0] & 1) && e->unk44 == 1 && D_00386310[e->unk0[0]] == 0xFF) {
        r = 1;
    }
    return r;
}
