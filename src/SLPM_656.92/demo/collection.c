// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* DEMO.BIN, File 2 only: the Collection menu ("COLLECTION MENU", "DATA CONVERT"), its work block D_0024B074
   and the list screen's D_0024B078. */
#include "common.h"
#include "options.h"
#include "collection.h"

s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
extern ShopWork *D_0024B078;
extern char D_0056C030[];       /* a path format */
extern char D_0056C040[];
extern u16 D_003137BA[];
extern s32 D_003137FC[];        /* File 2's D_00306590 (Options) at 0x5C; include/options.h lacks File 2's layout */
extern s32 D_00311D34[];
extern volatile s16 D_003064FC[];   /* the left stick (File 1's D_003064FC) */
extern volatile s16 D_003064FE[];
extern char D_0056B9C8[];       /* "COLLECTION" */
extern char D_0056BC60[];       /* "COLLECTION MENU" */
extern char D_0056BC70[];       /* "DATA CONVERT" */

s32 Vram_AllocBlock(u32 size);
void func_001B4300(s32 a);
void func_001B4320(s32 x, s32 y);
void func_001B4340(s32 a);
void func_001B4370(s32 a);
void func_001B4380(u32 color);
void func_001B43C0(char *s);

void clr_eft_work(void);
void func_001B39B0(s32 mode);
void func_001AECB0(void (*fn)(void));
void func_001AEC40(void (*fn)(void));
void func_001AE8E0(s32 a);
void func_001D0300(s32 id, s32 n);
void func_001AD470(void);
void func_001AEFE0(s32 a);
void func_0019C020(u16 id);
void flPS2ReleaseSystemMemory(void *p);
void func_005442B0(void);
void func_00549DA0(void);
void func_00545F80(void);
void func_00548CE0(void);
void func_005458B0(void);
void func_00545700(s32 a, s32 b, s32 c, s32 d);
void func_005466E0(void);
void func_0054EED0(void);
s32 func_00549A20(s32 row, s32 n);
void flMemcpy(void *dst, const void *src, s32 n);
extern u8 D_00311D53[];
extern u8 D_00311D55[];
extern u8 D_00311D38[];
extern u32 D_003130BC[];
extern u32 D_00312758[];
extern u8 D_00301D60[];         /* the system save */

/* The files that unlock things (D_0035A080, id 999 ends them). */
typedef struct {
    u16 id;
    u8 unk2[0xA];
} UnlockFile;               /* 0xC */
extern UnlockFile D_0035A080[];

/* The unlockable list of the second screen. */
typedef struct {
    u16 unk0;
    u16 n;                  /* 0x2 */
    u16 unk4;
    s16 id;                 /* 0x6 */
} UnlockItem;
extern UnlockItem D_00565450[];


/* A packed table being appended to (0x18-byte records, their offsets relative to its base). */
typedef struct {
    s32 base;               /* 0x00 */
    s32 n;                  /* 0x04 */
    s32 unk8;
    s32 unkC;
    u8 *rec;                /* 0x10 */
} PackTable;
/* A movie's subtitle record (0x18 bytes). */
typedef struct {
    u16 unk0;
    u16 time;               /* 0x2: the frame it shows on (0xFFFF ends) */
    u16 unk4;
    s16 line;               /* 0x6: its entry of the text file */
    s32 frames;             /* 0x8: how long */
    u8 unkC[0xC];
} SubtitleRec;

/* The subtitle files added to others (D_00568950). */
typedef struct {
    s32 b;
    s32 c;
    s32 d;                  /* -1: the movie's own */
} SubtitleAdd;

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} SpriteBox;

typedef struct {
    u8 unk0[0xC];
    u8 unkC;
} CardMsgWork;

extern SubtitleAdd D_00568950[];
extern SpriteBox D_00568AE0[];  /* the message box's 15 pieces */
extern char D_0056C050[];       /* the subtitle file's path format */
extern u8 D_003137AC[];         /* 1: 30 frames a second */
extern s32 *D_002496A0[2];
s32 func_0054EE50(u8 *file, PackTable *t);
s32 func_0054ED50(PackTable *src, PackTable *dst);
void func_001C28B0(s32 a);
void func_001C2920(void);
void func_001C2930(void);
void func_001B2D00(void);
void func_001B3920(void);
void func_001B3960(void);
void func_001B3400(void);
void func_001B3720(s32 a, s32 b, u8 *c, s32 d, s32 e, u8 *f);
void *memset(void *p, s32 c, u32 n);
void func_0054E9F0(s32 *out);
void func_0054EA60(s32 a, s32 b, s32 c, s32 d);
s32 rescache_lookup_current(s32 id);
void func_001AAB10(SpriteBox *s);
char **func_001C1D40(void);

