#include "common.h"

/* File 1's demo menus: text items drawn with func_005578F0. */

typedef struct {
    s16 id;             /* 0x0: the picture (font entry) */
    s8 kind;            /* 0x2: 0 a picture, else a filled box */
    s8 flip;            /* 0x3: mirrored */
    s16 x;              /* 0x4 */
    s16 y;              /* 0x6 */
    s16 w;              /* 0x8 */
    s16 h;              /* 0xA */
} MenuText;             /* 0xC */

typedef struct {
    s32 tex;            /* 0x0: its texture (rescache id - 0x2600) */
    u16 u, v, w, h;     /* 0x4 */
} MenuFont;             /* 0xC */

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} Sprite2D;

typedef struct {
    s16 r[4];           /* x0, y0, x1, y1 */
    u32 c[1];
} Box2D;

void func_005578F0(MenuText *t, MenuFont *font, s32 n, u32 color);
s32 rescache_lookup_current(s32 id);
void func_001AE430(s32 a, s32 b);
void flSetRenderState(s32 cmd, u32 arg);
void func_0019CD60(s32 n, s32 *handles);
s32 func_001AAB10(Sprite2D *s);
void net_flps0004(Box2D *b);
void func_001B3720(s32 a, s32 x, s32 y, s32 b, s32 c, s32 d);

extern MenuFont D_0055CA80[];
extern MenuText D_0055CE00[];     /* the menus' texts */
extern s32 D_0055FAA0[];

void func_00555990(void *m) {
    func_005578F0(&D_0055CE00[1], D_0055CA80, 5, -1);
    func_001B3720(0, 0x140, 0x2A, 1, 0x18, D_0055FAA0[0]);
}

/* A menu cursor's reset: state 2, step 2, frame 0. */
void func_00554EA0(u8 *c) {
    c[1] = 2;
    c[2] = 2;
    c[3] = 0;
}

typedef struct {
    u8 unk0[0xC];
    s32 value;          /* 0xC */
} MenuNum;

/* value as decimal digits (strings 0x15 on), right to left from D_0055CF08's place. */
void func_005562A0(MenuNum *m) {
    MenuText t = D_0055CE00[22];
    s32 v;
    s16 *x = &t.x;

    v = m->value;
    if (v < 0) {
        v = 0;
    }
    do {
        t.id = v % 10 + 0x15;
        func_005578F0(&t, D_0055CA80, 1, -1);
        *x -= 0x10;
        v /= 10;
    } while (v > 0);
}

/* Draws n menu items: pictures from font, or boxes, in color. */
void func_005578F0(MenuText *t, MenuFont *font, s32 n, u32 color) {
    s32 tex;
    Box2D b;
    Sprite2D s;
    Sprite2D *sp;
    MenuFont *f;
    s32 i;
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *c;

    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], c = &b.c[0]; i < n; i++, t++) {
        if (t->kind == 0) {
            sp = &s;
            f = &font[t->id];
            tex = rescache_lookup_current(f->tex + 0x2600);
            if (tex == 0) {
                continue;
            }
            func_001AE430(4, 5);
            flSetRenderState(0x63, 0x10000);
            flSetRenderState(0x6C, 0);
            func_0019CD60(1, &tex);
            flSetRenderState(4, tex);
            sp->x = t->x;
            sp->y = t->y;
            sp->w = t->w;
            sp->h = t->h;
            sp->color = color;
            if (t->flip) {
                sp->u0 = f->u + f->w - 1;
                sp->u1 = f->u;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            } else {
                sp->u0 = f->u;
                sp->u1 = f->u + f->w - 1;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            }
            func_001AAB10(sp);
        } else {
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
            net_flps0004(&b);
        }
    }
}

extern void *D_0023BE40;        /* the demo work */
void func_001AD470(void);
void func_001B6EF0(s32 id);

void func_0054BFE0(void) {
    D_0023BE40 = NULL;
    func_001AD470();
}

/* A menu cursor moved by up (4) or down (8) step at a time within 0..max-1; a sound when it moves. */
s32 func_0054A700(u16 keys, s32 cur, s32 max, s32 step) {
    s32 old = cur;

    if ((keys & 4) && cur - step >= 0) {
        cur -= step;
    }
    if ((keys & 8) && cur + step < max) {
        cur += step;
    }
    if (cur != old) {
        func_001B6EF0(2);
    }
    return cur;
}

