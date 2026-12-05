// cc: mwcps2-3.0b38-030307 -O3 -str readonly
#include "common.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"

/* Making effects. */

void *memset(void *p, s32 c, u32 n);
extern Obj250L *D_0023BDC8;     /* the free list */
extern Obj250L *D_0023BDC4;
extern s16 D_0023BDC0;          /* free */
extern s16 D_0023BDCC[2];       /* objects in each list */
void func_006203B0(Obj250L *p, u8 list);
void func_00620420(Obj250L *p, u8 list);
void func_006204E0(Obj250L *at, Obj250L *p, u8 list);
void func_00620490(Obj250L *at, Obj250L *p, u8 list);

/* A free effect in list (where: 0 first, 1 last, 2 after at, 3 before at). */
Obj250L *func_00620280(Obj250L *at, u8 list, s8 where);
Obj250L *func_00620280(Obj250L *at, u8 list, s8 where) {
    Obj250L *p = NULL;

    if (D_0023BDC0 != 0) {
        p = D_0023BDC8;
        D_0023BDC8 = p->prev;
        if (--D_0023BDC0 == 0) {
            D_0023BDC4 = NULL;
        }
        memset(p, 0, sizeof(Obj250L));
        p->unk6 = D_0023BDCC[list];
        p->unk2 = list + 6;
        p->list = list;
        D_0023BDCC[list]++;
        switch (where) {
        case 0:
            func_006203B0(p, list);
            break;
        case 1:
            func_00620420(p, list);
            break;
        case 2:
            func_006204E0(at, p, list);
            break;
        case 3:
            func_00620490(at, p, list);
            break;
        }
    }
    return p;
}

extern Obj250L *D_0023BDD0[2];  /* each list's last */
extern Obj250L *D_0023BDD8[2];  /* each list's first */

/* Puts p first in list. */
#pragma push
#pragma optimization_level 4
void func_006203B0(Obj250L *p, u8 list) {
    if (D_0023BDD8[list] == NULL && D_0023BDD0[list] == NULL) {
        D_0023BDD0[list] = p;
        D_0023BDD8[list] = p;
        return;
    }
    p->prev = NULL;
    p->next = D_0023BDD8[list];
    D_0023BDD8[list]->prev = p;
    D_0023BDD8[list] = p;
}
#pragma pop

/* Puts p last in list. */
#pragma push
#pragma optimization_level 4
void func_00620420(Obj250L *p, u8 list) {
    if (D_0023BDD8[list] == NULL && D_0023BDD0[list] == NULL) {
        D_0023BDD0[list] = p;
        D_0023BDD8[list] = p;
        return;
    }
    p->next = NULL;
    p->prev = D_0023BDD0[list];
    D_0023BDD0[list]->next = p;
    D_0023BDD0[list] = p;
}
#pragma pop

/* Puts p before at in list. */
void func_00620490(Obj250L *at, Obj250L *p, u8 list) {
    if (at->prev == NULL) {
        p->prev = NULL;
        p->next = at;
        at->prev = p;
        D_0023BDD8[list] = p;
    } else {
        p->prev = at->prev;
        p->next = at;
        at->prev->next = p;
        at->prev = p;
    }
}

/* Puts p after at in list. */
void func_006204E0(Obj250L *at, Obj250L *p, u8 list) {
    if (at->next == NULL) {
        p->next = NULL;
        p->prev = at;
        at->next = p;
        D_0023BDD0[list] = p;
    } else {
        p->prev = at;
        p->next = at->next;
        at->next->prev = p;
        at->next = p;
    }
}

s16 func_003426E0(s32 id);     /* s32: func_00620B70 extends its s16 id for the call */
void func_006216E0(Obj250L *p, s16 kind);

/* A new effect of model id (none when it isn't loaded). */
Obj250L *func_00620B70(s16 id);
Obj250L *func_00620B70(s16 id) {
    Obj250L *p;
    s16 k = func_003426E0(id);

    if (k != -1) {
        if ((p = func_00620280(NULL, 0, 1)) != NULL) {
            func_006216E0(p, k);
        }
        return p;
    }
    return NULL;
}

typedef struct {
    u8 unk0[4];
    u8 unk4;            /* 0x4 */
    u8 unk5;            /* 0x5 */
    u8 unk6;            /* 0x6 */
    u8 unk7;
} EffectPartDef;        /* 0x8 */

typedef struct {
    u8 unk0[0xC];
    u16 nparts;         /* 0xC */
    u8 unkE[4];
    s16 unk12;          /* 0x12 */
} EffectDef;

typedef struct {
    u8 unk0;
    u8 unk1;            /* 0x1 */
    s16 unk2;           /* 0x2 */
    s32 unk4;           /* 0x4 */
    void *owner;        /* 0x8 */
} EffectPart;

