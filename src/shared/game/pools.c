// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"

/* GAME.BIN: the game's object pools. Most are an array of objects, a table of pointers to them and
   three counters (in use, free, and a third) that start empty. */

extern u8 D_00476DD0[0x8700];

void func_00638BE0(void) {
    memset(D_00476DD0, 0, sizeof(D_00476DD0));
}

typedef struct {
    u8 unk0[3];
    u8 id;
    u8 unk4[0x1170 - 4];
} Obj1170;

extern Obj1170 D_003E8230[10];
extern Obj1170 *D_00386BA0[10];
extern s16 D_0023BDFC;
extern s32 D_0023BE00;
extern s32 D_0023BE04;
extern s32 D_0023BDF8;

void func_00651040(void) {
    u8 i;
    Obj1170 *p;

    memset(D_003E8230, 0, sizeof(D_003E8230));
    D_0023BE00 = 0;
    D_0023BDFC = 10;
    D_0023BE04 = 0;
    for (i = 0; i < 10; i++) {
        p = &D_003E8230[i];
        D_00386BA0[i] = p;
        p->id = i;
    }
    memset(&D_0023BDF8, 0, 4);
}

typedef struct { u8 unk0[0xD90]; } ObjD90;
extern ObjD90 D_003FFCA0[0x32];
extern ObjD90 *D_00386AD0[0x32];
extern s16 D_0023BDEC;
extern s32 D_0023BDF0;
extern s32 D_0023BDF4;

void func_00687E90(void) {
    u8 i;

    memset(D_003FFCA0, 0, sizeof(D_003FFCA0));
    D_0023BDF0 = 0;
    D_0023BDEC = 0x32;
    D_0023BDF4 = 0;
    for (i = 0; i < 0x32; i++) {
        D_00386AD0[i] = &D_003FFCA0[i];
    }
}

typedef struct { u8 unk0[0x250]; } Obj250;
extern Obj250 D_003C51B0[0x40];
extern Obj250 *D_00386950[0x40];
extern s16 D_0023BDB0;
extern s32 D_0023BDB4;
extern s32 D_0023BDB8;

void func_00560880(void) {
    s32 i;

    memset(D_003C51B0, 0, sizeof(D_003C51B0));
    D_0023BDB4 = 0;
    D_0023BDB0 = 0x40;
    D_0023BDB8 = 0;
    for (i = 0x3F; i >= 0; i--) {
        D_00386950[i] = &D_003C51B0[i];
    }
}

typedef struct { u8 unk0[0x1F0]; } Obj1F0;
extern Obj1F0 D_003BD5B0[0x40];
extern Obj1F0 *D_00386850[0x40];
extern s16 D_0023BDA4;
extern s32 D_0023BDA8;
extern s32 D_0023BDAC;

void func_00551DB0(void) {
    u8 i;

    memset(D_003BD5B0, 0, sizeof(D_003BD5B0));
    D_0023BDA8 = 0;
    D_0023BDA4 = 0x40;
    D_0023BDAC = 0;
    for (i = 0; i < 0x40; i++) {
        D_00386850[i] = &D_003BD5B0[i];
    }
}

typedef struct { u8 unk0[0x40]; } Obj40;
extern Obj40 D_003B8490[0x40];
extern Obj40 *D_00386750[0x40];
extern s16 D_0023BD98;
extern s32 D_0023BD9C;
extern s32 D_0023BDA0;
extern s16 D_0023BE08;

void func_005A9740(void) {
    u8 i;

    memset(D_003B8490, 0, sizeof(D_003B8490));
    D_0023BD9C = 0;
    D_0023BD98 = 0x40;
    D_0023BDA0 = 0;
    for (i = 0; i < 0x40; i++) {
        D_00386750[i] = &D_003B8490[i];
    }
    D_0023BE08 = 0;
}

/* A sound definition (0x20 bytes): which entry of its bank table, and more. */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2[0xC - 0x2];
    u8 unkC;
    u8 unkD;
    u8 bank;            /* 0x0E: its entry in the bank table (8 bytes each) */
    u8 unkF[0x13 - 0xF];
    u8 unk13;           /* 0x13: (table 0) the id it plays as */
    u8 unk14[0x20 - 0x14];
} SndDef;

typedef struct {
    u8 unk0[8];
} SndBank;

/* A playing sound (0x40 bytes, pool D_003B8490). */
typedef struct {
    void *prev;
    void *next;
    void *owner;        /* 0x08 */
    u8 on;              /* 0x0C */
    u8 id;              /* 0x0D */
    u8 unkE;
    u8 unkF;
    SndBank *bank;      /* 0x10 */
    SndDef *def;        /* 0x14 */
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    u8 unk1B[0x28 - 0x1B];
    u8 unk28;
    u8 unk29;
    u8 table;           /* 0x2A */
    u8 unk2B;
    void *unk2C;        /* 0x2C: the owner's unk28 */
    u8 unk30[0x40 - 0x30];
} SndSlot;

typedef struct {
    u8 unk0[0x28];
    void *unk28;
} SndOwner;

extern SndDef D_006E7C90[];
extern SndBank D_006EBFA0[];
extern SndDef D_006E0750[];
extern SndBank D_006E2090[];
extern SndDef D_006D6010[];
extern SndBank D_006D6120[];

SndSlot *func_005A97C0(s32 last);

/* Starts sound id of table (0, 1 or 2) for owner. */
void func_005A9960(SndOwner *owner, s32 id, u8 table);
void func_005A9960(SndOwner *owner, s32 id, u8 table) {
    SndSlot *s;
    SndDef *d;

    if ((s = func_005A97C0(1)) != NULL) {
        if (owner->unk28 != NULL) {
            s->unk2C = owner->unk28;
        } else {
            s->unk2C = NULL;
        }
        s->owner = owner;
        switch (table) {
        case 0:
            d = &D_006E7C90[id];
            s->bank = &D_006EBFA0[d->bank];
            s->id = d->unk13;
            break;
        case 1:
            d = &D_006E0750[id];
            s->bank = &D_006E2090[d->bank];
            s->id = id;
            break;
        case 2:
            d = &D_006D6010[id];
            s->bank = &D_006D6120[d->bank];
            s->id = id;
            break;
        }
        s->on = 1;
        s->def = d;
        s->unkE = d->unk0;
        s->unkF = d->unk1;
        s->unk19 = d->unkC;
        s->unk1A = d->unkD;
        s->table = table;
        s->unk2B = 0;
        s->unk28 = 0;
        s->unk29 = 0;
    }
}