/* match: func_005446C0 passes its screen to these, as the original does, so they have no prototypes here. */
void func_00546170();
void func_00546190();
void func_005461B0();
void func_005459A0();
void func_00544D10();
int sprintf(char *s, const char *fmt, ...);
extern char D_0056BC80[];       /* a text file's name from an entry's */
u32 *func_001B56E0(u32 *p, u8 *src, s32 dbp, s32 dbw, s32 psm, s32 x, s32 y, s32 w, s32 h);
void func_00546870(u32 *p, void *arg);
void func_0054A190(ShopWork *l);
void func_001AE290(void);
void func_001AE430(s32 a, s32 b);
void flSetRenderState(s32 cmd, u32 arg);
extern u32 flPs2VIF1Control[];
s32 flPS2DmaAddQueue(u32 entry, void *q);
void flPS2DmaWait(void);
s32 measure_text_width(char *s);
void func_001BFFB0(char *s, char *out);
void *func_001A9770(char *name, s32 mode);
s32 ADXF_GetFsizeSct(void *adxf);
s32 ADXF_ReadNw(void *adxf, s32 sectors, void *buf);
s32 ADXF_GetStat(void *adxf);
void ADXF_Close(void *adxf);
void *memcpy(void *dst, const void *src, u32 n);
void func_005485F0(s32 a);

void func_005445A0(void) {
    clr_eft_work();
    ((s8 *)D_0024B074->unk22B0)[2] = 4;
    func_001B39B0(6);
}

void func_005445E0(s32 sel) {
    D_0024B074->mode = 2;
    D_0024B074->unk8 = 0;
    D_0024B074->sel = sel;
    func_001AECB0(func_005442B0);
    func_001AECB0(func_00549DA0);
}

void func_00544630(s32 sel) {
    D_0024B074->mode = 3;
    D_0024B074->unk8 = 0;
    D_0024B074->sel = sel;
}

void func_00544690(u8 *w) {
    w[2] = 2;
    D_0024B074->mode = 1;
    D_0024B074->unk8 = 0;
    D_0024B074->sel = 0;
}

/* The menu: "COLLECTION" or "DATA CONVERT", the picked one highlighted. */
void func_00544B50(void) {
    func_001B4340(-2);
    func_001B4300(0x18);
    func_001B4370(0);
    func_001B4380(0x80808000);
    func_001B4320(0x40, 0x20);
    func_001B43C0(D_0056BC60);
    func_001B4300(0x10);
    func_001B4320(0x40, 0x38);
    if (D_0024B074->sel == 0) {
        func_001B4380(0x80008080);
    } else {
        func_001B4380(0x80808080);
    }
    func_001B43C0(D_0056B9C8);
    func_001B4320(0x40, 0x48);
    if (D_0024B074->sel == 1) {
        func_001B4380(0x80008080);
    } else {
        func_001B4380(0x80808080);
    }
    func_001B43C0(D_0056BC70);
}

void func_00544C40(void) {
    D_0024B074->unk54 = 0;
    D_0024B074->unk50 = D_0024B074->unk54;
    D_0024B074->unk58 = D_0024B074->unk54;
    D_0024B074->unk5C = 7;
    D_0024B074->unk2218 = (u16)Vram_AllocBlock(0x82000);
    D_0024B074->unk221C = D_0024B074->unk2218;
    D_0024B074->unk2220 = D_0024B074->unk221C + 0x800;
    D_0024B074->entries = (CollectionEntry *)D_0024B074->unk2250;
    D_0024B074->unk4C = D_0024B074->unk2254;
    D_0024B074->unk9C = 1;
    D_0024B074->unkA0 = 0;
    D_0024B074->zoom = 1.0f;
    D_0024B074->shown = 1.0f;
    D_0024B074->unk3D = 0;
    D_0024B074->unk3C = 0;
    func_001AEC40(func_005458B0);
}

