// cc: mwcps2-3.0b38-030307 -O3 -str readonly
#include "common.h"
#include "game.h"

/* SINGLE.BIN: the offline mode's text screen (a chapter list, the chapter's pages of text and what has been
   collected), drawn with 2D sprites. Its work (0x320 bytes) is D_0023C268. */

typedef struct {
    u8 state;           /* 0x00 */
    u8 step;            /* 0x01 */
    u8 sub;             /* 0x02 */
    u8 unk3;
    u8 unk4;            /* 0x04 */
    u8 unk5[3];
    u16 pressed;        /* 0x08: buttons pressed */
    u16 repeat;         /* 0x0A: buttons repeating */
    u32 tex[0x10];      /* 0x0C: the screen's textures */
    char (*text)[0x40][0x40]; /* 0x4C: the chapters' lines (0x40 bytes each, 0x40 a chapter), inverted */
    char line[0x40];    /* 0x50: one of them, readable */
    u8 *unk90;          /* 0x90 */
    u8 unk94[0xB4 - 0x94];
    char (*notes)[0x100]; /* 0xB4: the notes, inverted */
    s32 nitems;         /* 0xB8 */
    s32 top;            /* 0xBC: the first item shown */
    s32 items[0x40];    /* 0xC0 */
    s32 hours;          /* 0x1C0: the play time */
    s32 minutes;        /* 0x1C4 */
    s32 seconds;        /* 0x1C8 */
    s32 chapter;        /* 0x1CC */
    s32 found[0x10];    /* 0x1D0: per note: -1 not collected */
    s32 nfound;         /* 0x210 */
    s32 note;           /* 0x214: the note shown */
    char buf[0x100];    /* 0x218: a note, readable */
    s32 timer;          /* 0x318 */
    u16 anim;           /* 0x31C */
    s16 wait;           /* 0x31E */
} SglText;              /* 0x320 */

/* A 2D sprite (12 bytes): its picture, or (kind not 0) a plain box (as GAME.BIN's, gametask.c). */
typedef struct {
    s16 id;
    s8 kind;
    s8 flip;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} SglSprite;

typedef struct {
    s32 tex;            /* 0x0: in SglText.tex */
    u16 u;
    u16 v;
    u16 w;
    u16 h;
} SglPicture;

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} SpriteQuad;

typedef struct {
    s16 x0, y0, x1, y1;
    u32 color;
} SpriteBox;

/* D_00358F00's entry (as GAME.BIN's, gametask.c). */
typedef struct {
    u16 id;
    u8 unk2[10];
} Entry358F00;

#ifdef VERSION_F2
#define NOTES 17
#else
#define NOTES 15
#endif

extern SglText *D_0023C268;
extern SglPicture D_0083A2A0[];
extern SglSprite D_0083A880[];
extern SglSprite D_0083A898[];
extern Entry358F00 D_00358F00[];        /* ends with id 999 */

u32 strlen(const char *s);
void func_001AE430(s32 a, s32 b);
void flSetRenderState(s32 state, u32 value);
void func_0019CD60(s32 n, u32 *tex);
void func_001AAB10(SpriteQuad *q);
void net_flps0004(SpriteBox *b);
void func_00838260(SglSprite *s, s32 n, u32 color, s32 opaque);
void func_00838490(SglSprite *s, SglPicture *pic, s32 n, u32 color, s32 opaque);
extern u8 *D_003065DC[];            /* (Options) work buffer */
extern SglText *D_003065F4[];       /* (Options) work memory */
extern u8 *D_003065FC[];            /* (Options) work memory */
extern s32 D_0083B010[];            /* where each picture is in result.tex */
extern u8 D_0048BF88[];
extern u8 D_0048C00C[];
extern u8 D_0048C00D[];
extern u8 D_0048C00E[];
extern u8 D_0048C02A[];
extern char D_0083B600[];           /* "data\rom\scene\pit_tex\result.tex" */
extern char D_0083B630[];           /* "data\rom\scene\item_msg\evelist.dat" */
extern char D_0083B660[];           /* "data\rom\scene\item_msg\spitem.dat" */
extern char D_0083B690[];           /* "data\rom\scene\item_msg\newfact.dat" */
extern SglSprite D_0083ABB8[];
extern SglSprite D_0083AF00[];
extern SglSprite D_0083AF0C[];

void *memset(void *p, s32 c, u32 n);
void func_001D0440(s32 base);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 byNumber);
void lz_decompress_halfwords(u8 *src, u8 *dst);
void rescache_alloc_load_variantA(s32 id, u32 addr);
s32 rescache_lookup_current(s32 id);
void func_006AB4E0(s32 which);
void func_001D6CF0(void);
void func_0034BBC0(s32 a);
void func_006B9420(void);
void func_001B4300(s32 size);
void func_001B4320(s32 x, s32 y);
void func_001B4340(s32 z);
void func_001B4370(s32 clut);
void func_001B4380(u32 color);
void func_001B43C0(char *s);
char *func_008381D0(s32 k);