typedef struct { u8 unk0[0xC4]; } ObjC4;
extern ObjC4 D_003B2290[0x80];
extern ObjC4 *D_00386410[0x80];
extern s16 D_0023BD88;
extern s32 D_0023BD8C;
extern s32 D_0023BD90;

void func_00590B60(void) {
    u8 i;

    memset(D_003B2290, 0, sizeof(D_003B2290));
    D_0023BD8C = 0;
    D_0023BD88 = 0x80;
    D_0023BD90 = 0;
    for (i = 0; i < 0x80; i++) {
        D_00386410[i] = &D_003B2290[i];
    }
}

/* A pooled object (D_003B2290) as func_00551950 sees it. */
typedef struct ObjC4View {
    u8 unk0[0x28];
    struct ObjC4View *next;     /* 0x28 */
    u8 unk2C[4];
    u8 kind;                    /* 0x30 */
    u8 unk31[0x40 - 0x31];
    s32 id;                     /* 0x40 */
} ObjC4View;

/* The object in use (list D_0023BD90) of kind 1 with id; NULL when none. */
ObjC4View *func_00551950(u8 id);
ObjC4View *func_00551950(u8 id) {
    ObjC4View *p;

    if (D_0023BD88 == 0x80) {
        return NULL;
    }
    p = (ObjC4View *)D_0023BD90;
    while (p != NULL) {
        if (p->kind == 1) {
            if (p->id == id) {
                return p;
            }
            p = p->next;
        } else {
            p = p->next;
        }
    }
    return NULL;
}

typedef struct { s32 w[16]; } Blk40;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3[0x1C - 3];
    u8 unk1C;
    u8 unk1D[0x880 - 0x1D];
    s32 unk880;
    s32 unk884;
    s32 unk888;
    u8 unk88C[0x894 - 0x88C];
    s32 unk894;
    u8 unk898[0x920 - 0x898];
    s32 unk920[0x80];
    Blk40 unkB20[0x80];
    u8 unk2B20[0x2C70 - 0x2B20];
    s32 unk2C70[4];
    s32 unk2C80[0x80];
    u8 unk2E80[0x4730 - 0x2E80];
    u8 unk4730[0x10][0x60];
    Blk40 unk4D30[0x80];
    u8 unk6D30[5];
    u8 unk6D35[8];
    u8 unk6D3D[3];
} Work470090;

extern Work470090 D_00470090;
extern s32 D_0048BE14[4];
extern s16 D_0048AEAA[];
void func_0058E400(void);

void func_005A74C0(void);
void func_005A74C0(void) {
    Work470090 *w;
    s32 i;

    D_00470090.unk1C = 0;
    D_00470090.unk0 = 1;
    D_00470090.unk1 = 1;
    w = &D_00470090;
    D_00470090.unk2 = 4;
    for (i = 0; i < 8; i++) {
        w->unk6D35[i] = 0;
    }
    w->unk894 = -1;
    w->unk888 = 0;
    w->unk884 = 0;
    w->unk880 = 0;
    for (i = 0; i < 4; i++) {
        w->unk2C70[i] = 0;
    }
    for (i = 0; i < 0x80; i++) {
        w->unk2C80[i] = 0;
        w->unkB20[i] = w->unk4D30[i];
        w->unk920[i] = -1;
    }
    for (i = 0; i < 0x10; i++) {
        memset(D_00470090.unk4730[i], 0, 0x60);
    }
    D_0048BE14[0] = 0;
    D_0048BE14[1] = 0;
    D_0048BE14[2] = 0;
    D_0048BE14[3] = 0;
    D_0048AEAA[0] = 0;
    D_0048BF60.unk3A = 0;
    func_0058E400();
}

extern u8 D_00720BE0[0x3444];
extern u8 D_00720BF0[];
extern u8 D_00723D28[];
extern u8 D_00720890[];
extern u8 D_00720910[];
extern u8 D_00720790[];
extern u8 *D_0023BFBC;
extern u8 *D_0023BFB8;

void func_006AC300(void) {
    memset(D_00720BE0, 0, sizeof(D_00720BE0));
    D_00720890[0] = 0;
    D_0048BF60.unk63 = 1;
    D_0048BF60.unkBC = 1;
    D_0023BFBC = D_00720BF0;
    D_0023BFB8 = D_00723D28;
    D_00720910[0] = 0;
    D_00720790[0] = 0;
}

#include "effect.h"

extern Obj250L D_003CE5B0[0xA8];
extern Obj250L D_003E67E0;
extern Obj250L *D_0023BDC8;     /* first */
extern Obj250L *D_0023BDC4;     /* last */
extern s16 D_0023BDC0;
extern s16 D_0023BDBC;
extern s16 D_0023BDCC[2];         /* objects in each list */
extern Obj250L *D_0023BDD0[2];     /* last */
extern Obj250L *D_0023BDD8[2];     /* first */
void func_006201F0(u8 list);

void func_006200C0(void) {
    s32 i;
    Obj250L *p;
    u8 *q;

    D_0023BDC8 = D_003CE5B0;
    D_0023BDC4 = &D_003E67E0;
    for (i = 0; i < 0xA8; i++) {
        p = &D_003CE5B0[i];
        memset(p, 0, sizeof(Obj250L));
        if (i + 1 != 0xA8) {
            p->prev = &D_003CE5B0[i + 1];
        }
    }
    for (i = 1; i >= 0; i--) {
        D_0023BDD8[i] = NULL;
        D_0023BDD0[i] = NULL;
        D_0023BDCC[i] = 0;
    }
    D_0023BDC0 = 0xA8;
    func_006201F0(0);
    func_006201F0(1);
    q = D_00306590.unk84;
    D_0023BDBC = 0x100;
    for (i = 0; i < 0xA8; i++) {
        *q = 0;
        q += 0x70;
    }
}