/* A menu's per-frame step: state D_005A4420[0] 0 runs func_00552C10 on it, 1 advances c[1]. */
extern u8 D_005A4420[];
void func_00552C10(u8 *s);
void func_001B3960(void);

void func_00552BA0(s8 *c) {
    func_001B3960();
    switch (D_005A4420[0]) {
    case 0:
        func_00552C10(D_005A4420);
        break;
    case 1:
        c[1]++;
        break;
    }
}

/* A menu's state (D_005A4420; 0x48 bytes): its step and a frame count. */
typedef struct {
    u8 unk0;
    u8 unk1;            /* 0x01: the screen (D_0055FAF0) */
    u8 step;            /* 0x02 */
    u8 sub;             /* 0x03 */
    s8 unk4;            /* 0x04: which list (D_0055C080) */
    s8 unk5;            /* 0x05 */
    s16 unk6;           /* 0x06: the entry picked */
    s16 wait;           /* 0x08: frames left */
    u8 unkA[0xC - 0xA];
    s32 value;          /* 0x0C: the number shown (func_005562A0) */
    u8 unk10[2];
    s16 unk12;          /* 0x12: frames left (stops at 0) */
    u8 unk14[4];
    s32 low;            /* 0x18: value counts down to this */
    s32 rate;           /* 0x1C */
    u8 unk20[0x2D - 0x20];
    u8 cursor;          /* 0x2D: unk6's line among the ones shown */
    u8 first;           /* 0x2E: the first line shown */
    u8 lines;           /* 0x2F */
    u8 unk30[0x35 - 0x30];
    s8 unk35;           /* 0x35 */
    s8 unk36;           /* 0x36 */
    u8 unk37[0x3A - 0x37];
    u8 unk3A;           /* 0x3A */
    u8 unk3B;
    s32 music;          /* 0x3C: the menu's movie runs */
    s32 frames;         /* 0x40 */
    s32 paused;         /* 0x44 */
} MenuState;            /* 0x48 */

/* An entry of the records lists (0x14 bytes). */
typedef struct {
    s8 who;             /* 0x00: -1: all three */
    u8 unk1;
    u16 bit;            /* 0x02: its flag */
    u8 unk4[0x10 - 4];
    u16 id;             /* 0x10 */
    u8 unk12[2];
} RecordEntry;

typedef struct {
    u16 id;
    u16 unk2;
} RecordLine;

/* The system save, as far as the records use it. */
typedef struct {
    s32 value;          /* 0x0000 */
    u8 unk4[0x40F4 - 4];
    u32 seen[3][8];     /* 0x40F4: per character, a bit per record */
} RecordSave;

extern RecordSave D_00301D60;
extern u32 D_00305E54[][8];             /* D_00301D60.seen */
extern s32 D_003063E0[];                /* buttons pressed */
extern RecordEntry D_0055BEF0[];
extern RecordEntry *D_0055C080[];       /* per list */
extern RecordLine D_005A4080[];
extern void (*D_0055FAF0[])(u8 *s);     /* the screens' steps */
extern void (*D_0055FB80[])(MenuState *m);

void func_00552B80(void) {
    memset(D_005A4420, 0, sizeof(MenuState));
}

/* Steps of the menu's state machine. */
void func_00553040(MenuState *m) {
    m->step++;
    m->wait = 10;
}

void func_00553060(MenuState *m) {
    if (--m->wait <= 0) {
        m->step++;
    }
}

void func_00553680(MenuState *m) {
    m->step++;
    m->wait = 1;
    m->unk35 = 0;
}

void func_005536A0(MenuState *m) {
    if (--m->wait <= 0) {
        m->step++;
        m->sub = 0;
        m->unk5 = 1;
    }
}

void func_005539E0(MenuState *m) {
    if (--m->wait <= 0) {
        m->step = 3;
        m->unk36 = 0;
    }
}

void func_00553A10(MenuState *m) {
    if (--m->wait <= 0) {
        m->step++;
        m->sub = 0;
    }
}

void func_00554E70(MenuState *m) {
    if (m->unk12 != 0) {
        if (--m->unk12 <= 0) {
            m->unk12 = 0;
        }
    }
}