/* L1 and R1 move between the screens 2 to 6: 1 when one was changed to. */
s32 func_005446C0(void *w) {
    s32 mode;

    if (D_0024B074->pressed & 0x800) {
        mode = D_0024B074->mode - 1;
        if (mode <= 0) {
            mode = 6;
        }
    } else if (D_0024B074->pressed & 0x400) {
        mode = D_0024B074->mode + 1;
        if (mode >= 7) {
            mode = 2;
        }
    } else {
        return 0;
    }
    switch (D_0024B074->mode) {
    case 0:
    case 1:
        break;
    case 2:
        func_00544D10(w);
        break;
    case 3:
        func_005459A0(w);
        break;
    case 4:
        func_00546170(w);
        break;
    case 5:
        func_00546190(w);
        break;
    case 6:
        func_005461B0(w);
        break;
    }
    D_0024B074->unk8 = 0;
    D_0024B074->mode = mode;
    return 1;
}

/* Asks for entry i's file: name2118 from D_0056BC80 and the entry's name, or empty. */
void func_00544DA0(s32 i) {
    char buf[0x40];
    CollectionFile *e;

    D_0024B074->name[0] = 0;
    if (i < D_0024B074->unk4C) {
        e = (CollectionFile *)D_0024B074->entries;
        e += i;
        if (e->name[0] != 0) {
            func_001BFFB0(e->name, buf);
            sprintf(D_0024B074->name, D_0056BC80, buf);
        }
    }
}

/* The left stick as d-pad bits into stick. */
void func_00544E20(void) {
    D_0024B074->stick = 0;
    if (D_003064FC[0] > 0) {
        D_0024B074->stick |= 8;
    }
    if (D_003064FC[0] < 0) {
        D_0024B074->stick |= 4;
    }
    if (D_003064FE[0] > 0) {
        D_0024B074->stick |= 2;
    }
    if (D_003064FE[0] < 0) {
        D_0024B074->stick |= 1;
    }
}

#ifdef NON_MATCHING   /* three unfilled delay slots of the original are filled here */
/* Zooms the picture (640 x 402) from shown toward zoom about its middle, keeping it over the screen. */
void func_00544EB0(void) {
    f32 d;
    f32 right;
    f32 bottom;

    if (D_0024B074->shown < D_0024B074->zoom) {
        d = D_0024B074->zoom - D_0024B074->shown;
        D_0024B074->x += 640.0f * d / 2.0f;
        D_0024B074->y += 402.0f * d / 2.0f;
        if (!(D_0024B074->x <= 0.0f)) {
            D_0024B074->x = 0.0f;
        }
        if (!(D_0024B074->y <= 22.0f)) {
            D_0024B074->y = 22.0f;
        }
        bottom = 402.0f * D_0024B074->shown + D_0024B074->y;
        right = 640.0f * D_0024B074->shown + D_0024B074->x;
        if (right < 640.0f) {
            D_0024B074->x -= right - 640.0f;
        }
        if (bottom < 425) {
            D_0024B074->y -= bottom - 425;
        }
    } else if (!(D_0024B074->shown <= D_0024B074->zoom)) {
        d = D_0024B074->shown - D_0024B074->zoom;
        D_0024B074->x -= 640.0f * d / 2.0f;
        D_0024B074->y -= 402.0f * d / 2.0f;
        if (640.0f * D_0024B074->shown + D_0024B074->x < 640.0f) {
            D_0024B074->x = 640.0f - 640.0f * D_0024B074->shown;
        }
        if (402.0f * D_0024B074->shown + D_0024B074->y < 425) {
            D_0024B074->y = 425 - 402.0f * D_0024B074->shown;
        }
    }
}
#endif

void func_00544D10(void) {
    D_0024B078->sel = D_0024B074->sel;
    D_0024B078->top = D_0024B078->sel / 16 * 16;
    func_0054A190(D_0024B078);
    func_001AECB0(func_005458B0);
    func_001AEC40(func_005442B0);
    func_001AEC40(func_00549DA0);
    D_0024B074->unk8 = 0;
    func_0019C020(D_0024B074->unk2218);
    D_0024B074->unk2218 = 0;
}

void func_005458B0(void) {
    switch (D_0024B074->unk8) {
    case 1:
        break;
    case 5:
    case 10:
    case 11:
        func_005466E0();
        break;
    }
    if (D_0024B074->unk3D != 2 && D_0024B074->unk3D != 1) {
        func_00545700(0, 0, 0xF2, 0x80);
    }
}