typedef struct Obj110 {
    u8 active;
    u8 unk1[2];
    u8 unk3;
    s8 unk4;
    u8 unk5[0x1C - 5];
    void (*fn)(struct Obj110 *p);
    u8 unk20[0x110 - 0x20];
} Obj110;

typedef struct {
    s32 unk0;
    Obj110 *unk4;
    s32 unk8;
} Unk387650;

extern Unk387650 D_00387650[2];
extern Obj110 D_00387670[3][10];
void func_0058A8B0(s32 i);
void func_0058A910(void);
void func_001AECB0(void (*fn)(void));   /* font.c: drops a per-frame callback */
void func_00575030(void);
void func_00589FB0(void);

void func_0058A910(void) {
    func_001AECB0(func_00575030);
    func_001AECB0(func_00589FB0);
    memset(D_00387650, 0, sizeof(D_00387650));
}

void func_00588A80(void) {
    Obj110 *p;
    Unk387650 *q;
    s32 i;
    s32 j;
    u8 t;

    p = D_00387670[0];
    if (D_0048BF60.state == 4) {
        q = D_00387650;
        for (i = 0; i < 2; i++) {
            if (q->unk4 != NULL && q->unk8 != 0) {
                if (q->unk4->active == 0 || q->unk4->unk3 == 0) {
                    func_0058A8B0(i);
                }
            } else {
                func_0058A8B0(i);
            }
        }
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 10; j++, p++) {
                if (p->active == 0 || p->unk3 == 0) {
                    memset(p, 0, sizeof(Obj110));
                } else {
                    t = p->unk3;
                    p->unk3 = p->unk4;
                    p->unk4 = t;
                    p->fn(p);
                }
            }
        }
    } else {
        p = D_00387670[1];
        for (i = 1; i < 3; i++) {
            for (j = 0; j < 10; j++, p++) {
                if (p->active != 0 && p->fn != NULL && p->unk3 != 0) {
                    t = p->unk3;
                    p->unk3 = p->unk4;
                    p->unk4 = t;
                    p->fn(p);
                }
            }
        }
        func_0058A910();
        memset(D_00387670, 0, sizeof(D_00387670));
    }
}

/* The tasks: 0x20 objects of 0xC0 bytes (D_003E6A30) with a free stack, in a list from
   D_0023BDE8 (run by func_005437C0) to D_0023BDE4. */
typedef struct Task {
    s8 active;          /* 0x00 */
    u8 unk1;
    u8 kind;            /* 0x02 */
    u8 unk3[3];
    u8 index;           /* 0x06: in D_003E6A30 */
    u8 unk7[0x14 - 7];
    void (*update)(struct Task *t); /* 0x14 */
    s32 unk18;          /* 0x18 */
    struct Task *next;  /* 0x1C */
    struct Task *prev;  /* 0x20 */
    u8 unk24[4];
    void *owner;        /* 0x28 */
    u8 unk2C[0xC0 - 0x2C];
} Task;

typedef Task ObjC0;
extern ObjC0 D_003E6A30[0x20];
extern ObjC0 *D_00386A50[0x20];
extern s16 D_0023BDE0;          /* how many are free */
extern Task *D_0023BDE4;        /* the list's last */
extern Task *D_0023BDE8;        /* its first */

void func_00543580(void) {
    u8 i;

    memset(D_003E6A30, 0, sizeof(D_003E6A30));
    D_0023BDE4 = 0;
    D_0023BDE0 = 0x20;
    D_0023BDE8 = 0;
    for (i = 0; i < 0x20; i++) {
        D_00386A50[i] = &D_003E6A30[i];
    }
}

/* A cleared task, put first in the list (last when last != 0); NULL when none is free. */
Task *func_00543600(s32 last) {
    Task *t;

    if (D_0023BDE0 == 0) {
        return NULL;
    }
    D_0023BDE0--;
    t = D_00386A50[D_0023BDE0];
    memset(t, 0, sizeof(Task));
    t->index = (u32)((u8 *)t - (u8 *)D_003E6A30) / sizeof(Task);
    if (D_0023BDE8 == NULL) {
        D_0023BDE4 = t;
        D_0023BDE8 = t;
        t->prev = NULL;
        t->next = NULL;
    } else if (last == 0) {
        t->next = D_0023BDE8;
        t->prev = NULL;
        D_0023BDE8->prev = t;
        D_0023BDE8 = t;
    } else {
        t->next = NULL;
        t->prev = D_0023BDE4;
        D_0023BDE4->next = t;
        D_0023BDE4 = t;
    }
    return t;
}

/* Frees task t (takes it out of the list). */
s32 func_005436F0(void *p) {
    Task *t = p;

    if (D_0023BDE0 == 0x20) {
        return 0;
    }
    t->active = 0;
    D_00386A50[D_0023BDE0] = t;
    D_0023BDE0++;
    if (D_0023BDE8 == t) {
        if (t->next == NULL) {
            D_0023BDE4 = NULL;
            D_0023BDE8 = NULL;
        } else {
            t->next->prev = NULL;
            D_0023BDE8 = t->next;
        }
        return 1;
    }
    if (D_0023BDE4 == t) {
        if (t->prev == NULL) {
            D_0023BDE4 = NULL;
            D_0023BDE8 = NULL;
        } else {
            t->prev->next = NULL;
            D_0023BDE4 = t->prev;
        }
        return 1;
    }
    t->prev->next = t->next;
    t->next->prev = t->prev;
    return 1;
}

/* A task of kind 5 running fn for owner. */
void *func_00543800(void *owner, void *fn) {
    Task *t = func_00543600(1);

    if (t == NULL) {
        return NULL;
    }
    t->active = 1;
    t->kind = 5;
    t->update = fn;
    t->unk18 = 0;
    t->owner = owner;
    return t;
}