extern u8 D_00363950[];
EffectPart *func_00620610(void);

/* partIds and parts as one table (the original walks both from one base register). */
typedef struct { s16 ids[16]; EffectPart *parts[16]; } EffectPartTab;
/* Starts an effect from its definition: a part for each (made when there is room). */
void func_00620C50(Obj250L *p, EffectDef *def, EffectPartDef *parts, s32 mask);
void func_00620C50(Obj250L *p, EffectDef *def, EffectPartDef *parts, s32 mask) {
    EffectPartTab *tab = (EffectPartTab *)p->partIds;
    EffectPart *e;
    s32 i;

    p->unk0 = 1;
    p->unkC = 0;
    p->unk240 = p->unkE = def->unk12;
    p->unk10 = 0;
    p->unk12 = 0;
    p->nparts = 0;
    p->unk1FF = 1;
    p->unk1F4 = D_00363950;
    p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
    for (i = 0; i < def->nparts; i++, parts++) {
        if ((e = func_00620610()) != NULL) {
            e->owner = p;
            e->unk2 = func_003426E0(parts->unk4);
            e->unk1 = parts->unk5;
            e->unk4 = p->flags;
            if (!(mask & (1 << i))) {
                e->unk4 |= 0x800;
            }
            tab->ids[i] = parts->unk6;
            p->nparts++;
        } else {
            tab->ids[i] = -1;
        }
        tab->parts[i] = e;
    }
}

extern u8 D_003639B0[];
extern s8 D_00363BB0[];
u16 func_001ADEF0(s32 n);

void func_00620670(EffectPart *e);

/* Frees effect p's parts. */
void func_00621540(Obj250L *p);
void func_00621540(Obj250L *p) {
    EffectPartTab *tab = (EffectPartTab *)p->partIds;
    s32 i;

    for (i = 0; i < p->nparts; i++) {
        func_00620670(tab->parts[i]);
    }
}

void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);

/* t's matrix from its angles and position. */
void func_00621710(Thing *t);
void func_00621710(Thing *t) {
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->mtx[12] = t->pos[0];
    t->mtx[13] = t->pos[1];
    t->mtx[14] = t->pos[2];
    t->mtx[15] = 1.0f;
}


/* Gives effect p and its parts the colour (r, g, b) at full strength (flag 0x40). */
void func_00621770(Obj250L *p, f32 r, f32 g, f32 b);
void func_00621770(Obj250L *p, f32 r, f32 g, f32 b) {
    EffectPartTab *tab;
    EffectPart *e;
    s32 i;

    if (p != NULL) {
        tab = (EffectPartTab *)p->partIds;
        p->flags |= 0x40;
        FIELD(p, f32, 0x208) = r;
        FIELD(p, f32, 0x20C) = g;
        FIELD(p, f32, 0x210) = b;
        FIELD(p, f32, 0x214) = 1.0f;
        for (i = 0; i < p->nparts; i++) {
            e = tab->parts[i];
            if (e != NULL) {
                e->unk4 |= 0x40;
                FIELD(e, f32, 0xC) = r;
                FIELD(e, f32, 0x10) = g;
                FIELD(e, f32, 0x14) = b;
                FIELD(e, f32, 0x18) = 1.0f;
            }
        }
    }
}
extern f32 D_00306338[3];
void func_00340410(f32 *out, const f32 *a, const f32 *b);
void func_00340FC0(f32 s, const f32 *dir, const f32 *p, f32 *out);

/* Puts o's 0x1E4 point s along the line from the camera to e, and e there. */
#pragma push
/* match: common-subexpression removal off, so field addresses are not kept in saved registers. */
#pragma opt_common_subs off
void func_0055C520(DrawObjFull *o);
void func_005A4490(DrawObjFull *o, s32 motion, f32 start, f32 blend);

/* o is knocked down: facing the hit (from model point 0x874) or not picks the motion; already
   hurt (unk544) or out (status 0x80) it goes to action 3 step 0x11 / 0x10 instead. */
void func_006214C0(u8 *o, Obj250L *e, f32 s);
void func_006214C0(u8 *o, Obj250L *e, f32 s) {
    f32 dir[4];

    func_00340410(dir, D_00306338, (f32 *)((u8 *)e + 0x24));
    func_00340FC0(s, dir, (f32 *)((u8 *)e + 0x24), (f32 *)(o + 0x1E4));
    FIELD(e, f32, 0x24) = FIELD(o, f32, 0x1E4);
    FIELD(e, f32, 0x28) = FIELD(o, f32, 0x1E8);
    FIELD(e, f32, 0x2C) = FIELD(o, f32, 0x1EC);
}
#pragma pop


extern f32 D_0048BE14[4];