void func_00545940(void) {
    D_0024B074->entries = D_0024B074->unk2248;
    D_0024B074->unk4C = D_0024B074->unk224C;
    D_0024B074->unk9C = 1;
    D_0024B074->unkA0 = 0;
    D_0024B074->unkE0 = 100;
    D_0024B074->unk3C = 0;
    D_0024B074->unk3D = 0;
    func_001AEC40(func_00545F80);
}

void func_005459A0(void) {
    D_0024B078->sel = D_0024B074->sel;
    D_0024B078->top = D_0024B078->sel / 16 * 16;
    func_0054A190(D_0024B078);
    func_001AECB0(func_00548CE0);
    func_001AECB0(func_00545F80);
    func_005485F0(1);
    func_001AE8E0(0);
    D_0024B074->unk8 = 0;
}

#ifdef NON_MATCHING   /* registers: the item pointer, count and index */
/* Takes the picked entry's items (four bytes each) into the menu. */
void func_00545A20(void) {
    CollectionEntry *e = D_0024B074->unk2248 + D_0024B074->sel;
    u8 *p;
    s32 i;
    s32 n;

    for (i = 0; i < 8; i++) {
        D_0024B074->unkAC[i] = 0xFF;
        D_0024B074->unkB4[i] = 0;
        D_0024B074->unkBC[i] = 0;
        D_0024B074->unkC4[i] = 0;
    }
    D_0024B074->unkA8 = 0xFF;
    p = e->items;
    n = e->n;
    for (i = 0; i < n; i++, p += 4) {
        D_0024B074->unkAC[i] = p[0];
        D_0024B074->unkB4[i] = p[1];
        D_0024B074->unkBC[i] = p[2];
        D_0024B074->unkC4[i] = p[3];
    }
    if (n != 0) {
        D_0024B074->unk3E = n;
        D_0024B074->unk3F = 0;
        D_0024B074->unk10 = 0;
    }
}
#endif

#ifdef NON_MATCHING   /* the entry's address registers */
/* Prints the picked entry's text. */
void func_00545EE0(void) {
    char buf[0x100];
    CollectionEntry *e = D_0024B074->entries + D_0024B074->sel;

    if (measure_text_width(e->text) != 0) {
        func_001B4340(-2);
        func_001B4300(0x10);
        func_001B4370(0);
        func_001B4380(0x80808080);
        func_001B4320(0x1A4, 0xA0);
        func_001BFFB0(e->text, buf);
        func_001B43C0(buf);
    }
}
#endif

/* Moves the queued file request on: opened, read in the background, copied unless unk20F4. */
void func_00546290(void) {
    if (D_0024B074 == NULL) {
        return;
    }
    switch (D_0024B074->unk20F0) {
    case 0:
        break;
    case 1:
        if ((D_0024B074->adxf = func_001A9770(D_0024B074->name, 1)) == NULL) {
            D_0024B074->unk20F0 = 0;
            D_0024B074->unk2100[D_0024B074->unk20FC] = 0;
            break;
        }
        D_0024B074->sectors = ADXF_GetFsizeSct(D_0024B074->adxf);
        ADXF_ReadNw(D_0024B074->adxf, D_0024B074->sectors, D_0024B074->unk2114);
        D_0024B074->unk20F0 = 2;
    case 2:
        if (ADXF_GetStat(D_0024B074->adxf) == 3) {
            if (D_0024B074->unk20F4 == 0) {
                memcpy(D_0024B074->unk2110, D_0024B074->unk2114, D_0024B074->sectors << 11);
            }
            D_0024B074->unk2100[D_0024B074->unk20FC] = 2;
            D_0024B074->unk20F0 = 0;
            ADXF_Close(D_0024B074->adxf);
            D_0024B074->adxf = NULL;
        }
        break;
    case 3:
        if (D_0024B074->adxf != NULL) {
            ADXF_Close(D_0024B074->adxf);
            D_0024B074->adxf = NULL;
            D_0024B074->unk2100[D_0024B074->unk20FC] = 0;
        }
        D_0024B074->unk20F0 = 0;
        break;
    }
}