extern u8 D_003939E0[0x7C0];

void func_00543C80(void) {
    memset(D_003939E0, 0, sizeof(D_003939E0));
}

typedef struct {
    u8 unk0[0x14];
    s32 unk14;
    u8 unk18[0x40 - 0x18];
} Obj40b;

extern Obj40b D_00394F20[0x20];    /* the route nodes (navnodes.c) */
extern s32 D_0023BED8;

void func_00601F60(void) {
    s8 i;

    memset(D_00394F20, 0, sizeof(D_00394F20));
    for (i = 0; i < 0x20; i++) {
        memset(&D_00394F20[i].unk14, -1, 4);
    }
    D_0023BED8 = 0;
}

/* The room's sound sources and ambient sounds (from the room data) and its reverb. */
typedef struct {
    u8 unk0;            /* 0x00 */
    u8 used;            /* 0x01 */
    s16 unk2;           /* 0x02 */
    u8 data[0x60];      /* 0x04 */
    u8 unk64[4];
} SoundSrc;             /* 0x68 */

typedef struct {
    u8 used;            /* 0x00 */
    u8 unk1;            /* 0x01 */
    s16 unk2;           /* 0x02 */
    s16 unk4;           /* 0x04 */
    u8 unk6[2];
    f32 pos[3];         /* 0x08 */
    u8 unk14[8];
} RoomAmbient;          /* 0x1C */

typedef struct {
    SoundSrc src[32];       /* 0x000 */
    RoomAmbient amb[4];     /* 0xD00 */
    s16 unkD70;             /* 0xD70 */
    s8 unkD72;              /* 0xD72 */
    u8 reverbDelay;         /* 0xD73 */
    s32 unkD74;             /* 0xD74: reverb depth (or-ed in) */
    u8 reverbFeedback;      /* 0xD78 */
    u8 unkD79[0xD80 - 0xD79];
} Work3941A0;

extern Work3941A0 D_003941A0;
extern s8 D_0023BE4C;
extern s8 D_0023BE48;

void func_00340410(f32 *out, const f32 *a, const f32 *b);
f32 flvecInnerProduct(const f32 *a, const f32 *b);
s32 func_00340630(const f32 *a, const f32 *b, const f32 *p, f32 *out);

typedef struct {
    f32 v[3];
} AreaVec;

/* Whether p is in front of the plane through q with normal n. */
s32 func_00543F00(f32 *p, f32 *q, f32 *n) {
    f32 w[4];

    func_00340410(w, p, q);
    return flvecInnerProduct(w, n) > 0.0f;
}

/* One face (corners a, b, c of area z's box) of func_00543F60's test. */
#define AREA_FACE(k, a, b, c)                                                               \
    t[0][0] = box[a][0];                                                                    \
    t[0][1] = box[a][1];                                                                    \
    t[0][2] = box[a][2];                                                                    \
    t[1][0] = box[b][0];                                                                    \
    t[1][1] = box[b][1];                                                                    \
    t[1][2] = box[b][2];                                                                    \
    t[2][0] = box[c][0];                                                                    \
    t[2][1] = box[c][1];                                                                    \
    t[2][2] = box[c][2];                                                                    \
    if (func_00340630(t[0], t[1], t[2], n[k]) == 0) {                                       \
        return 0;                                                                           \
    }                                                                                       \
    q[k] = *(AreaVec *)t[0];                                                                \
    pt = *(AreaVec *)p;                                                                     \
    pt.v[1] += 10.0f

/* Whether p (10 up) is inside area z's box (eight corners, s32 x y z). */
s32 func_00543F60(f32 *p, SoundSrc *z);
#ifdef NON_MATCHING   /* registers (the original indexes the box from z itself) */
s32 func_00543F60(f32 *p, SoundSrc *z) {
    AreaVec pt;
    f32 n[6][3];
    AreaVec q[6];
    f32 t[3][3];
    s32 (*box)[3];

    if (p == NULL || z == NULL) {
        return 0;
    }
    box = (s32 (*)[3])z->data;
    AREA_FACE(0, 0, 3, 1);
    if (func_00543F00(pt.v, q[0].v, n[0])) {
        return 0;
    }
    AREA_FACE(1, 0, 1, 4);
    if (func_00543F00(pt.v, q[1].v, n[1])) {
        return 0;
    }
    AREA_FACE(2, 0, 4, 3);
    if (func_00543F00(pt.v, q[2].v, n[2])) {
        return 0;
    }
    AREA_FACE(3, 6, 7, 5);
    if (func_00543F00(pt.v, q[3].v, n[3])) {
        return 0;
    }
    AREA_FACE(4, 6, 2, 7);
    if (func_00543F00(pt.v, q[4].v, n[4])) {
        return 0;
    }
    AREA_FACE(5, 6, 5, 2);
    return func_00543F00(pt.v, q[5].v, n[5]) == 0;
}
#endif

/* The id of the sound area at p: the one of highest unk0 of the areas (flag 1) it is in, else
   the room's (0xD70). */
u16 func_005445D0(f32 *p) {
    s8 i;
    s8 sel = -1;
    s32 best = 0;
    SoundSrc *z;

    if (p == NULL) {
        return D_003941A0.unkD70;
    }
    for (i = 0, z = D_003941A0.src; i < 0x20; i++, z++) {
        if (z->unk0 != 0 && (z->used & 1) && func_00543F60(p, z) == 1 && best < z->unk0) {
            best = z->unk0;
            sel = i;
        }
    }
    if (sel < 0) {
        return D_003941A0.unkD70;
    }
    return D_003941A0.src[sel].unk2;
}

void func_00543D00(void) {
    memset(&D_003941A0, 0, sizeof(D_003941A0));
    D_0023BE4C = 0;
    D_003941A0.unkD74 = 0x80000000;
    D_0023BE48 = 0;
}

typedef struct {
    s32 unk0;
    u8 data[0x60];      /* 0x04 */
    s32 unk64;          /* 0x64 */
} SoundSrcDef;