/* e's colour from D_0048BE14 (func_00621770), its 0xA8 from the fourth, flag 0x100. */
void func_005BA250(Obj250L *e);
void func_005BA250(Obj250L *e) {
    func_00621770(e, D_0048BE14[0], D_0048BE14[1], D_0048BE14[2]);
    FIELD(e, f32, 0xA8) = D_0048BE14[3];
    e->unk23E |= 0x100;
}



/* Sets an effect's kind and its variant (-1: a random one of the kind's). */
void func_00621600(Obj250L *p, u16 id, s16 variant);
void func_00621600(Obj250L *p, u16 id, s16 variant) {
    s8 *counts = D_00363BB0;
    u8 *first = D_003639B0;

    p->id = id;
    p->unk23A = func_003426E0((s16)id);
    if (variant == -1) {
        variant = counts[id];
        if (variant > 0) {
            variant = (s16)((func_001ADEF0(1) & 0xFFFF) % (s16)(s32)variant);
        }
    }
    p->unk206 = variant + first[id];
}

extern u8 *D_0036396C[];      /* (one pointer; an array so it is not gp-addressed) */

/* The definition (and its parts) of effect n. */
void func_00560400(s32 unused, void **out, s32 n);
void func_00560400(s32 unused, void **out, s32 n) {
    s32 *def = (s32 *)(D_0036396C[0] + n * 0x14);
    u8 *part = D_0036396C[0] + def[0];

    out[0] = def;
    out[1] = part;
}

extern u8 D_00343030[];
void func_00556CE0(Obj250L *p);

/* (Room 0x18) three of effect 0x21 around a player. */
void func_00556BD0(DrawObjFull *player);
void func_00556BD0(DrawObjFull *player) {
    void *def[2];
    void *d0;
    void *d1;
    Obj250L *p;
    s32 i;

    if (D_00306590.unk1A != 0x18) {
        return;
    }
    if (func_003426E0(0x21) == -1) {
        return;
    }
    for (i = 0; i < 3; i++) {
        if ((p = func_00620280(NULL, 0, 1)) == NULL) {
            return;
        }
        func_00621600(p, 0x21, 0);
        func_00560400((s32)p, def, (u16)p->unk206);
        d0 = def[0];
        d1 = def[1];
        p->update = func_00556CE0;
        p->kind = 0xC;
        p->draw = D_00343030;
        p->mtx = NULL;
        p->target = player;
        p->flags = 0x1AB93;
        func_00620C50(p, d0, d1, -1);
        p->unk5 = i;
        p->unk1FF = 0;
    }
}

void flmatCopy(Mat44 *dst, const Mat44 *src);

/* A new effect id (variant) with flags and update, at ofs (from m when given: the effect keeps
   a copy of it); mask says which of its parts show. */
Obj250L *func_00620DB0(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags,
                       void *update) {
    void *def[2];
    EffectDef *d;
    EffectPartDef *parts;
    Obj250L *p;

    if ((p = func_00620B70(id)) != NULL) {
        func_00621600(p, id, variant);
        func_00560400((s32)p, def, (u16)p->unk206);
        d = def[0];
        parts = def[1];
        p->update = update;
        p->unk4 = 0;
        p->draw = D_00343030;
        p->ofs[0] = ofs[0];
        p->ofs[1] = ofs[1];
        p->ofs[2] = ofs[2];
        p->mtx = NULL;
        if (m != NULL) {
            flmatCopy(&p->unk50, m);
            p->mtx = &p->unk50;
        }
        p->flags = flags | 0xA000;
        func_00620C50(p, d, parts, mask);
    }
    return p;
}

void func_006217F0(Obj250L *p);