#ifdef NON_MATCHING   /* the picture pointer's register; func_00546590 needs it static */
/* Takes slot's loaded picture: its size and pixels, halving the CLUT's alphas to the GS's range. */
void func_00546480(s32 slot) {
    CollectionPic *pic;
    u8 *p;
    s32 i;

    D_0024B074->w[slot] = 0;
    D_0024B074->h[slot] = 0;
    D_0024B074->pixels = NULL;
    D_0024B074->clut = NULL;
    if (D_0024B074->unk2100[slot] == 2) {
        pic = &D_0024B074->pics[slot];
        D_0024B074->w[slot] = pic->w;
        D_0024B074->h[slot] = pic->h;
        D_0024B074->pixels = pic->data;
        D_0024B074->clut = D_0024B074->pixels + D_0024B074->w[slot] * D_0024B074->h[slot];
        p = D_0024B074->clut + 3;
        for (i = 0; i < 0x100; i++, p += 4) {
            if (*p != 0) {
                if (*p == 0xFF) {
                    *p = 0x80;
                } else {
                    *p = *p >> 1;
                    if (*p == 0) {
                        *p = 1;
                    }
                }
            }
        }
    }
}
#endif

/* Draws the picture's GS packet (two buffers in turn) when there is one. */
void func_005466E0(void) {
    if (D_0024B074->unk2240 != 0) {
        func_001AE290();
        flSetRenderState(0x63, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x6C, 0);
        flSetRenderState(0xD, 0);
        func_001AE430(4, 5);
        flPS2DmaAddQueue(D_0024B074->queue[D_0024B074->queueSide] & 0x0FFFFFFF, flPs2VIF1Control);
        flSetRenderState(0x6C, 1);
        D_0024B074->queueSide ^= 1;
        flPS2DmaWait();
    }
}

s32 func_005461D0(s32 a, s32 slot, s32 c) {
    if (D_0024B074 == NULL) {
        return 1;
    }
    if (D_0024B074->unk20F0 != 0) {
        return 1;
    }
    D_0024B074->unk2110 = (u8 *)D_003137FC[0];
    D_0024B074->unk20F4 = c;
    D_0024B074->unk20F8 = a;
    D_0024B074->unk20FC = slot;
    D_0024B074->unk20F0 = 1;
    D_0024B074->unk2100[slot] = 1;
    return 0;
}

s32 func_00546240(s32 slot) {
    u8 s;

    if (D_0024B074 == NULL) {
        return -1;
    }
    s = D_0024B074->unk2100[slot];
    if (s == 1) {
        return 0;
    } else if (s == 2) {
        return 1;
    } else {
        return -1;
    }
}

s32 func_005463F0(void) {
    if (D_0024B074 == NULL) {
        return 0;
    }
    return (D_0024B074->pressed & 0x10) != 0;
}

void func_00546420(void) {
    D_00311D34[0] = D_0024B078->points;
    func_005485F0(0);
    func_001D0300(0x2600, 0x10);
    if (D_0024B074->unk40 != NULL) {
        flPS2ReleaseSystemMemory(D_0024B074->unk40);
    }
    D_0024B074 = NULL;
    func_001AD470();
    func_001AEFE0(1);
}

/* match: v itself. Reading the value through a call changes the order MW loads the arguments in. */
static inline s32 S32Val(s32 v) {
    return v;
}

/* The GS packet that sends the picture's 256-colour CLUT. */
u32 *func_005467E0(u32 *p) {
    return func_001B56E0(p, D_0024B074->clut, S32Val(D_0024B074->unk2220), 1, 0, 0, 0, 16, 16);
}

/* The GS packet that sends slot unk54's pixels (PSMT8). */
u32 *func_00546820(u32 *p) {
    u32 w = D_0024B074->w[D_0024B074->unk54];

    return func_001B56E0(p, D_0024B074->pixels, D_0024B074->unk221C, w >> 6, 0x13, 0, 0, w,
                         D_0024B074->h[D_0024B074->unk54]);
}

#ifdef NON_MATCHING   /* 6 instructions differ until func_00546480 matches and is static */
/* Builds both draw packets for slot unk54's picture once it is loaded. */
void func_00546590(void) {
    u32 *p;
    u64 *gif;
    s32 slot;
    s32 i;

    D_0024B074->unk2240 = 0;
    slot = D_0024B074->unk54;
    func_00546480(slot);
    if (D_0024B074->w[slot] == 0 || D_0024B074->h[slot] == 0) {
        return;
    }
    D_0024B074->unk98 = 1.0f;
    D_0024B074->shown = D_0024B074->unk98;
    for (i = 0; i < 2; i++) {
        p = (u32 *)D_0024B074->queue[i];
        p[0] = 0x10000004;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0x51000004;
        gif = (u64 *)p;
        gif[2] = 3 | ((u64)0x10000000 << 32);
        gif[3] = 0xE;
        gif[4] = 0x3000F;
        gif[5] = 0x47;
        gif[6] = 0x44;
        gif[7] = 0x42;
        gif[8] = 5;
        gif[9] = 8;
        func_00546870(D_0024B074->unk2234[i] = func_00546820(func_005467E0(p + 0x14)), 0);
    }
    D_0024B074->queueSide = 0;
    D_0024B074->unk2240 = 1;
}
#endif