typedef struct {
    s32 used;           /* 0x00 */
    s32 unk4;           /* 0x04 */
    f32 pos[3];         /* 0x08 */
    s32 unk14;          /* 0x14 */
    s32 unk18;          /* 0x18 */
} RoomAmbientDef;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 reverbDepth;    /* 0x08 */
    s32 reverbDelay;    /* 0x0C */
    s32 reverbFeedback; /* 0x10 */
} RoomReverbDef;

void *memcpy(void *d, const void *s, u32 n);

/* Takes the room's sound sources, ambient sounds and reverb from f. */
void func_00543D40(s32 *f) {
    s8 i;
    SoundSrc *e;
    s32 *off;
    s32 n1;
    s32 n2;
    RoomAmbient *a;
    u8 *d;
    RoomReverbDef *r;

    func_00543D00();
    n1 = f[0];
    n2 = f[1];
    off = f + 2;
    if (n1 != 0 || n2 != 0) {
        D_0023BE4C = n1;
        D_0023BE48 = n2;
        for (e = D_003941A0.src, i = 0; i < D_0023BE4C; i++, off++, e++) {
            d = (u8 *)f + *off;
            e->unk0 = ((SoundSrcDef *)d)->unk0;
            e->used = 1;
            e->unk2 = ((SoundSrcDef *)d)->unk64;
            memcpy(e->data, ((SoundSrcDef *)d)->data, sizeof(e->data));
        }
        for (i = 0, a = D_003941A0.amb; i < D_0023BE48; i++, a++) {
            d = (u8 *)f + *off++;
            a->used = ((RoomAmbientDef *)d)->used;
            a->unk1 = ((RoomAmbientDef *)d)->unk14;
            a->unk2 = ((RoomAmbientDef *)d)->unk4;
            a->unk4 = ((RoomAmbientDef *)d)->unk18;
            *(Vec3 *)a->pos = *(Vec3 *)((RoomAmbientDef *)d)->pos;
        }
        r = (RoomReverbDef *)((u8 *)off + n1 * sizeof(SoundSrc) + n2 * sizeof(RoomAmbient));
        D_003941A0.unkD70 = r->unk0;
        D_003941A0.unkD72 = r->unk4;
        D_003941A0.unkD74 |= r->reverbDepth;
        D_003941A0.reverbDelay = r->reverbDelay;
        D_003941A0.reverbFeedback = r->reverbFeedback;
    }
}

extern u8 D_00395EA0[0x930];
extern s8 D_0023BF50;
extern s8 D_0023BF4C;

void func_0067B520(void) {
    memset(D_00395EA0, 0, sizeof(D_00395EA0));
    D_0023BF50 = 0;
    D_0023BF4C = 0;
}

extern u8 D_003873D0[0x280];
extern u8 D_00386BD0[0x800];
extern u8 D_00710A80[0x180];
extern u8 D_00710900[0x180];
extern u8 D_00710880[0x80];
extern s8 D_0023BF40;
extern s8 D_0023BF3C;
extern s32 D_0023BF38;
extern s32 D_0023BF34;

void func_006631B0(void) {
    memset(D_003873D0, 0, sizeof(D_003873D0));
    memset(D_00386BD0, 0, sizeof(D_00386BD0));
    D_0023BF40 = 0;
    D_0023BF3C = 0;
    memset(D_00710A80, 0, sizeof(D_00710A80));
    memset(D_00710900, 0, sizeof(D_00710900));
    memset(D_00710880, 0, sizeof(D_00710880));
    D_0023BF38 = 0;
    D_0023BF34 = 0;
}

extern u8 D_003614F0[0x1E00];

void func_00651DF0(void) {
    memset(D_003614F0, 0, sizeof(D_003614F0));
}

extern s32 D_003614C0[10];

void func_00651E10(u8 i) {
    if (i == 0xFF) {
        memset(D_003614C0, 0, sizeof(D_003614C0));
    } else {
        memset(&D_003614C0[i], 0, sizeof(D_003614C0[i]));
    }
}

extern s16 D_0023BD78;
extern s16 D_0023BD7C;
extern u8 D_003839B0[0x100];
extern u8 D_0035FFD0[0xB10];

void func_005BBF30(void) {
    D_0023BD78 = 0;
    D_0023BD7C = 0;
    memset(D_003839B0, 0, sizeof(D_003839B0));
    memset(D_0035FFD0, 0, sizeof(D_0035FFD0));
}

extern s16 D_003AEF56[];
extern s8 D_003AEF75[];

void func_0058E400(void) {
    D_003AEF56[0] = 0;
    D_003AEF75[0] = 0;
}

extern u8 D_003AEF55[];

/* A record of 0x198 bytes in D_003AEF84 (its first byte: in use). */
typedef struct {
    u8 used;
    u8 unk1[0x198 - 0x1];
} Rec198;

extern Rec198 D_003AEF84[];

/* Starts entry n with value v: marks it used and sets the state to 4. */
void func_0058EB70(u8 n, s16 v);
void func_0058EB70(u8 n, s16 v) {
    D_003AEF56[0] = v;
    D_003AEF55[0] = n;
    D_003AEF75[0] = 4;
    D_003AEF84[n].used = 1;
}

void func_0058E7B0(void);

/* Ends the current entry (D_003AEF55, 0xFF none): its state, its in-use mark and value cleared,
   then func_0058E7B0. */
void func_0058EBC0(void);
void func_0058EBC0(void) {
    u8 n = D_003AEF55[0];

    if (n != 0xFF) {
        D_003AEF75[0] = 0;
        D_003AEF84[n].used = 0;
        D_003AEF55[0] = 0xFF;
        D_003AEF56[0] = 0;
        func_0058E7B0();
    }
}

extern u8 D_003AEF52[];

/* Sets the state (D_003AEF75) to s and clears D_003AEF52. */
void func_00590B40(s8 s);
void func_00590B40(s8 s) {
    D_003AEF75[0] = s;
    D_003AEF52[0] = 0;
}

