/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"
#include "collection.h"

extern s32 D_0024B080;
extern u8 D_00312758[];
extern s32 D_0024B084;
extern s32 D_0024B08C;
extern s32 D_00565540[];
extern s32 D_005658CE[];
extern s32 D_00568480[];
extern s32 D_00568AB0[];
extern s32 D_00568AC4[];
s32 f2_func_00549AC0();
s32 flSetRenderState(s32, s32);
s32 func_0019CD60(s32, s32 *);
s32 func_001AAB10(s32 *);
s32 func_001AD420(s32);
s32 func_001AD470();
s32 func_001ADD90(s32);
s32 func_001AE290();
s32 func_001AE430(s32, s32);
s32 func_001AE8E0(s32);
s32 func_001AECB0(s32 *);
s32 func_001B39B0(s32);
s32 func_001B4300(s32);
s32 func_001B4320(s32, s32);
s32 func_001B4340(s32);
s32 func_001B4370(s32);
s32 func_001B4380(s32);
s32 func_001B6980(s32);
s32 func_001B9140(s32);
s32 func_001BA870();
s32 func_00349E20();
s32 func_005403B0(s32);
s32 func_00542F70(s32);
extern s32 func_00543C40[];
extern s32 func_005442B0[];
s32 func_00549A70();
void func_0054BDB0();
s32 func_0054D8C0(s32);
s32 func_0054D8F0(s32);
s32 func_0054D910(s32);
extern s32 func_00553420[];
extern s32 func_00554870[];
extern s32 func_00557110[];
extern s32 func_00557DC0[];
s32 func_1B5090(s32);
s32 func_1DAC60();
s32 func_34E0C0();
s32 measure_text_width(s32);
s32 memset(s32, s32, s32);
s32 rescache_lookup_current(s32);

void func_00544250(s32 arg0);
void func_00544650(void *arg0);
void func_00544670(void *arg0);
void func_005447C0(void *arg0);
void func_00549B70(s32 arg0, s32 arg1, s32 arg2);
void func_0054B0A0(void);
void func_0054D970(u32 arg0);
void func_0054F1C0(void *arg0);
void func_0054F1E0(void *arg0);
void func_0054F210(void *arg0);
void func_0054F3D0(void);
void func_0054FAA0(void);
s32 func_005516E0(s32 arg0);
s32 func_00551810(void);
s32 func_00551830(void);
void func_005518F0(void *arg0, void *arg1, s32 arg2);
void func_00552B50(void *arg0);
void func_00552B70(void *arg0);
void func_00552B90(void *arg0);
void func_00552BB0(void *arg0);
void func_00552BD0(void *arg0);
void func_00552C60(void *arg0);
void func_00552C80(s32 arg0);
void func_0055ADA0(void *arg0);
void func_0055ADB0(void *arg0);
void func_0055ADC0(u8 *arg0);
void func_0055AF40(void *arg0);
void func_0055BAE0(void);
void func_0055C2F0(void);
void func_0055F720(void);

void func_00544250(s32 arg0) {
    func_001B39B0(6);
    func_1DAC60();
    func_001AECB0(func_005442B0);
    func_001AECB0(func_00543C40);
    func_001BA870();
    func_005403B0(arg0);
}

void func_00544650(void *arg0) {
    *(s32 *)((u8 *)arg0 + 4) = 4;
    *(s32 *)((u8 *)arg0 + 8) = 0;
    *(s32 *)((u8 *)arg0 + 0xC) = 0;
}

void func_00544670(void *arg0) {
    *(s32 *)((u8 *)arg0 + 4) = 5;
    *(s32 *)((u8 *)arg0 + 8) = 0;
    *(s32 *)((u8 *)arg0 + 0xC) = 0;
}

void func_005447C0(void *arg0) {
    *(s32 *)((u8 *)arg0 + 4) = 2;
    *(s32 *)((u8 *)arg0 + 8) = 2;
    *(s32 *)((u8 *)arg0 + 0xC) = 0;
}

void func_00549B70(s32 arg0, s32 arg1, s32 arg2) {
    if (arg2 == 1) {
        func_00549A70();
        return;
    }
    f2_func_00549AC0();
}