/* A menu's fade (bytes at 0x30): in (1) fades from black and holds, else fades out; 1 when it is done. */
typedef struct {
    u8 unk0[0x30];
    u8 state;           /* 0x30 */
    s8 hold;            /* 0x31 */
    s8 wait;            /* 0x32 */
    u8 alpha;           /* 0x33 */
    u8 unk34;
    u8 mode;            /* 0x35 */
} MenuFade;

u8 func_00555780(MenuFade *f, s32 in) {
    u8 done = 0;

    if (in) {
        switch (f->state) {
        case 0:
            f->state++;
            f->hold = 0;
            f->wait = 0;
            f->alpha = 0;
            f->mode = 1;
            func_001B6EF0(6);
            break;
        case 1:
            if (f->alpha >= 0xDF) {
                f->state++;
                f->alpha = 0xFF;
                f->mode = 0;
            } else {
                f->alpha += 0x20;
            }
            break;
        case 2:
            if (++f->wait >= 3) {
                f->state++;
                f->wait = 3;
            }
            break;
        case 3:
            if (++f->hold >= 4) {
                f->alpha = 0;
                done = 1;
            }
            break;
        }
    } else {
        switch (f->state) {
        case 0:
            f->state++;
            f->hold = 4;
            f->wait = 3;
            f->alpha = 0xFF;
            f->mode = 0;
            func_001B6EF0(5);
            break;
        case 1:
            if (--f->hold <= 0) {
                f->state++;
                f->hold = 0;
            }
            break;
        case 2:
            if (--f->wait <= 0) {
                f->state++;
                f->wait = 0;
                f->mode = 1;
            }
            break;
        case 3:
            if (f->alpha <= 0x40) {
                f->alpha = 0;
                done = 1;
                f->mode = 2;
            } else {
                f->alpha -= 0x20;
            }
            break;
        }
    }
    return done;
}

/* Draws n menu items like func_005578F0, with the title's fonts (D_00559690, textures from the demo work's list
   at 0x18; entry 2 is left out while its 0x15C is set). */
typedef struct {
    u8 unk0[0x18];
    s32 tex[(0x15C - 0x18) / 4]; /* 0x18 */
    s32 unk15C;         /* 0x15C */
} MenuWork;
extern MenuFont D_00559690[];

void func_0054BFF0(MenuText *t, s32 n, u32 color) {
    s32 tex;
    Box2D b;
    Sprite2D s;
    Sprite2D *sp;
    MenuFont *f;
    s32 i;
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *c;

    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    flSetRenderState(0x6C, 0);
    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], c = &b.c[0]; i < n; i++, t++) {
        if (t->kind == 0) {
            f = &D_00559690[t->id];
            sp = &s;
            if (((MenuWork *)D_0023BE40)->unk15C != 0 && t->id == 2) {
                continue;
            }
            tex = ((MenuWork *)D_0023BE40)->tex[f->tex];
            if (tex == 0) {
                continue;
            }
            func_001AE430(4, 5);
            flSetRenderState(0x63, 0x10000);
            flSetRenderState(0x6C, 0);
            func_0019CD60(1, &tex);
            flSetRenderState(4, tex);
            sp->x = t->x;
            sp->y = t->y;
            sp->w = t->w;
            sp->h = t->h;
            sp->color = color;
            if (t->flip) {
                sp->u0 = f->u + f->w - 1;
                sp->u1 = f->u;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            } else {
                sp->u0 = f->u;
                sp->u1 = f->u + f->w - 1;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            }
            func_001AAB10(sp);
        } else {
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
            net_flps0004(&b);
        }
    }
}

extern s8 *D_0023BE44;          /* the demo's page number */
extern MenuText D_0055A250[];
extern char *D_0023A780;        /* the page's heading */
void func_001B4300(s32 a);
void func_001B4320(s32 x, s32 y);
void func_001B4340(s32 a);
void func_001B4370(s32 a);
void func_001B4380(u32 color);
void func_001B43C0(char *s);
s32 strlen(const char *s);

#ifdef NON_MATCHING   /* the heading's centring puts its constant in another register (4 instructions) */
/* Draws the page's boxes (6 once past page 10, 15 before) and its heading centred. */
void func_0054CDD0(void) {
    MenuText *t;
    s32 i;

    t = D_0055A250;
    if (*D_0023BE44 > 10) {
        for (i = 0; i < 6; i++, t++) {
            func_0054BFF0(t, 1, -1);
        }
    } else {
        for (i = 0; i < 15; i++, t++) {
            func_0054BFF0(t, 1, -1);
        }
    }
    func_001B4340(-2);
    func_001B4300(0x18);
    func_001B4370(0);
    func_001B4380(0x80808080);
    func_001B4320((0x280 - strlen(D_0023A780) * 12) / 2, 0x32);
    func_001B43C0(D_0023A780);
}
#else
void func_0054CDD0(void);
#endif