/* Returns an object to the free list. */
s32 func_00620530(Obj250L *p) {
    Obj250L *prev;
    Obj250L *next;

    p->unk1 = 0;
    p->unk0 = 0;
    prev = p->prev;
    if (prev == NULL) {
        next = p->next;
        D_0023BDD8[p->list] = next;
        if (next == NULL) {
            D_0023BDD0[p->list] = NULL;
        } else {
            next->prev = NULL;
        }
    } else if (p->next == NULL) {
        D_0023BDD0[p->list] = prev;
        prev->next = NULL;
    } else {
        prev->next = p->next;
        p->next->prev = p->prev;
    }
    D_0023BDCC[p->list]--;
    if (D_0023BDC4 != NULL) {
        D_0023BDC4->prev = p;
    } else {
        D_0023BDC8 = p;
    }
    p->prev = NULL;
    D_0023BDC4 = p;
    D_0023BDC0++;
    return 1;
}

/* Frees every object of a list. */
void func_006201F0(u8 list) {
    Obj250L *p;

    for (p = D_0023BDD8[list]; p != NULL; p = p->next) {
        func_00620530(p);
    }
    D_0023BDD8[list] = NULL;
    D_0023BDD0[list] = NULL;
    D_0023BDCC[list] = 0;
}

extern u8 D_0070F8B0[0x848];

void func_0064F600(void) {
    memset(D_0070F8B0, 0, sizeof(D_0070F8B0));
}

/* Drawing the shadows and lights of list 0 and list 1 (renderer callbacks queued per object). */

void flmatCopy(Mat44 *dst, Mat44 *src);
void func_0018FA40(Mat44 *m, f32 x, f32 y, f32 z);
void func_001B1460(void *fn, void *a, void *b);
void func_001B1600(void *fn, void *a, void *b);
void func_00620770(Obj250L *o);
s32 func_00346F60(Vec3 *pos);
void func_00345D00(Obj250L *o);
extern u8 D_00343330[];         /* (SUBMAIN.BIN) the callback */

/* Built optimizing for speed (-O4,p): the vector's element addresses stay in registers. */
#pragma push
#pragma optimize_for_size off
void func_006208B0(void) {
    Obj250L *o;
    f32 v[4];
    Mat44 m;

    for (o = D_0023BDD8[0]; o != NULL; o = o->next) {
        if ((o->owner != NULL && (u8)o->owner->drawn == 0) || o->unk0 == 0 || o->unk1 == 0) {
            continue;
        }
        if (o->flags & 0x8000) {
            if (o->flags & 0x2000) {
                func_00620770(o);
            } else {
                if (o->mtx != NULL) {
                    flmatCopy(&m, o->mtx);
                    func_0018FA40(&m, o->pos.x, o->pos.y, o->pos.z);
                    v[0] = m.m[3][0];
                    v[1] = m.m[3][1];
                    v[2] = m.m[3][2];
                } else {
                    v[0] = o->pos.x;
                    v[1] = o->pos.y;
                    v[2] = o->pos.z;
                }
                v[3] = 1.0f;
                func_001B1460(D_00343330, o, v);
            }
        } else if (func_00346F60(&o->pos) == 1) {
            func_00345D00(o);
        }
    }
}
#pragma pop

/* Built optimizing for speed (-O4,p): the vector's element addresses stay in registers. */
#pragma push
#pragma optimize_for_size off
void func_00620A30(void) {
    Obj250L *o;
    f32 v[4];
    Mat44 m;

    for (o = D_0023BDD8[1]; o != NULL; o = o->next) {
        if (o->unk0 == 0 || o->unk1 == 0) {
            continue;
        }
        if (o->mtx != NULL) {
            flmatCopy(&m, o->mtx);
            func_0018FA40(&m, o->pos.x, o->pos.y, o->pos.z);
            v[0] = m.m[3][0];
            v[1] = m.m[3][1];
            v[2] = m.m[3][2];
        } else {
            v[0] = o->pos.x;
            v[1] = o->pos.y;
            v[2] = o->pos.z;
        }
        v[3] = 1.0f;
        if (o->flags & 0x10000) {
            func_001B1600(D_00343330, o, NULL);
        } else {
            func_001B1460(D_00343330, o, v);
        }
    }
}
#pragma pop

void func_00620740(void) {
    func_006208B0();
    func_00620A30();
}

extern u8 D_00724030[0x200];

extern s32 D_00723EE0[];
extern u8 D_00723EE4[];

void func_006B9910(void) {
    D_00723EE0[0] = 0;
    D_00723EE4[0] = 0;
}

/* A 2D sprite (12 bytes): its picture (D_006FE570), or (kind not 0) a plain box. */
typedef struct {
    s16 id;             /* 0x0: in D_006FE570 */
    s8 kind;            /* 0x2: 0 a picture, else a box */
    s8 flip;            /* 0x3: mirrored */
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Sprite2;

/* A picture: its texture (D_00720BE0's table at 0x32D4) and where in it. */
typedef struct {
    s32 tex;
    u8 u;
    u8 v;
    u8 w;
    u8 h;
} SpritePic;

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} SpriteQuad;

typedef struct {
    s16 x0, y0, x1, y1;
    u32 color;
} SpriteBox;

extern SpritePic D_006FE570[];
void func_001AE430(s32 a, s32 b);
void func_0019CD60(s32 n, u32 *tex);
void func_001AAB10(SpriteQuad *q);
void net_flps0004(SpriteBox *b);

/* How many sprites there are in the list s (it ends with a negative id). */
s32 func_006B5B30(Sprite2 *s) {
    s32 n = 0;

    while (s->id >= 0) {
        n++;
        s++;
    }
    return n;
}
extern u8 D_00723F95[];
void func_006A5A10(s32 a);
void func_001AEC40(void (*fn)(void));
void func_006B9450(void);

/* Once: func_006A5A10 1 and the per-frame hook func_006B9450. */
void func_006B95C0(void);
void func_006B95C0(void) {
    if (D_00723F95[0] == 0) {
        func_006A5A10(1);
        D_00723F95[0] = 1;
        func_001AEC40(func_006B9450);
    }
}