/* Loads the screen's six pictures (result.tex). */
/* match: the unpack buffer's address as integer arithmetic. */
void func_00836E80(void) {
    u8 *buf;
    u8 *unpacked;
    u32 *t;
    s32 i;

    func_001D0440(0x2600);
    buf = D_003065DC[0];
    unpacked = (u8 *)((u32)buf + 0x100000);
    if (gfx_decode_image_dispatch(D_0083B600, buf, 1, 0) != 0) {
        lz_decompress_halfwords(buf, unpacked);
        for (t = D_0023C268->tex, i = 0; i < 6; i++, t++) {
            rescache_alloc_load_variantA(i + 0x2600, (u32)(unpacked + D_0083B010[i]));
            *t = rescache_lookup_current(i + 0x2600);
        }
        D_0048C00E[0] = 0;
        D_0048C00C[0] = 0;
        D_0048C00D[0] = 0;
        D_0048BF88[0] = 0;
        D_0048C02A[0] = 0;
        func_006AB4E0(0);
    }
}

/* Sets the screen up: its work, pictures and the three message files. */
void func_00836F70(void) {
    s32 n;

    D_0023C268 = D_003065F4[0];
    memset(D_0023C268, 0, sizeof(SglText));
    func_00836E80();
    D_0023C268->text = (void *)D_003065FC[0];
    n = gfx_decode_image_dispatch(D_0083B630, D_0023C268->text, 1, 0);
    D_0023C268->unk90 = (u8 *)D_0023C268->text + n;
    n = gfx_decode_image_dispatch(D_0083B660, D_0023C268->unk90, 1, 0);
    D_0023C268->notes = (void *)(D_0023C268->unk90 + n);
    gfx_decode_image_dispatch(D_0083B690, D_0023C268->notes, 1, 0);
    func_001D6CF0();
    func_0034BBC0(1);
}

typedef struct {
    s16 x;
    s16 y;
} SglPos;

extern SglSprite D_0083A840[];          /* per chapter, its title */
extern SglSprite D_0083A8B0[];
extern SglSprite D_0083AC30[];
extern SglSprite D_0083AC48[];
extern SglSprite D_0083AC90[];
extern SglSprite D_0083AEA0[];          /* the arrow up */
extern SglSprite D_0083AEAC[];          /* and down */
extern SglPos D_0083AEC0[];             /* text places: the item share, five items, six facts */
extern u32 D_0023B9A0;
extern u32 D_0023B9A4;
extern u8 D_0048AEA9[];                 /* facts collected */
extern u16 D_0048AC10[];
extern char D_0083B760[];               /* the item share's format */
void func_00838710(void);
u8 func_0034D570(void);
char *func_006AB9D0(u16 id);
char *func_00837FF0(s32 chapter, s32 line);
s32 sprintf(char *s, const char *fmt, ...);

/* Draws the results screen: its pictures, the share of items found, the five items from the top one
   with the arrows, and the new facts. */
void func_00837D00(void) {
    s32 i;
    s32 place;           /* in D_0083AEC0 */
    s32 x;
    s32 y;
    s32 end;
    s32 factPlace;
    char buf[0x100];
    s32 k;              /* an item, then a fact's index */
    char *line;
    s32 chapter;

    /* match: this declaration order. */
    flSetRenderState(0x6C, 0);
    func_00838260(D_0083ABB8, 1, 0x30000060, 0);
    func_006B9420();
    flSetRenderState(0x6C, 0);
    func_00838260(D_0083ABB8, 1, 0, 0);
    func_00838260(D_0083A8B0, 0x16, 0xFFFFFFFF, 0);
    func_00838260(&D_0083A840[D_0023C268->chapter], 1, 0xFFFFFFFF, 1);
    func_00838260(D_0083AC30, 2, D_0023B9A0, 0);
    func_00838260(D_0083AC48, 6, D_0023B9A4, 0);
    func_00838260(D_0083AC90, 0x2C, 0xFFFFFFFF, 0);
    func_00838710();
    func_001B4340(-2);
    func_001B4380(0x80808080);
    func_001B4300(0x14);
    func_001B4370(0);
    sprintf(buf, D_0083B760, func_0034D570());
    func_001B4320(D_0083AEC0[0].x, D_0083AEC0[0].y);
    func_001B43C0(buf);
    func_001B4300(0x12);
    i = D_0023C268->top;
    chapter = D_0023C268->chapter;
    for (place = 1, end = i + 5; i < end; place++, i++) {
        k = D_0023C268->items[i];
        if (k == -1) {
            break;
        }
        x = D_0083AEC0[place].x;
        y = D_0083AEC0[place].y;
        line = func_00837FF0(chapter, k);
        func_001B4320(x, y);
        func_001B43C0(line);
    }
    if (D_0023C268->top != 0) {
        func_00838260(D_0083AEA0, 1, 0xFFFFFFFF, 0);
    }
    if (D_0023C268->top + 5 < D_0023C268->nitems) {
        func_00838260(D_0083AEAC, 1, 0xFFFFFFFF, 0);
    }
    func_001B4300(0x10);
    for (factPlace = 6, k = 0; k < D_0048AEA9[0]; factPlace++, k++) {
        func_001B4320(D_0083AEC0[factPlace].x, D_0083AEC0[factPlace].y);
        func_001B43C0(func_006AB9D0(D_0048AC10[0x11F2 / 2 + k]));
    }
    flSetRenderState(0x6C, 1);
}