/* func_00620DB0 with func_006217F0 as the update. */
Obj250L *func_00620DA0(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
Obj250L *func_00620DA0(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags) {
    return func_00620DB0(m, ofs, mask, id, variant, flags, func_006217F0);
}
extern u8 D_006DE480[];

/* Effect kind (its mask from D_006DE480) on matrix m at ofs (or 0), its 0xC set to c. */
void func_005AFD60(s16 kind, Mat44 *m, f32 *ofs, s16 c);
#ifdef NON_MATCHING   /* 7 off: kind is passed on unextended (as an s16 parameter would be) yet indexes the table */
void func_005AFD60(s16 kind, Mat44 *m, f32 *ofs, s16 c) {
    f32 zero[3] = {0};
    Obj250L *e;

    if (ofs == NULL) {
        ofs = zero;
    }
    e = func_00620DA0(m, ofs, D_006DE480[kind], kind, 0, 0x1A193);
    if (e != NULL) {
        e->unkC = c;
    }
}
#endif



extern u8 D_00341EB0[];
void func_00622DD0(Obj250L *p);

/* (A poisoned player) its effect. */
void func_005AEDB0(DrawObjFull *player);
void func_005AEDB0(DrawObjFull *player) {
    Obj250L *p;

    if ((p = func_00620B70(7)) != NULL) {
        func_00621600(p, 7, -1);
        p->unk0 = 1;
        p->unk1 = 0;
        p->update = func_00622DD0;
        p->draw = D_00341EB0;
        p->kind = 0x15;
        p->unk4 = 0;
        p->target = player;
        p->unkC = (s16)func_001ADEF0(1) & 0xF;
    }
}

void flmatInit(Mat44 *m);
void flmatCopy33(Mat44 *dst, Mat44 *src);
void func_00622F00(Obj250L *p);
extern f32 D_00239CE8;
extern f32 D_00239D00;
extern f32 D_00239D04;
extern f32 D_00239D08;
extern f32 D_00239D0C;
extern f32 D_00239D10;

/* The effects some items carry (a glow and the like), started on their thing o. */
void func_005AEA90(ItemObj *o, s8 quiet) {
    Mat44 m;
    f32 ofs[3];
    s8 kind;
    s16 n;
    Obj250L *e;
    Obj250L *e2;

    e = NULL;
    {   /* (an inlined byte-wise clear, as in many of the game's functions) */
        u8 *q = (u8 *)ofs;
        s32 k = sizeof(ofs);

        if (q != NULL) {
            do {
                *q++ = 0;
            } while (--k != 0);
        }
    }
    n = 0;
    if (o == NULL) {
        return;
    }
    flmatInit(&m);
    flmatCopy33(&m, (Mat44 *)o->mat);
    switch (o->id) {
    case 0x72:
        ofs[1] = D_00239CE8;
        e = func_00620DB0(&m, ofs, 0, 0x27, 0, 0x1A193, func_00622F00);
        kind = 0;
        n = 1;
        break;
    case 0x3200:
        ofs[1] = -1.0f;
        e = func_00620DB0(&m, ofs, 0xFFFF, 0x7F, 0, 0x1A193, func_00622F00);
        kind = 6;
        n = 1;
        if (quiet == 0) {
            e->unk10 = e->unkE;
            e->unkE = 2;
        }
        break;
    case 0x1C:
        ofs[1] = D_00239D00;
        ofs[2] = D_00239D04;
        e = func_00620DB0(&m, ofs, 0, 0x44, 0, 0x1A193, func_00622F00);
        kind = 3;
        n = 0xE;
        break;
    case 0x1D:
        ofs[1] = D_00239D08;
        ofs[2] = 3.5f;
        e2 = func_00620DB0(&m, ofs, 0, 0x40, 0, 0x1A193, func_00622F00);
        if (e2 != NULL) {
            e2->target = o;
            e2->unk1FF = 4;
            e2->unk234 = o->id;
            e2->unk23C = 0x15;
        }
        ofs[1] = D_00239D00;
        ofs[2] = D_00239D04;
        e = func_00620DB0(&m, ofs, 0x20, 0x3F, 0, 0x1A193, func_00622F00);
        kind = 3;
        n = 0x4E;
        break;
    case 0x135:
        ofs[1] = D_00239D00;
        ofs[2] = D_00239D04;
        e = func_00620DB0(&m, ofs, 0, 0x43, 0, 0x1A193, func_00622F00);
        kind = 3;
        n = 0xE;
        break;
    case 0x75:
        ofs[0] = D_00239D0C;
        ofs[1] = D_00239D10;
        e = func_00620DB0(&m, ofs, 0, 0x91, 0, 0x1A193, func_00622F00);
        kind = 5;
        if (e != NULL) {
            e->unkEC = 10.0f;
        }
        n = 0xA5;
        break;
    }
    if (e != NULL) {
        e->kind = 0x1C;
        e->target = o;
        e->unk1FF = kind;
        e->unk234 = o->id;
        e->unk23C = n;
    }
}

void func_005B99B0(Obj250L *p);

/* Starts t's effect n (a kind 0x32 effect following t), except for type 1's flagged variants. */
void func_005AF010(Thing *t, s8 n) {
    Obj250L *p;

    if (t->kind == 1 && D_00357500[1].defs[t->def].unk5 == 1) {
        return;
    }
    p = func_00620280(NULL, 0, 1);
    if (p != NULL) {
        p->unk0 = 1;
        p->unk1 = 0;
        p->update = func_005B99B0;
        p->draw = D_00341EB0;
        p->kind = 0x32;
        p->unk4 = n;
        p->target = t;
    }
}

/* Runs the update of every effect in list. */
void func_006206F0(u8 list) {
    Obj250L *p;

    for (p = D_0023BDD8[list]; p != NULL; p = p->next) {
        ((void (*)(Obj250L *))p->update)(p);
    }
}

/* Splashes: for each of its owner's bones in D_006D8220 (kind unk4 picks the set in
   D_0023A940), one where the bone is in the water's band and one where it crosses its surface
   (or moves along it), each with its own wait. */
typedef struct {
    s32 bone;
    f32 lo;             /* 0x04: the band, from the water */
    f32 hi;             /* 0x08 */
    f32 vel[3];         /* 0x0C: the splash's */
} SplashBone;           /* 0x18 */

typedef struct {
    f32 prev[11][3];    /* 0x00: each bone's position last frame */
    s8 waitA[11];       /* 0x84 */
    s8 waitB[11];       /* 0x8F */
} SplashState;

typedef struct {
    f32 v[3];
} SplashVec;

extern s8 D_0023A940[4][2];     /* per kind: its first SplashBone, how many */
extern SplashBone D_006D8220[];
extern f32 D_006D8580[][3];
extern u16 D_0048AEAA[];
extern u8 D_006DE4B6[];
extern u8 D_006DE4B3[];
void func_00620530(Obj250L *p);
void func_005BA250(Obj250L *p);
void func_00622660(Obj250L *p);
f32 func_00341860(f32 x);
f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);