void func_0054B0A0(void) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_a0;
    s32 var_v1;

    func_0054BDB0(D_005658CE, D_00565540, 5, -1);
    func_001B4340(-2);
    func_001B4370(0);
    func_001B4380(0x80808080);
    func_001B4300(0x18);
    temp_v0 = measure_text_width(D_00568480[0]) * 0x18;
    var_v1 = temp_v0 >> 1;
    if (temp_v0 < 0) {
        var_v1 = (s32) (temp_v0 + 1) >> 1;
    }
    temp_v0_2 = 0x280 - var_v1;
    var_a0 = temp_v0_2 >> 1;
    if (temp_v0_2 < 0) {
        var_a0 = (s32) (temp_v0_2 + 1) >> 1;
    }
    func_001B4320(var_a0, 0x2A);
    func_1B5090(D_00568480[0]);
}

void func_0054D970(u32 arg0) {
    switch (arg0) {
    case 0:
        func_0054D8C0(2);
        return;
    case 1:
        func_0054D8C0(3);
        return;
    case 2:
        func_0054D8F0(4);
        return;
    case 3:
        func_0054D8F0(1);
        return;
    case 4:
        func_0054D8F0(8);
        return;
    case 5:
        func_0054D910(6);
        return;
    case 6:
        func_0054D910(7);
        return;
    case 7:
        func_0054D910(8);
        return;
    case 8:
        func_0054D910(9);
        return;
    case 9:
        func_0054D910(0xA);
        return;
    case 10:
        func_0054D910(0xB);
        /* fallthrough */
    default:
        return;
    }
}

void func_0054F1C0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 3;
    *(s8 *)((u8 *)arg0 + 2) = 0;
    *(s8 *)((u8 *)arg0 + 3) = 0;
    *(s16 *)((u8 *)arg0 + 8) = 0;
    *(s16 *)((u8 *)arg0 + 0xA) = 0;
    *(s32 *)((u8 *)arg0 + 0x60) = 0;
}

void func_0054F1E0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 1;
    *(s8 *)((u8 *)arg0 + 2) = 0;
    *(s8 *)((u8 *)arg0 + 3) = 0;
    *(s16 *)((u8 *)arg0 + 8) = 0;
    *(s16 *)((u8 *)arg0 + 0xA) = 0;
    *(s32 *)((u8 *)arg0 + 0x60) = 0;
    *(s32 *)((u8 *)arg0 + 0x5C) = 0;
}

void func_0054F210(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 2;
    *(s8 *)((u8 *)arg0 + 2) = 0;
    *(s8 *)((u8 *)arg0 + 3) = 0;
    *(s16 *)((u8 *)arg0 + 8) = 0;
    *(s16 *)((u8 *)arg0 + 0xA) = 0;
    *(s32 *)((u8 *)arg0 + 0x60) = 0;
}

void func_0054F3D0(void) {
    s32 sp1C;

    sp1C = rescache_lookup_current(0xB);
    if (sp1C != 0) {
        func_001AE290();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        func_0019CD60(1, &sp1C);
        flSetRenderState(4, sp1C);
        func_001AE430(4, 5);
        func_001AAB10(D_00568AB0);
        func_001AAB10(D_00568AC4);
    }
}

void func_0054FAA0(void) {
    if (func_001B6980(0xE) == 0) {
        func_34E0C0();
    }
}

/* The sum of the eight counters at 0x8B40. */
s32 func_00552060(u8 *w) {
    s32 sum = 0;
    s32 i;

    for (i = 0; i < 8; i++) {
        sum += *(s32 *)(w + i * 4 + 0x8B40);
    }
    return sum;
}

/* Bit `bit` of row `row` of a bit table (0x964 bytes a row). */
s32 func_00551690(s32 row, s32 bit) {
    u32 w = ((u32 *)(D_00312758 + row * 0x964))[bit >> 5];

    return w & (1 << (bit % 32));
}

s32 func_005516E0(s32 arg0) {
    return *(u8 *)0x311D55 & (1 << arg0);
}

s32 func_00551810(void) {
    return *(u8 *)0x311D53 & 1;
}

s32 func_00551830(void) {
    return *(u8 *)0x311D53 & 4;
}