/* Bit `bit` of player who's (-1: the first) two 256-bit sets. */
extern u32 D_00305DF4[][8];
extern u32 D_00305E54[][8];

/* 1 when who (-1: the first) has bit in D_00305DF4. */
s32 func_00554EC0(s8 who, u16 bit) {
    u8 w;
    u32 word;

    if (who == -1) {
        w = 0;
    } else {
        w = who;
    }
    word = D_00305DF4[w][(u32)bit >> 5];
    if (word & (1 << (bit & 0x1F))) {
        return 1;
    }
    return 0;
}

/* The same in D_00305E54 (the records seen). */
s32 func_00554F30(s8 who, u16 bit) {
    u8 w;
    u32 word;

    if (who == -1) {
        w = 0;
    } else {
        w = who;
    }
    word = D_00305E54[w][(u32)bit >> 5];
    if (word & (1 << (bit & 0x1F))) {
        return 1;
    }
    return 0;
}

/* Draws n boxes (the items' places) shaded with four corner colours. */
typedef struct {
    s16 r[4];           /* x0, y0, x1, y1 */
    u32 c[4];
} Box4;
void func_001AB0A0(Box4 *b);

void func_00557AF0(MenuText *t, s32 unused, s32 n, u32 c0, u32 c1, u32 c2, u32 c3) {
    Box4 b;
    s32 i;
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *p0;
    u32 *p1;
    u32 *p2;
    u32 *p3;

    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], p0 = &b.c[0], p1 = &b.c[1], p2 = &b.c[2], p3 = &b.c[3];
         i < n; i++, t++) {
        b.r[0] = t->x;
        *y0 = t->y;
        *x1 = b.r[0] + t->w;
        *y1 = *y0 + t->h;
        *p0 = c0;
        *p1 = c1;
        *p2 = c2;
        *p3 = c3;
        func_001AB0A0(&b);
    }
}

/* A white box at D_0055FBC0[k] that shrinks to its centre as f closes (a quarter of its width per hold
   step, a third of its height per wait step, 2 high at last), drawn in f's alpha. */
typedef struct {
    u16 x, y, w, h;
} MenuRect;
extern MenuRect D_0055FBC0[];

void func_00557790(MenuFade *f, u8 k);
#ifdef NON_MATCHING   /* register allocation and the width test's block order differ (the original keeps the width in a1 across both arms) */
void func_00557790(MenuFade *f, u8 k) {
    MenuText t;
    u16 cw;
    u16 ch;
    u16 w;
    u16 h;
    u16 x;
    u16 y;

    if (f->alpha != 0) {
        cw = D_0055FBC0[k].w;
        if (f->hold >= 4) {
            w = 0;
        } else {
            w = cw - (u16)(((u32)cw >> 2) * f->hold);
        }
        x = (u16)(((u32)cw >> 1) + D_0055FBC0[k].x) - ((u32)w >> 1);
        ch = D_0055FBC0[k].h;
        if (f->wait >= 3) {
            h = 2;
        } else {
            h = ch - (u16)(ch / 3 * f->wait);
        }
        y = (u16)(((u32)ch >> 1) + D_0055FBC0[k].y) - ((u32)h >> 1);
        t.w = w;
        t.x = x;
        t.h = h;
        t.y = y;
        t.id = 0;
        t.kind = 1;
        t.flip = 0;
        func_005578F0(&t, D_0055CA80, 1, (f->alpha << 24) | 0xFFFFFF);
    }
}
#endif

/* A list's scroll bar for page kind (0-4): its line count (0x158), the bar's share of 200 (13 lines show) and
   its step per line. */
typedef struct {
    u8 unk0[0x158];
    s32 lines;          /* 0x158 */
    u8 unk15C[0x170 - 0x15C];
    f32 bar;            /* 0x170 */
    f32 step;           /* 0x174 */
} MenuList;
s32 func_0054D8D0(void);
s32 func_0054E0C0(void);
s32 func_0054DC10(void);
s32 func_0054E2F0(void);
s32 func_0054EE40(void);