void func_005B99B0(Obj250L *e);
#ifdef NON_MATCHING   /* s-register numbering; the original reads p[1] through an address register */
void func_005B99B0(Obj250L *e) {
    DrawObjFull *o = e->target;
    SplashState *st = (SplashState *)&e->partIds;
    SplashBone *d;
    Mat44 *m;
    Obj250L *x;
    s32 i;
    s32 fl;
    s16 r;
    f32 w;
    f32 top;
    f32 lo;
    f32 hi;
    u8 k;
    f32 p[3];
    f32 c[3];
    s32 n;

    if (o->active == 0 || o->visible == 0) {
        func_00620530(e);
        return;
    }
    n = D_0023A940[e->unk4][1];
    if (e->unk8[0] == 0) {
        if (!(D_0048AEAA[0] & 1)) {
            func_00620530(e);
            return;
        }
        for (i = 0; i < n; i++) {
            st->waitB[i] = 1;
        }
        e->unk8[0] = 1;
    }
    *(SplashVec *)p = *(SplashVec *)o->unk38;
    p[1] += 200.0f;
    w = func_005E5B40(p, &k, 0x81);
    if (k != 0x81) {
        return;
    }
    top = 3.0f + w;
    d = &D_006D8220[D_0023A940[e->unk4][0]];
    for (i = 0; i < n; i++, d++) {
        fl = 0;
        m = ((Mat44 **)((u8 *)o->model + 0x820))[d->bone];
        *(SplashVec *)p = *(SplashVec *)m->m[3];
        lo = w + d->lo;
        hi = w + d->hi;
        if (st->waitA[i] >= 0) {
            st->waitA[i]--;
        }
        if (!(p[1] < lo) && p[1] <= hi) {
            fl = 4;
            if (st->waitA[i] < 0) {
                fl |= 1;
            }
        }
        if (st->waitB[i] >= 0) {
            st->waitB[i]--;
        }
        if (st->waitB[i] < 0) {
            if ((st->prev[i][1] <= hi && !(p[1] <= hi)) || (!(st->prev[i][1] < hi) && p[1] < hi)) {
                fl |= 2;
            } else if (fl & 4) {
                if (!(func_00341860((p[0] - st->prev[i][0]) * (p[0] - st->prev[i][0]) +
                                    (p[2] - st->prev[i][2]) * (p[2] - st->prev[i][2])) < 8.0f)) {
                    fl |= 2;
                }
            }
        }
        *(SplashVec *)st->prev[i] = *(SplashVec *)p;
        if (!(fl & 3)) {
            continue;
        }
        c[0] = p[0];
        c[1] = top;
        c[2] = p[2];
        if (e->unk4 == 1) {
            flvecApplyMat33(p, D_006D8580[i], (f32 *)m);
            c[0] += p[0];
            c[2] += p[2];
        }
        r = func_001ADEF0(1);
        if (fl & 1) {
            x = func_00620DB0(NULL, c, D_006DE4B6[0], 0x36, 0, 0x1A193, func_00622660);
            if (x != NULL) {
                *(SplashVec *)x->unkB4 = *(SplashVec *)d->vel;
                x->unk92 = r;
                x->unk23E = 6;
                func_005BA250(x);
                st->waitA[i] = 10;
            }
        }
        if (fl & 2) {
            x = func_00620DB0(NULL, c, D_006DE4B3[0], 0x33, 0, 0x1A193, func_00622660);
            if (x != NULL) {
                *(SplashVec *)x->unkB4 = *(SplashVec *)d->vel;
                x->unk23E = 4;
                func_005BA250(x);
                st->waitB[i] = 15;
            }
        }
    }
}
#endif


/* An effect shows while the room matrix it follows (unk30) is drawn. */
extern s32 D_003AEF6C[];

void func_0055FB20(Obj250L *p) {
    if (D_003AEF6C[0] & (1 << p->unk30)) {
        p->unk1 = 1;
    } else {
        p->unk1 = 0;
    }
}