void func_005518F0(void *arg0, void *arg1, s32 arg2) {
    *(s32 *)((u8 *)arg0 + 0x30) = (s32) *(u8 *)((u8 *)arg1 + 0);
    *(s32 *)((u8 *)arg0 + 0x34) = (s32) *(u8 *)((u8 *)arg1 + 1);
    *(s16 *)((u8 *)arg0 + 0x38) = (s16) *(u8 *)((u8 *)arg1 + 2);
    *(s16 *)((u8 *)arg0 + 0x3A) = (s16) *(u8 *)((u8 *)arg1 + 3);
    *(s16 *)((u8 *)arg0 + 0x20) = (s16) *(s16 *)((u8 *)arg1 + 4);
    *(s16 *)((u8 *)arg0 + 0x22) = (s16) *(s16 *)((u8 *)arg1 + 6);
    *(s16 *)((u8 *)arg0 + 0x24) = (s16) *(s16 *)((u8 *)arg1 + 8);
    *(s16 *)((u8 *)arg0 + 0x26) = (s16) *(s16 *)((u8 *)arg1 + 0xA);
    *(s16 *)((u8 *)arg0 + 0x28) = (s16) *(s16 *)((u8 *)arg1 + 0xC);
    *(s16 *)((u8 *)arg0 + 0x2A) = (s16) *(s16 *)((u8 *)arg1 + 0xE);
    *(s16 *)((u8 *)arg0 + 0x2C) = (s16) *(s16 *)((u8 *)arg1 + 0x10);
    *(s16 *)((u8 *)arg0 + 0x2E) = (s16) *(s16 *)((u8 *)arg1 + 0x12);
    *(s16 *)((u8 *)arg0 + 0x3C) = (s16) *(s16 *)((u8 *)arg0 + 0x20);
    *(s16 *)((u8 *)arg0 + 0x3E) = (s16) *(s16 *)((u8 *)arg0 + 0x22);
    *(s16 *)((u8 *)arg0 + 0x40) = (s16) *(s16 *)((u8 *)arg0 + 0x24);
    *(s16 *)((u8 *)arg0 + 0x42) = (s16) *(s16 *)((u8 *)arg0 + 0x26);
    *(s32 *)((u8 *)arg0 + 0x44) = arg2;
}

void func_00552B50(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 8;
    *(s8 *)((u8 *)arg0 + 9) = 0;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
}

void func_00552B70(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 9;
    *(s8 *)((u8 *)arg0 + 9) = 0;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
}

void func_00552B90(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 0xA;
    *(s8 *)((u8 *)arg0 + 9) = 0;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
}

void func_00552BB0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 0xB;
    *(s8 *)((u8 *)arg0 + 9) = 0;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
}

void func_00552BD0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 0xC;
    *(s8 *)((u8 *)arg0 + 9) = 0;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
}

void func_00552C60(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 0xF;
    *(s8 *)((u8 *)arg0 + 9) = 0;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
}

void func_00552C80(s32 arg0) {
    func_001AECB0(func_00553420);
    func_001AECB0(func_00554870);
    func_001AECB0(func_00557110);
    func_001AECB0(func_00557DC0);
    func_001B9140(3);
    func_001BA870();
    func_00542F70(arg0);
}

void func_0055ADA0(void *arg0) {
    *(s16 *)((u8 *)arg0 + 0x22A2) = 0;
}

void func_0055ADB0(void *arg0) {
    *(s16 *)((u8 *)arg0 + 0x22A2) = 1;
}

void func_0055ADC0(u8 *arg0) {
    s32 var_a2;
    u8 *var_a1;

    var_a1 = arg0 + 0x3DA0;
    var_a2 = 0x39;
    do {
        var_a2 += 1;
        *(s16 *)((u8 *)var_a1 + 2) = 0;
        var_a1 += 0x48;
    } while (var_a2 < 0x5E);
    *(s16 *)((u8 *)arg0 + 0x4B6A) = 0;
}

void func_0055AF40(void *arg0) {
    *(s16 *)((u8 *)arg0 + 0x453A) = 0;
}

void func_0055BAE0(void) {
    s32 temp_s0;

    func_001AE8E0(0);
    temp_s0 = *(s32 *)0x31381C;
    memset(temp_s0, 0, 0xAD00);
    D_0024B080 = temp_s0;
}

void func_0055C2F0(void) {
    s32 temp_v1;

    temp_v1 = D_0024B084;
    if (temp_v1 == 2) {
        func_001AD420(0);
    } else if (temp_v1 != 0) {
        D_0024B084 = 0;
        func_001ADD90(0);
    }
    func_00349E20();
}