void func_005467A0(void *arg) {
    func_00546870(D_0024B074->unk2234[0], arg);
    func_00546870(D_0024B074->unk2234[1], arg);
}

#ifdef NON_MATCHING   /* the two saved registers are swapped */
/* Copies the second list's row i's two texts into the screen's. */
void func_0054D140(u8 *w, u32 i) {
    CollectionRow *r;

    if (i < D_0024B074->unk2264) {
        r = D_0024B074->unk2260 + i;
        func_001BFFB0(r->name, (char *)w + 0xB0);
        func_001BFFB0(r->text, (char *)w + 0x1B0);
    }
}
#endif

#ifdef NON_MATCHING   /* the order the entry's two bytes are loaded */
/* Marks entry i's picture (its bytes 0xC and 0xD) in D_00311D38. */
void func_0054D770(u32 i) {
    CollectionEntry *e;

    if (i < D_0024B074->unk224C) {
        e = D_0024B074->unk2248 + i;
        D_00311D38[e->items[0]] |= (u8)(1 << (e->items[1] - 1));
    }
}
#endif

#ifdef NON_MATCHING   /* the loop's set-up order and registers */
/* Marks the files that entry i's items unlock in the system save (bits from 0x10). */
void func_0054D7E0(u32 i) {
    CollectionEntry *e;
    UnlockFile *f;
    u8 *p;
    s32 j;
    s32 k;
    s32 n;
    u8 id;

    if (i < D_0024B074->unk224C) {
        e = D_0024B074->unk2248 + i;
        n = e->n;
        p = e->items;
        for (j = 0; j < n; j++, p += 4) {
            id = p[2];
            for (f = D_0035A080, k = 0; f->id != 999; f++, k++) {
                if (f->id == id) {
                    break;
                }
            }
            if (f->id != 999) {
                ((u32 *)D_00301D60)[k / 32 + 4] |= 1 << (k % 32);
            }
        }
    }
}
#endif

void func_0054D8C0(s32 n) {
    D_00311D55[0] |= (u8)(1 << n);
}

void func_0054D8F0(s32 bits) {
    D_00311D53[0] |= (u8)bits;
}

#ifdef NON_MATCHING   /* the bit and the two addresses are set up in another order */
/* Sets flag n in both D_003130BC and D_00312758. */
void func_0054D910(s32 n) {
    s32 w = n / 32;
    u32 bit = 1 << (n % 32);

    D_003130BC[w] |= bit;
    D_00312758[w] |= bit;
}
#endif

#ifdef NON_MATCHING   /* the two saved registers are swapped */
/* The same as func_0054D140 for the first list. */
void func_0054DC70(u8 *w, u32 i) {
    CollectionRow *r;

    if (i < D_0024B074->unk225C) {
        r = D_0024B074->unk2258 + i;
        func_001BFFB0(r->name, (char *)w + 0xB0);
        func_001BFFB0(r->text, (char *)w + 0x1B0);
    }
}
#endif

/* Lists the unlocked items of D_00565450 (row 3 of D_0031313C), keeping the picked one in view. */
void func_0054E2C0(ShopWork *l) {
    u16 i;
    u16 n;
    UnlockItem *it;

    l->pick = 0;
    for (n = 0, i = 0; i < 0xE; i++) {
        it = &D_00565450[i];
        if (func_00549A20(3, it->n) != 0) {
            l->shown[n].id = it->id;
            l->shown[n].unk2 = 0;
            if (i == l->sel) {
                l->pick = n;
            }
            n++;
        }
    }
    l->nShown = n;
    if (n < 4) {
        l->pickTop = 0;
    } else if (n - l->pick >= 4) {
        l->pickTop = l->pick;
    } else {
        l->pickTop = n - 4;
    }
}