s16 func_005C1210(s32 slot);
ItemInfo *func_00583E30(s32 i);
u8 func_00556070(DrawObjFull *o, s32 slot, s32 kind);

/* (weapon flags, D_006E5940: 0x1E0 its class) */
typedef struct {
    u32 flags;
    u8 unk4[0x40];
} EffWeapon;

extern EffWeapon D_006E5940[];

/* Whether o can load the weapon in slot now (not full, and ammunition of its kinds at hand,
   func_00556070). */
s32 func_005561A0(DrawObjFull *o, s32 slot) {
    u16 w = func_005C1210(slot);
    s16 n;

    if (o->unkBA0 & 8) {
        return 0;
    }
    if (slot == 0) {
        return 0;
    }
    n = D_003967D0[slot & 0xFF].unk24;
    if (!(n < func_00583E30(slot)->max)) {
        return 0;
    }
    switch (D_006E5940[w].flags & 0x1E0) {
    case 0x20:
    case 0x40:
        if (func_00556070(o, slot, 0xC) != 0xFF) {
            break;
        }
        /* fall through */
    case 0x80:
    case 0x100:
        if (func_00556070(o, slot, 1) != 0xFF) {
            break;
        }
        return 0;
    default:
        return 0;
    }
    return 1;
}

#include "game.h"

/* Fields of the enemy set slots (0x60 bytes) and of the things (0xD90) read through their own symbols. */
typedef struct {
    u8 v;
    u8 pad[0x60 - 1];
} SetSlotByte;
typedef struct {
    u8 v;
    u8 pad[0xD90 - 1];
} ThingByte;
extern SetSlotByte D_0071A031[];        /* an enemy set slot's thing */
extern ThingByte D_004001F1[];          /* a thing's bone others aim at (0x551) */
extern Thing D_003FFCA0[50];
s32 is_idle(void);
s32 func_008330E0(DrawObjFull *o);
void func_00346E40(DrawObjFull *o, s32 bone, Thing *t, u8 at, s16 *angle);
void func_00346BB0(s16 *v, s32 to, s32 step);
#ifdef VERSION_F2
Thing *func_0063E0D0(u8 slot);
void func_00346CD0(s16 *angle, f32 *from, f32 *to);
void func_00634580(s16 *out, s16 *v, s16 *to, f32 a, f32 b);
#endif

/* Our player's gun elevation (0xBC8) from the stick's up and down (ctrl bits 1, 2): eased toward +-0x1FFF when
   smooth, else set to +-0x2000; a computer partner (offline) aims at its target's thing (0xCDC, an enemy set slot)
   instead, within +-0x2000. File 2 aims that way at the target for our player too while button 0x800 is held,
   easing toward it (from the model's bone 0x84C to the thing's bone 0x551, 80 lower for weapons with flag
   0x1000000). */