void func_0055F720(void) {
    D_0024B08C = 0;
    func_001AD470();
    func_001B39B0(6);
}

typedef struct {
    s16 r[4];           /* x0, y0, x1, y1 */
    u32 c[4];
} Box4;
void func_001AB0A0(Box4 *b);

/* Draws n boxes (the items' places) shaded with four corner colours. */
void func_00557AF0(MenuText2 *t, s32 unused, s32 n, u32 c0, u32 c1, u32 c2, u32 c3) {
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

/* File 2's take on File 1's title menu drawing (demo_menu.c func_0054BFF0): fonts D_0056A160, textures from
   the demo work's list at 0x20, entry 0x3B left out, and bilinear filtering (state 0x63) only for pictures
   drawn at their own width (the id ranges the test names can never all hold). */
typedef struct {
    s16 id;             /* 0x0: the picture (font entry) */
    s8 kind;            /* 0x2: 0 a picture, else a filled box */
    s8 flip;            /* 0x3: mirrored */
    s16 x;              /* 0x4 */
    s16 y;              /* 0x6 */
    s16 w;              /* 0x8 */
    s16 h;              /* 0xA */
} MenuText;

typedef struct {
    s32 tex;            /* 0x0 */
    u16 u, v, w, h;     /* 0x4 */
} MenuFont;

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} Sprite2D;

typedef struct {
    s16 r[4];
    u32 c[1];
} Box2D;

typedef struct {
    u8 unk0[0x20];
    s32 tex[1];         /* 0x20 */
} MenuWork2;

extern MenuFont D_0056A160[];
void net_flps0004(Box2D *b);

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
            f = &D_0056A160[t->id];
            sp = &s;
            if (t->id == 0x3B) {
                continue;
            }
            tex = ((MenuWork2 *)D_0024B08C)->tex[f->tex];
            if (tex == 0) {
                continue;
            }
            func_001AE430(4, 5);
            if (t->w != f->w && t->id < 3 && t->id > 5 && t->id < 0x17 && t->id > 0x1D) {
                flSetRenderState(0x63, 0);
            } else {
                flSetRenderState(0x63, 0x10000);
            }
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
            func_001AAB10((s32 *)sp);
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

void func_0054E4B0(Box2D *b, s32 d);

/* File 2's func_005578F0: n items of 0xE bytes, pictures from font, plain boxes (kind 1) or boxes drawn by
   func_0054E4B0 (kind 2), then bilinear filtering back on. */
void func_0054BDB0(MenuText2 *t, MenuFont *font, s32 n, u32 color) {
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
        switch (t->kind) {
        case 0:
            sp = &s;
            f = &font[t->id];
            tex = rescache_lookup_current(f->tex + 0x2600);
            if (tex == 0) {
                break;
            }
            func_001AE430(4, 5);
            flSetRenderState(0x63, 0);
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
            func_001AAB10((s32 *)sp);
            break;
        case 1:
            func_001AE430(4, 5);
            flSetRenderState(0x6C, 0);
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
            net_flps0004(&b);
            break;
        case 2:
            func_001AE430(4, 1);
            flSetRenderState(0x6C, 1);
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
            func_0054E4B0(&b, -16);
            break;
        }
    }
    flSetRenderState(0x63, 0x10000);
}

/* func_0054BDB0 with the font's texture ids as given (not from 0x2600). */
void func_0054C050(MenuText2 *t, MenuFont *font, s32 n, u32 color) {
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
        switch (t->kind) {
        case 0:
            sp = &s;
            f = &font[t->id];
            tex = rescache_lookup_current(f->tex);
            if (tex == 0) {
                break;
            }
            func_001AE430(4, 5);
            flSetRenderState(0x6C, 0);
            flSetRenderState(0x63, 0);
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
            func_001AAB10((s32 *)sp);
            break;
        case 1:
            func_001AE430(4, 5);
            flSetRenderState(0x6C, 0);
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
            net_flps0004(&b);
            break;
        case 2:
            func_001AE430(4, 1);
            flSetRenderState(0x6C, 1);
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
            func_0054E4B0(&b, -16);
            break;
        }
    }
    flSetRenderState(0x63, 0x10000);
}