void func_00551D20(MenuList *l, s32 kind) {
    s32 n;
    f32 r;

    switch (kind) {
    case 0:
        n = func_0054D8D0();
        break;
    case 1:
        n = func_0054E0C0();
        break;
    case 2:
        n = func_0054DC10();
        break;
    case 3:
        n = func_0054E2F0();
        break;
    case 4:
        n = func_0054EE40();
        break;
    }
    if (n <= 13) {
        r = 0.0f;
    } else {
        r = 13.0f / n;
    }
    if (n - 13 <= 0) {
        l->bar = 200.0f;
        l->step = 0.0f;
    } else {
        l->bar = 200.0f * r;
        l->step = (200.0f - l->bar) / ((f32)(n - 1) - 12.0f);
    }
    l->lines = (s16)n;
}

/* A list's scroll bar: n = shown - total lines (at least 1) pieces of text 103, 8 apart, from y plus pos's
   share of the free height. */

void func_00557510(void *w, s16 x, s16 y, s16 shown, s16 total, s16 pos, s16 height) {
    MenuText t = D_0055CE00[103];
    s16 n;
    s16 i;
    s16 *ty;

    t.x = x;
    n = shown - total;
    if (n <= 0) {
        n = 1;
    }
    ty = &t.y;
    *ty = pos * ((f32)(height - n * 8) / total);
    *ty += y;
    for (i = 0; i < n; i++) {
        func_005578F0(&t, D_0055CA80, 1, -1);
        *ty += 8;
    }
}

/* The same for the second set of pages. */
s32 func_0054F660(void);
s32 func_0054FE50(void);
s32 func_0054F9A0(void);
s32 func_00550080(void);
s32 func_00551500(void);

void func_00551E50(MenuList *l, s32 kind) {
    s32 n;
    f32 r;

    switch (kind) {
    case 0:
        n = func_0054F660();
        break;
    case 1:
        n = func_0054FE50();
        break;
    case 2:
        n = func_0054F9A0();
        break;
    case 3:
        n = func_00550080();
        break;
    case 4:
        n = func_00551500();
        break;
    }
    if (n <= 13) {
        r = 0.0f;
    } else {
        r = 13.0f / n;
    }
    if (n - 13 <= 0) {
        l->bar = 200.0f;
        l->step = 0.0f;
    } else {
        l->bar = 200.0f * r;
        l->step = (200.0f - l->bar) / ((f32)(n - 1) - 12.0f);
    }
    l->lines = (s16)n;
}

/* A menu screen's step: fades in (state 0x30), then goes on. */
void func_005536E0(MenuState *m) {
    if (m->sub == 0) {
        m->sub++;
        ((MenuFade *)m)->state = 0;
    }
    if (func_00555780((MenuFade *)m, 0)) {
        m->step++;
        m->sub = 0;
    }
}

/* Fades out, then resets the cursor. */
void func_00553A50(MenuState *m) {
    if (m->sub == 0) {
        m->sub++;
        ((MenuFade *)m)->state = 0;
    }
    if (func_00555780((MenuFade *)m, 1)) {
        func_00554EA0((u8 *)m);
    }
}

extern MenuText D_0055D3E8[];

/* The help line: three texts and three button pictures. */
void func_00557480(void) {
    func_005578F0(D_0055D3E8, D_0055CA80, 3, -1);
    func_001B3720(0, 0xC8, 0x1A8, 1, 0x12, D_0055FAA0[15]);
    func_001B3720(0, 0x160, 0x1A8, 1, 0x12, D_0055FAA0[16]);
    func_001B3720(0, 0x1B8, 0x1A8, 1, 0x12, D_0055FAA0[17]);
}

void func_001B89B0(void);
void func_001ACCC0(s32 a, s32 b, s32 c);
void func_001B3920(void);
void func_001BA7A0(s32 n);
void func_0034AB10(void);
void func_0034ABE0(void);
void func_005549E0(void);
void func_00555050(MenuState *m);
void func_00555160(MenuState *m, s32 up);
void func_00555B30(MenuState *m);
void func_00556360(MenuState *m);
void func_005566C0(MenuState *m);
void func_00554FA0(s8 who, u16 bit);
void func_00557790(MenuFade *f, u8 k);
s32 func_00554F30(s8 who, u16 bit);