#ifdef VERSION_F2
void func_00556800(DrawObjFull *o, s32 smooth) {
    f32 from[3];
    f32 to[3];
    s16 angle[4];
    Thing *t = NULL;
    u8 **bones;
    f32 *b;

    if (o->type == 1) {
        return;
    }
    if (o->kind != D_0048BF60.unk1D) {
        return;
    }
    if (is_idle() == 1 && o->unkB9C && func_008330E0(o)) {
        o->unkBC8 = 0;
        return;
    }
    if (o->unkCDC != 0xFF) {
        t = func_0063E0D0(o->unkCDC);
    }
    if ((is_idle() == 1 && o->unkB9C) || (o->ctrl.cur & 0x800)) {
        if (t != NULL && t->active != 0) {
            *(Vec3 *)from = *(Vec3 *)(*(u8 **)((u8 *)o->model + 0x84C) + 0x30);
            if (t->model == NULL) {
                *(Vec3 *)to = *(Vec3 *)t->pos;
            } else {
                bones = (u8 **)((u8 *)t->model + 0x820);
                if (bones[0] != NULL) {
                    b = (f32 *)(bones[t->unk551] + 0x30);
                } else {
                    b = t->pos;
                }
                *(Vec3 *)to = *(Vec3 *)b;
            }
            if (func_00583E30(o->unkC7C)->flags & 0x1000000) {
                to[1] -= 80.0f;
            }
            func_00346CD0(angle, from, to);
            func_00634580(&o->unkBC8, &o->unkBC8, angle, 1.0f, 4.0f);
            if (o->unkBC8 > 0x2000) {
                o->unkBC8 = 0x2000;
            }
            if (o->unkBC8 < -0x2000) {
                o->unkBC8 = -0x2000;
            }
        }
        return;
    }
    if (smooth) {
        switch (o->ctrl.cur & 3) {
        case 1:
            func_00346BB0(&o->unkBC8, 0x1FFF, 0x492);
            break;
        case 2:
            func_00346BB0(&o->unkBC8, -0x1FFF, 0x492);
            break;
        default:
            func_00346BB0(&o->unkBC8, 0, 0xAAA);
            break;
        }
    } else {
        switch (o->ctrl.cur & 3) {
        case 1:
            o->unkBC8 = 0x2000;
            break;
        case 2:
            o->unkBC8 = -0x2000;
            break;
        default:
            o->unkBC8 = 0;
            break;
        }
    }
}
#else
void func_00556800(DrawObjFull *o, s32 smooth) {
    s16 angle[4];
    Thing *t;
    u8 k;

    if (o->type == 1) {
        return;
    }
    if (o->kind != D_0048BF60.unk1D) {
        return;
    }
    if (is_idle() == 1 && o->isNpc) {
        if (func_008330E0(o)) {
            o->unkBC8 = 0;
            return;
        }
        if (o->unkCDC != 0xFF && (k = D_0071A031[o->unkCDC].v, t = &D_003FFCA0[k], t->active != 0)) {
            func_00346E40(o, 0xB, t, D_004001F1[k].v, angle);
            o->unkBC8 = angle[0];
            if (o->unkBC8 > 0x2000) {
                o->unkBC8 = 0x2000;
            }
            if (o->unkBC8 < -0x2000) {
                o->unkBC8 = -0x2000;
            }
        } else {
            o->unkBC8 = 0;
        }
        return;
    }
    if (smooth) {
        switch (o->ctrl.cur & 3) {
        case 1:
            func_00346BB0(&o->unkBC8, 0x1FFF, 0x492);
            break;
        case 2:
            func_00346BB0(&o->unkBC8, -0x1FFF, 0x492);
            break;
        default:
            func_00346BB0(&o->unkBC8, 0, 0xAAA);
            break;
        }
    } else {
        switch (o->ctrl.cur & 3) {
        case 1:
            o->unkBC8 = 0x2000;
            break;
        case 2:
            o->unkBC8 = -0x2000;
            break;
        default:
            o->unkBC8 = 0;
            break;
        }
    }
}
#endif
/* Moves t by its unkC0 vector turned by its rotation. */
void func_00553170(Obj250L *t);
#ifdef NON_MATCHING   /* the original loads the vector's y and z before the position's (6 off) */
void func_00553170(Obj250L *t) {
    Mat44 m;
    f32 v[3];

    flmatInit(&m);
    func_00340310(FIELD(t, s16, 0x90), t->unk92, FIELD(t, s16, 0x94), (f32 *)&m);
    flvecApplyMat33(v, (f32 *)t->unkC0, (f32 *)&m);
    t->pos.x += v[0];
    t->pos.y = v[1] + t->pos.y;
    t->pos.z = v[2] + t->pos.z;
}
#endif

typedef struct {
    u16 id;             /* the effect */
    u8 unk2[2];
    u32 flags;
} EffectKindF;

extern EffectKindF D_006D5660[];
void func_00554810(Obj250L *p);

/* Sets effect p up as kind 0xF, entry k of D_006D5660 (with b), for owner. */
void func_00554740(Obj250L *p, s32 k, s32 b, DrawObjFull *owner) {
    void *def[2];

    p->kind = 0xF;
    p->unk4 = k;
    p->unk5 = b;
    p->update = func_00554810;
    p->draw = NULL;
    p->unk32[0] = 0;
    p->unk32[1] = owner->unkB98;
    p->flags = D_006D5660[k].flags;
    p->target = owner;
    func_00621600(p, D_006D5660[k].id, 0);
    func_00560400((s32)p, def, (u16)p->unk206);
    func_00620C50(p, def[0], def[1], (p->flags & 0x800) ? 0 : -1);
    FIELD(p, void *, 0x98) = owner;
}

void func_001B7A70(s32 a, s32 b, u8 c, s32 d, s32 e, s32 f, u8 g);

/* func_001B7A70 (0xC) with a and b for an owner whose unk554 or variant is set. */
void func_00623520(Thing *t, s32 a, s32 b) {
    s32 k = t->unk554;

    if (k != 0 || t->variant != 0) {
        func_001B7A70(0xC, a, k, b, 1, 0, t->variant);
    }
}

extern s16 D_0023BDBC;          /* effect parts free */

/* An effect part as its pool holds it (EffectPart is its start). */
typedef struct {
    s8 used;
    u8 unk1[0x6F];
} EffectPartSlot;

/* Takes a free effect part (of the 0x100 at D_00306590.unk84); NULL when none is free. */
EffectPart *func_00620610(void) {
    EffectPartSlot *p;
    s32 i;

    if (D_0023BDBC == 0) {
        return NULL;
    }
    for (p = (EffectPartSlot *)D_00306590.unk84, i = 0; i < 0x100; i++, p++) {
        if (p->used == 0) {
            p->used = 1;
            D_0023BDBC--;
            return (EffectPart *)p;
        }
    }
    return NULL;
}