#pragma push
#pragma optimize_for_size off
/* Draws n sprites in color. */
void func_006B9650(Sprite2 *s, s32 n, u32 color);
void func_006B9650(Sprite2 *s, s32 n, u32 color) {
    /* match: the loop is written with gotos because that form compiles to the original. */
    u32 tex;
    SpriteBox b;
    SpriteQuad q;
    SpriteQuad *qp;
    SpritePic *d;
    s32 i;

    /* the original's loop jumps to its test first (a goto loop, not a rotated while) */
    i = 0;
    goto test;
loop:
    {
        if (s->kind == 0) {
            d = &D_006FE570[s->id];
            tex = ((u32 *)D_00720BE0)[d->tex + 0x32D4 / 4];
            qp = &q;
            if (tex != 0) {
                func_001AE430(4, 5);
                flSetRenderState(0x63, 0x10000);
                flSetRenderState(0x6C, 0);
                func_0019CD60(1, &tex);
                flSetRenderState(4, tex);
                qp->x = s->x;
                qp->y = s->y;
                qp->w = s->w;
                qp->h = s->h;
                qp->color = color;
                if (s->flip) {
                    qp->u0 = d->u + d->w - 1;
                    qp->u1 = d->u;
                    qp->v0 = d->v;
                    qp->v1 = d->v + d->h - 1;
                } else {
                    qp->u0 = d->u;
                    qp->u1 = d->u + d->w - 1;
                    qp->v0 = d->v;
                    qp->v1 = d->v + d->h - 1;
                }
                func_001AAB10(qp);
            }
        } else {
            b.x0 = s->x;
            b.y0 = s->y;
            b.x1 = b.x0 + s->w;
            b.y1 = b.y0 + s->h;
            b.color = color;
            net_flps0004(&b);
        }
        i++;
        s++;
    }
test:
    if (i < n) {
        goto loop;
    }
}
#pragma pop

extern u8 (*D_006FFEB0[])(DrawObjFull *o, s32 a);
void func_0064C620(DrawObjFull *o, s32 a);

/* Runs handler i for o; an item event it left (unkD92) is passed on (func_0064C620 7) and
   cleared. Returns the handler's result. */
u8 func_006B9940(s32 i, DrawObjFull *o, s32 a);
u8 func_006B9940(s32 i, DrawObjFull *o, s32 a) {
    u8 r = D_006FFEB0[i](o, a);

    if (o->unkD92 != 0) {
        func_0064C620(o, 7);
        o->unkD92 = 0;
    }
    return r;
}

extern u8 D_0048C000[];

/* For our own player: item event 0x80 and D_0048C000 set. */
void func_006B99B0(DrawObjFull *o);
void func_006B99B0(DrawObjFull *o) {
    if ((u8 *)o == &D_00476DD0[D_0048BF60.unk1D * 0x10E0]) {
        o->unkD92 |= 0x80;
        D_0048C000[0] = 1;
    }
}


void func_006B9A00(void) {
    memset(D_00724030, 0, sizeof(D_00724030));
}

/* A thing's place as a network message gives it. */
typedef struct {
    u8 set;             /* 0x00: the thing's set (Thing.set) */
    u8 room;            /* 0x01: 0xFF none */
    u8 unk2[0x10 - 0x2];
    s32 pos[3];         /* 0x10 */
    u8 unk1C[0x22 - 0x1C];
    u8 variant;         /* 0x22: the room variant it was sent in */
} ThingPosMsg;

/* A thing in the pool D_003FFCA0, as func_0060D670 sees it. */
typedef struct {
    s8 active;
    u8 unk1[0x8 - 0x1];
    u8 act;             /* 0x08 */
    u8 unk9[0x38 - 0x9];
    f32 pos[3];         /* 0x38 */
    u8 unk44[0xB98 - 0x44];
    u8 set;             /* 0xB98 */
    u8 unkB99[0xC98 - 0xB99];
    u8 unkC98;          /* 0xC98 */
    u8 unkC99[0xD90 - 0xC99];
} ThingPos;

/* The thing msg names: in another room variant it takes msg's place; otherwise an active one is
   marked (unkC98) and returned. NULL otherwise. */
ThingPos *func_0060D670(ThingPosMsg *msg);
ThingPos *func_0060D670(ThingPosMsg *msg) {
    ThingPos *found;
    s8 i;
    ThingPos *t;

    if (D_00306590.unk10[2] == 1) {
        return NULL;
    }
    if (msg->room == 0xFF) {
        return NULL;
    }
    found = NULL;
    for (i = 0; i < 50; i++) {
        t = &((ThingPos *)D_003FFCA0)[i];
        if (t->active != 0 && msg->set == t->set) {
            found = t;
            break;
        }
    }
    if (found == NULL) {
        return NULL;
    }
    if (D_00306590.unk1C != msg->variant) {
        found->pos[0] = msg->pos[0];
        found->pos[1] = msg->pos[1];
        found->pos[2] = msg->pos[2];
        return NULL;
    }
    if (found->act == 0) {
        return NULL;
    }
    found->unkC98 = 1;
    return found;
}

void func_0060DE80(void) {
}

void func_0060F2B0(void) {
}

void func_0060F2C0(void) {
}

/* Writes the low n (1-32) bits of v into the byte stream at p from bit `bit` (0-7) on; the bit
   it ends at goes to *end. Returns where it ends. */
u8 *func_0060E700(s32 v, u8 *p, s8 bit, s8 n, s8 *end);
u8 *func_0060E700(s32 v, u8 *p, s8 bit, s8 n, s8 *end) {
    s8 done;
    s8 pos;
    s8 k;

    if (p == NULL) {
        return p;
    }
    if (n <= 0 || n > 32) {
        return p;
    }
    pos = bit;
    if (pos < 0 || pos >= 8) {
        return p;
    }
    for (done = 0; done < n; done += k, v >>= k) {
        k = 8 - pos;
        if (k >= n - done) {
            k = n - done;
        }
        *p &= (1 << pos) - 1;
        *p |= (v & ((1 << k) - 1)) << pos;
        pos += k;
        if (pos >= 8) {
            p++;
            pos = 0;
        }
    }
    *end = pos;
    return p;
}