/* Runs the screen's step, and while it shows the records (screens 2-7) restarts the movie every 30 minutes. */
void func_00552C10(u8 *s) {
    MenuState *m = (MenuState *)s;

    func_00554E70(m);
    D_0055FAF0[m->unk1](s);
    if (m->unk1 >= 2 && m->unk1 < 8) {
        if (m->music) {
            m->frames++;
            if (!m->paused) {
                if (m->frames >= 0x1A5E0) {
                    func_0034ABE0();
                    m->paused = 1;
                }
            } else if (m->frames >= 0x1A5EA) {
                func_0034AB10();
                m->frames = 0;
                m->paused = 0;
            }
        } else {
            m->frames = 0;
            m->paused = 0;
        }
    }
}

/* Screen 0: starts the records: 30 frames, the save's number, sound and movie. */
void func_00552CF0(MenuState *m) {
    m->unk1++;
    m->wait = 30;
    m->unk3A = 0;
    m->value = D_00301D60.value;
    func_001B89B0();
    func_001ACCC0(0, 0x43, 0);
    func_001B3920();
    func_001BA7A0(8);
    func_0034AB10();
    m->music = 1;
    m->frames = 0;
}

/* Screen 1: draws while the wait runs. */
void func_00552D70(MenuState *m) {
    if (--m->wait <= 0) {
        m->unk1++;
    }
    func_00555990(m);
    func_00555B30(m);
    func_005562A0((MenuNum *)m);
    func_001BA7A0(8);
}

void func_00553600(MenuState *m) {
    D_0055FB80[m->step](m);
    func_00555990(m);
    func_00555B30(m);
    func_005562A0((MenuNum *)m);
    if (m->step >= 2) {
        func_00556360(m);
        func_00557790((MenuFade *)m, 0);
    }
}

/* Counts value down to low (button 0x20 at once); then marks the record picked as seen. */
void func_00553920(MenuState *m) {
    RecordEntry *e;

    if ((m->value -= m->rate) <= m->low || (D_003063E0[0] & 0x20)) {
        m->step = 6;
        m->wait = 10;
        D_00301D60.value = m->low;
        m->value = m->low;
        /* match: the address as integers keeps the original's operand order. */
        e = (RecordEntry *)((s32)D_0055C080[m->unk4] + m->unk6 * (s32)sizeof(RecordEntry));
        func_00554FA0(e->who, e->bit);
        m->unk3A = 1;
    }
    func_001B6EF0(3);
}

/* The records list: up (8) and down (4) move, 0x10 goes back. */
void func_00553AA0(MenuState *m) {
    switch (m->step) {
    case 0:
        m->step++;
        func_00555050(m);
        break;
    case 1:
        if (D_003063E0[0] & 8) {
            func_001B6EF0(4);
            func_00555160(m, 0);
        } else if (D_003063E0[0] & 4) {
            func_001B6EF0(4);
            func_00555160(m, 1);
        } else if (D_003063E0[0] & 0x10) {
            func_001B6EF0(7);
            func_00554EA0((u8 *)m);
        }
        break;
    }
    func_005566C0(m);
}

/* Marks record bit as seen by who (-1: all three). */
#ifdef NON_MATCHING   /* the single character branch computes the address in another order */
void func_00554FA0(s8 who, u16 bit) {
    u16 i;

    if (who == -1) {
        for (i = 0; i < 3; i++) {
            D_00301D60.seen[i][(u32)bit >> 5] |= 1 << (bit & 0x1F);
        }
    } else {
        D_00305E54[who][(u32)bit >> 5] |= 1 << (bit & 0x1F);
    }
}
#endif

/* Lists the unlocked entries of D_0055BEF0 and places the cursor on unk6, four lines shown. */
#ifdef NON_MATCHING   /* func_00554F30 is static in the original; its other callers are still asm */
void func_005556A0(MenuState *m) {
    u16 i;
    u16 n;

    m->cursor = 0;
    for (n = 0, i = 0; i < 16; i++) {
        if (func_00554F30(D_0055BEF0[i].who, D_0055BEF0[i].bit)) {
            D_005A4080[n].id = D_0055BEF0[i].id;
            D_005A4080[n].unk2 = 0;
            if (i == m->unk6) {
                m->cursor = n;
            }
            n++;
        }
    }
    m->lines = n;
    if (n < 4) {
        m->first = 0;
    } else if (n - m->cursor < 4) {
        m->first = n - 4;
    } else {
        m->first = m->cursor;
    }
}
#endif