/* Loads the picture file D_0056C030 names with D_003137BA (D_0056C040) to *out, 0 when it fails. */
void func_0054E9F0(s32 *out) {
    char path[0x100];

    sprintf(path, D_0056C030, D_0056C040, D_003137BA[0]);
    if (gfx_decode_image_dispatch(path, out, 0x10001, 0) <= 0) {
        *out = 0;
    }
}

/* Starts movie a (b, c, d its variant): its subtitles from D_0056C050's files, and (a not 1) the
   text file for them. */
#ifdef NON_MATCHING   /* the order of the added files' loads in the loop */
#pragma push
#pragma optimization_level 4
void func_0054EA60(s32 a, s32 b, s32 c, s32 d) {
    char path[0x100];
    PackTable t;
    PackTable pack;
    u8 *file;
    u8 *copy;
    s32 n;
    s32 i;
    char *p;

    if (a == 1) {
        if (b == 1) {
            return;
        }
        func_001C28B0(d);
        D_0024B074->unk22D4 = 1;
    } else {
        D_0024B074->unk22D4 = 0;
        pack.base = 0;
        pack.n = 0;
        pack.unk8 = 0;
        pack.unkC = 0;
        pack.rec = (u8 *)D_003137FC[0];
        memset(pack.rec, 0, 0x3000);
        D_003137BA[0] = a;
        n = 0;
        if (a == 6) {
            if (b == 1) {
                if (c == 0) {
                    D_0024B074->unk22E0 = 0x28;
                }
            }
            if ((b == 9 && c == 2) || (b == 10 && c == 1)) {
                n = 1;
            }
        }
        if (a == 2) {
            if (b == 0) {
                D_003137BA[0] = 0x28;
            }
            if (b == 1) {
                b = 1;
                D_003137BA[0] = 6;
                c = 3;
                d = 0;
            }
        }
        file = (u8 *)(D_003137FC[0] + 0x10000);
        sprintf(path, D_0056C050, b, c, d + 0x61);
        p = path;
        if (gfx_decode_image_dispatch(p, file, 0x10001, 0) == 0) {
            return;
        }
        if (func_0054EE50(file, &t) == 0) {
            func_0054ED50(&t, &pack);
        }
        for (i = 0; i < n; i++) {
            file = (u8 *)(D_003137FC[0] + 0x10000);
            sprintf(path, D_0056C050, D_00568950[i].b, D_00568950[i].c,
                    (D_00568950[i].d == -1 ? d : D_00568950[i].d) + 0x61);
            if (gfx_decode_image_dispatch(p, file, 0x10001, 0) == 0) {
                return;
            }
            if (func_0054EE50(file, &t) == 0) {
                func_0054ED50(&t, &pack);
            }
        }
        copy = D_0024B074->unk22D8;
        memset(copy, 0, 0x8000);
        memcpy(copy, pack.rec, pack.n * 0x18);
        if (pack.n != 0) {
            D_0024B074->unk22D4 = (s32)copy;
            func_0054E9F0(D_0024B074->unk22DC);
        }
    }
    func_001B39B0(6);
    func_001B3920();
}
#pragma pop
#endif

/* Appends src's records to dst, moving their offsets (0xFFFF: none) to dst's base; an empty last record of
   dst's is dropped first. */
s32 func_0054ED50(PackTable *src, PackTable *dst) {
    s32 base;
    s32 i;
    u8 *r;

    base = dst->base;
    dst->base = base + src->base;
    r = dst->rec + dst->n * 0x18;
    if (dst->n != 0 && *(u16 *)(r - 0x16) == 0xFFFF) {
        r -= 0x18;
        dst->n--;
    }
    for (i = 0; i < src->n; i++, r += 0x18) {
        flMemcpy(r, src->rec + i * 0x18, 0x18);
        if (*(u16 *)(r + 2) != 0xFFFF) {
            *(u16 *)(r + 2) += base;
        }
    }
    dst->n += src->n;
    return 0;
}

#ifdef NON_MATCHING   /* registers in the block walk */
/* Reads a packed file's header into t: its base at 0x20, then past n blocks of two chunk lists each to the
   record count and records. */