/* Reads n (1-32) bits from the byte stream at p from bit `bit` (0-7) on into *out; the bit it
   ends at goes to *end. Returns where it ends. */
u8 *func_0060E830(s32 *out, u8 *p, s8 bit, s8 n, s8 *end);
u8 *func_0060E830(s32 *out, u8 *p, s8 bit, s8 n, s8 *end) {
    s8 pos;
    s8 done;
    s8 k;
    s32 v;

    if (p == NULL) {
        return p;
    }
    if (n <= 0 || n > 32) {
        return p;
    }
    pos = bit;
    if (pos < 0 || pos >= 8) {
        return p;
    }
    v = 0;
    for (done = 0; done < n; done += k) {
        k = 8 - pos;
        if (k >= n - done) {
            k = n - done;
        }
        v &= (1 << done) - 1;
        v |= (((u32)*p >> pos) & ((1 << k) - 1)) << done;
        pos += k;
        if (pos >= 8) {
            p++;
            pos = 0;
        }
    }
    *out = v;
    *end = pos;
    return p;
}

s32 func_001AF510(void);
s32 func_001AF440(u16 slot);

/* A thing as func_0060EF30 sees it. */
typedef struct {
    u8 unk0[0x1E2];
    u16 slot;           /* 0x1E2 */
} ThingSlot;

/* Whether thing t is ours to run: offline, or its slot's player is us. */
s32 func_0060EF30(ThingSlot *t);
s32 func_0060EF30(ThingSlot *t) {
    s32 p;

    if (func_001AF510() == 1) {
        p = func_001AF440(t->slot);
        if (D_0048BF60.unk1D != p) {
            return 0;
        }
    }
    return 1;
}

/* Writes v's three coordinates as 18-bit integers into the bit stream at p (func_0060E700). */
u8 *func_0060E940(f32 *v, u8 *p, s8 bit, s8 *end);
u8 *func_0060E940(f32 *v, u8 *p, s8 bit, s8 *end) {
    s8 b = bit;

    p = func_0060E700(v[0], p, bit, 18, &b);
    p = func_0060E700(v[1], p, b, 18, &b);
    p = func_0060E700(v[2], p, b, 18, &b);
    *end = b;
    return p;
}

/* Reads three signed 18-bit integers from the bit stream at p into out (func_0060E830). */
u8 *func_0060E9D0(s32 *out, u8 *p, s8 bit, s8 *end);
u8 *func_0060E9D0(s32 *out, u8 *p, s8 bit, s8 *end) {
    s8 b = bit;
    s32 v;
    u16 i;

    for (i = 0; i < 3; i++) {
        p = func_0060E830(&v, p, b, 18, &b);
        if (v & 0x20000) {
            v = (v & 0x3FFFF) | 0xFFFC0000;
        }
        *out++ = v;
    }
    *end = b;
    return p;
}

/* A thing as its kind's handlers (D_006DC7E0) see it. */
typedef struct {
    u8 unk0[3];
    u8 kind;            /* 0x3 */
} ThingKindHead;

extern void (*D_006DC7E0[])(ThingKindHead *t);

/* Runs t's kind's first handler (D_006DC7E0). */
void func_0060F1E0(ThingKindHead *t);
void func_0060F1E0(ThingKindHead *t) {
    D_006DC7E0[t->kind](t);
}

/* A thing as func_0060EF10 sees it. */
typedef struct {
    u8 unk0[0xC94];
    s32 flags;          /* 0xC94 */
} ThingFlags;

/* Whether thing t counts (not hidden: 0xC94 & 8). */
s8 func_0060EF10(ThingFlags *t) {
    return !((t->flags & 8) != 0);
}

/* Keeps v (scaled down by D_00306590.unkC) and 0x80 bytes of text from src, ending it with 0. */
void func_006B98C0(void *src, s32 v) {
    D_00723EE0[0] = v >> D_00306590.unkC;
    memcpy(D_00723EE4, src, 0x80);
    D_00723EE4[0x7F] = 0;
}

extern u8 *D_0023BFC4;          /* four records of 0x1084 bytes */

/* The record of D_0023BFC4's four whose first byte is id; NULL when none (or no records). */
u8 *func_006B9860(u8 id) {
    u8 *p = D_0023BFC4;
    s32 i;

    if (p == NULL) {
        return NULL;
    }
    for (i = 0; i < 4; p += 0x1084, i++) {
        if (*p == id) {
            return p;
        }
    }
    return NULL;
}

void func_006AB960(char *text, void *a);

/* func_006AB960 with a and the text src[from..to) as a string. */
void func_006B6330(void *a, u8 *src, s32 from, s32 to) {
    char buf[0x100];
    s32 n = to - from;

    memcpy(buf, src + from, n);
    buf[n] = 0;
    func_006AB960(buf, a);
}

typedef struct {
    s16 x;
    s16 y;
} Pos16;

extern Pos16 D_006FEDA0[];

/* Draws sprite 0x12 (0x28 by 0x10) at entry i of D_006FEDA0. */
void func_006B5440(s32 i) {
    Sprite2 s;

    s.id = 0x12;
    s.kind = 0;
    s.flip = 0;
    s.x = D_006FEDA0[i].x;
    s.y = D_006FEDA0[i].y;
    s.w = 0x28;
    s.h = 0x10;
    func_006B9650(&s, 1, -1);
}

/* Clears bit 0x80 of the first of D_00724030's 0x40 entries that has it with id in its byte
   1. */
void func_006B9CD0(s32 id) {
    u8 *e = D_00724030;
    s32 i;

    for (i = 0; i < 0x40; i++, e += 8) {
        if ((e[0] & 0x80) && e[1] == id) {
            e[0] &= 0x7F;
            return;
        }
    }
}

/* Flips D_003AEF75 between 1 and 0; any other value becomes 3. */
void func_0058EB40(void) {
    if ((u8)D_003AEF75[0] == 1) {
        D_003AEF75[0] = 0;
    } else {
        D_003AEF75[0] = 3;
    }
}