/* Line of chapter, decoded into the work's line buffer. */
char *func_00837FF0(s32 chapter, s32 line) {
    /* match: the offsets taken first and added to the pointer in turn give the original's registers. */
    s32 off = line * 0x40;
    s32 base = chapter * 0x1000;
    char *src = (char *)D_0023C268->text;
    char *dst = D_0023C268->line;
    s32 n;
    s32 i;
    src += base;
    src += off;
    n = strlen(src);

    for (i = 0; i < n; i++) {
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
    return D_0023C268->line;
}

/* The x that centres n characters (10 wide) on the 0x280 wide screen. */
static inline s32 Centred(s32 n) {
    return (0x280 - n * 10) / 2;
}

/* Draws the note shown, centred line by line. */
void func_00838070(void) {
    char line[0x100];
    s32 y;
    char *s;
    s32 n;

    flSetRenderState(0x6C, 0);
    func_00838260(D_0083ABB8, 1, 0x30000060, 0);
    func_00838260(D_0083AF00, 1, 0xFFFFFFFF, 0);
    func_006B9420();
    flSetRenderState(0x6C, 0);
    func_00838260(D_0083ABB8, 1, 0, 0);
    func_00838260(D_0083AF0C, 0x15, 0xFFFFFFFF, 0);
    func_001B4340(-2);
    func_001B4380(0x80808080);
    func_001B4300(0x14);
    func_001B4370(0);
    y = 0x90;
    for (s = func_008381D0(D_0023C268->note), n = 0; *s != 0; s++) {
        if (*s == '\n') {
            line[n] = 0;
            func_001B4320(Centred(strlen(line)), y);
            func_001B43C0(line);
            y += 0x18;
            n = 0;
        } else {
            line[n] = *s;
            n++;
        }
    }
}

/* Note k (below NOTES), decoded into the work's buffer. */
char *func_008381D0(s32 k) {
    /* match: as in func_00837FF0. */
    s32 off;
    char *src;
    char *dst;
    s32 n;
    s32 i;

    if (k < 0 || k > NOTES - 1) {
        return NULL;
    }
    off = k * 0x100;
    src = (char *)D_0023C268->notes;
    dst = D_0023C268->buf;
    src += off;
    n = strlen(src);
    for (i = 0; i < n; i++) {
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
    return D_0023C268->buf;
}

/* Draws n sprites with their pictures (D_0083A2A0), tinted color (opaque: the other blend); as GAME.BIN's
   func_005D1B20. */
void func_00838260(SglSprite *s, s32 n, u32 color, s32 opaque) {
    /* match: the loop is written with gotos because that form compiles to the original. */
    u32 tex;
    SpriteBox b;
    SpriteQuad q;
    SpriteQuad *qp;
    SglPicture *d;
    s32 i;

    i = 0;
    goto test;
loop:
    {
        if (s->kind == 0) {
            d = &D_0083A2A0[s->id];
            tex = D_0023C268->tex[d->tex];
            qp = &q;
            if (tex != 0) {
                if (opaque == 0) {
                    func_001AE430(4, 5);
                } else {
                    func_001AE430(4, 1);
                }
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
            func_001AE430(4, 5);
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

/* The same with one picture for all of them. */
void func_00838490(SglSprite *s, SglPicture *d, s32 n, u32 color, s32 opaque) {
    /* match: the loop is written with gotos because that form compiles to the original. */
    u32 tex;
    SpriteBox b;
    SpriteQuad q;
    SpriteQuad *qp;
    s32 i;

    i = 0;
    goto test;
loop:
    {
        if (s->kind == 0) {
            tex = D_0023C268->tex[d->tex];
            qp = &q;
            if (tex != 0) {
                if (opaque == 0) {
                    func_001AE430(4, 5);
                } else {
                    func_001AE430(4, 1);
                }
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
            func_001AE430(4, 5);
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

/* The index of id in D_00358F00; 999 when it is not there (as GAME.BIN's func_005D1FF0). */
u16 func_008386B0(u16 id) {
    u16 r = 999;
    u16 i;
    s32 cur;

    for (i = 0; (cur = D_00358F00[i].id) != 999; i++) {
        if (id == cur) {
            r = i;
            break;
        }
    }
    return r;
}

/* The animated cursor: the next 32-pixel frame of picture 5. */
void func_00838710(void) {
    SglPicture pic;

    pic.tex = 5;
    pic.u = D_0023C268->anim;
    pic.v = 0;
    pic.w = 0x20;
    pic.h = 0x20;
    func_00838490(D_0083A898, &pic, 1, 0xFF804000, 0);
    func_00838260(D_0083A880, 2, 0xFFFFFFFF, 0);
    D_0023C268->anim = (D_0023C268->anim + 1) & 0x1F;
}