/* A new effect in list `list` drawn by D_00341EB0, with update, b and owner. */
void func_00620BE0(void *owner, void *update, s32 b, u8 list) {
    Obj250L *e = func_00620280(NULL, list, 1);

    if (e != NULL) {
        e->unk0 = 1;
        e->update = update;
        e->unk4 = b;
        e->draw = D_00341EB0;
        FIELD(e, void *, 0x28) = owner;
    }
}

void func_0055D7E0(Obj250L *e);
extern u8 D_0036397C[];

/* A new effect in list 1 for target, updated by func_0055D7E0, with b. */
Obj250L *func_0055D750(void *target, s32 b) {
    Obj250L *e = func_00620280(NULL, 1, 0);

    if (e == NULL) {
        return NULL;
    }
    e->unk0 = 1;
    e->unk4 = b;
    e->unk30 = b;
    FIELD(e, u8, 0x1FE) = 1;
    e->target = target;
    e->update = func_0055D7E0;
    e->draw = D_00341EB0;
    e->unk1F4 = D_0036397C;
    return e;
}

f32 func_00191950(u32 a);
void flmatRotY33(Mat44 *m, f32 a);
void flvecApplyMat33_2(f32 *v, const f32 *m);

/* Turns the vector v round the y axis by ang (0x10000 a turn). */
void func_006215A0(f32 *v, s32 ang) {
    Mat44 m;

    flmatInit(&m);
    flmatRotY33(&m, func_00191950((u16)ang));
    flvecApplyMat33_2(v, (f32 *)&m);
}

/* In room 0x14 of scenario 1, with at least 8 effects free: makes the seven effects 1 to 7 of
   func_0055D750 (stopping when one can't be made). */
void func_0055D6D0(void) {
    s32 i;

    if (D_00306590.unk1A == 1 && D_00306590.unk1C == 0x14 && D_0023BDC0 >= 8) {
        for (i = 1; i < 8; i++) {
            if (func_0055D750(NULL, i) == NULL) {
                break;
            }
        }
    }
}

void func_00552BA0(Obj250L *e);

/* An effect's update: step 0 takes its owner's position as its offset and waits 10 frames in
   step 1, then func_00552BA0. */
void func_00553300(Obj250L *e) {
    switch (e->unk8[0]) {
    case 0:
        e->unk8[0]++;
        e->unkC = 10;
        *(Vec3 *)e->ofs = *(Vec3 *)FIELD(e, DrawObjFull *, 0x28)->unk38;
        break;
    case 1:
        if (--e->unkC <= 0) {
            func_00552BA0(e);
        }
        break;
    }
}

/* An effect's update: step 0 lowers its z by 400; step 1 counts unkC down while unk116 is
   clear. */
void func_00553990(Obj250L *e) {
    switch (e->unk8[0]) {
    case 0:
        e->unk8[0]++;
        e->pos.z -= 400.0f;
        break;
    case 1:
        if (FIELD(e, u8, 0x116) == 0) {
            e->unkC--;
        }
        break;
    }
}

void func_00680330(void *owner, Vec3 *pos);

/* An effect's update: step 0 hides it, makes effect 0x55 at its position and tells its owner
   (func_00680330); after 0x4B frames it sets bit 0 of unk115 and func_00552BA0. */
void func_00554440(Obj250L *e) {
    if (e->unk8[0] == 0) {
        e->unk8[0] = 1;
        e->unk1 = 0;
        func_00620DA0(NULL, &e->pos.x, D_006DE480[0x55], 0x55, 0, 0x1A193);
        e->unk12 = 0x4B;
        e->unkC = 0x4B;
        func_00680330(FIELD(e, void *, 0x28), &e->pos);
    }
    if (e->unkC-- < 0) {
        e->unk8[0]++;
        FIELD(e, u8, 0x115) |= 1;
        func_00552BA0(e);
    }
}

u8 func_00621060(Obj250L *p, EffectPart *part, s16 id, s16 a);

/* An effect's update: every part through func_00621060 (its result kept from 0xF4), unk10 up
   and unkE down by 2; step 2 once unkE is below 0. */
void func_005B9250(Obj250L *e) {
    EffectPartTab *tab = (EffectPartTab *)e->partIds;
    s32 i;
    EffectPart *part;
    s32 id;

    for (i = 0; i < e->nparts; i++) {
        id = tab->ids[i];
        part = tab->parts[i];
        e->unkF4[i] = func_00621060(e, part, id, e->unk23E);
    }
    e->unk10 += 2;
    e->unkE -= 2;
    if (e->unkE < 0) {
        e->unk8[0] = 2;
    }
}