s32 func_0054EE50(u8 *file, PackTable *t) {
    s32 *p;
    s32 n;
    s32 i;
    s32 j;
    s32 v;

    t->base = *(s32 *)(file + 0x20);
    n = *(s32 *)(file + 0x24);
    p = (s32 *)(file + 0x28 + ((n << 4) & ~3));
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < 2; j++) {
            v = *p++;
            p = (s32 *)((u8 *)p + ((v * 0x38) & ~3));
        }
    }
    t->n = *p;
    t->rec = (u8 *)(p + 1);
    return 0;
}
#endif

/* Once a frame while a movie plays: shows the next subtitle on its frame and ends the box. */
void func_0054EED0(void) {
    SubtitleRec *r = (SubtitleRec *)D_0024B074->unk22D4;
    u16 time;
    u16 now;
    s32 count;
    s32 i;
    s32 *tab;
    u8 *file;
    s32 **entry;

    if ((s32)r == 1) {
        func_001C2920();
        D_0024B074->unk22D4 = 2;
        return;
    }
    if ((s32)r == 2) {
        func_001B2D00();
        func_001C2930();
        return;
    }
    if (r != NULL) {
        now = D_0024B074->unk22E0;
        time = r->time;
        if (D_003137AC[0] != 0) {
            time >>= 1;
            now >>= 1;
        }
        if (time == now) {
            file = (u8 *)D_0024B074->unk22DC;
            tab = (s32 *)(file + 4);
            memset(D_0024B074->unk22C0, 0, 0x14);
            if (*tab != 0) {
                if (D_003137AC[0] != 0) {
                    D_0024B074->unk22C8 = r->frames / 2;
                } else {
                    D_0024B074->unk22C8 = r->frames;
                }
                D_0024B074->unk22C4 = r->line;
                D_0024B074->unk22D0 = (s32)(file + tab[D_0024B074->unk22C4 * 2]);
                count = tab[D_0024B074->unk22C4 * 2 + 1];
                entry = &D_002496A0[count] - 1;
                for (i = 0; i < count; i++) {
                    func_001B3720(0, 0, (u8 *)*entry + i * 0x16, D_0024B074->unk22C8, 0x18,
                                  file + ((s32 *)D_0024B074->unk22D0)[i]);
                }
            }
            r++;
            if (r->time == 0xFFFF) {
                if (D_0024B074->unk22C8 != 0) {
                    D_0024B074->unk22C8 *= 2;
                }
                r = NULL;
            }
        }
        D_0024B074->unk22D4 = (s32)r;
    }
    if (r == NULL) {
        if (D_0024B074->unk22C8 != 0) {
            D_0024B074->unk22C8--;
        }
        if (D_0024B074->unk22C8 == 0) {
            func_001B3960();
            func_001AECB0(func_001B3400);
        }
    } else {
        func_001B2D00();
    }
}

/* Once a frame: counts frames (two at 30 fps) and runs the notice's timer. */
void func_0054F130(void) {
    u8 *note;

    if (D_00306590.unkC != 0) {
        D_0024B074->unk22E0 += 2;
    } else {
        D_0024B074->unk22E0 += 1;
    }
    func_0054EED0();
    note = D_0024B074->unk22C0;
    if (*(s16 *)(note + 8) != 0) {
        if (--*(s16 *)(note + 8) <= 0) {
            *(s16 *)(note + 8) = 0;
            *(s32 *)(note + 0x10) = 0;
        }
    }
}

/* The message box (D_00568AE0's pieces, u1 and v1 given as sizes) and its three lines (unkC: the
   second three). */
void func_0054F480(CardMsgWork *w) {
    s32 tex;
    SpriteBox s;
    char **msg;
    s32 i;
    SpriteBox *p;

    tex = rescache_lookup_current(0xC);
    if (tex != 0) {
        func_001AE290();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        func_0019CD60(1, &tex);
        flSetRenderState(4, tex);
        func_001AE430(4, 5);
        for (p = D_00568AE0, i = 0; i < 15; i++) {
            s = *p;
            p++;
            s.u1 += s.u0;
            s.v1 += s.v0;
            func_001AAB10(&s);
        }
    }
    func_001B4300(0x14);
    func_001B4370(0);
    func_001B4380(0x80808080);
    func_001B4320(0x64, 0x14A);
    msg = func_001C1D40();
    if (w->unkC == 0) {
        func_001B43C0(msg[7]);
        func_001B43C0(msg[8]);
        func_001B43C0(msg[9]);
    } else {
        func_001B43C0(msg[10]);
        func_001B43C0(msg[11]);
        func_001B43C0(msg[12]);
    }
}
