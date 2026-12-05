/* DEMO.BIN, File 2 only: the Collection menu ("COLLECTION MENU", "DATA CONVERT"), its work block D_0024B074
   and the list screen's D_0024B078. */
#include "common.h"
#include "options.h"

/* An entry of the collection's lists. */
typedef struct CollectionEntry {
    u8 unk0[4];
    s32 n;                  /* 0x004 */
    u8 unk8[4];
    u8 items[0x60 - 0xC];   /* 0x00C: four bytes each */
    char text[0x100];       /* 0x060 */
} CollectionEntry;          /* 0x160 */

/* A row of the lists at 0x2258 and 0x2260 (0x88 bytes). */
typedef struct CollectionRow {
    u8 unk0[8];
    char name[0x40];        /* 0x08 */
    char text[0x40];        /* 0x48 */
} CollectionRow;

/* A slot's picture file (0x50500 bytes). */
typedef struct {
    u8 unk0[0x94];
    u16 w;                  /* 0x94 */
    u16 h;                  /* 0x96 */
    u8 unk98[0x100 - 0x98];
    u8 data[0x50500 - 0x100];
} CollectionPic;

/* An entry of the other lists (0x98 bytes). */
typedef struct {
    u8 unk0[8];
    char name[0x98 - 8];    /* 0x08 */
} CollectionFile;

typedef struct {
    s32 mode;               /* 0x0000 */
    u8 unk4[4];
    u8 unk8;                /* 0x0008: the step */
    u8 unk9[3];
    s32 sel;                /* 0x000C */
    s32 unk10;              /* 0x0010 */
    u8 unk14[0x34 - 0x14];
    u16 pressed;            /* 0x0034: pad buttons */
    u8 unk36[4];
    u16 stick;              /* 0x003A: the left stick as d-pad bits */
    u8 unk3C;               /* 0x003C */
    u8 unk3D;               /* 0x003D */
    u8 unk3E;               /* 0x003E: entries in unkAC... */
    u8 unk3F;               /* 0x003F */
    void *unk40;            /* 0x0040: its memory */
    CollectionPic *pics;    /* 0x0044 */
    struct CollectionEntry *entries;    /* 0x0048: the list shown */
    s32 unk4C;              /* 0x004C */
    s32 unk50;              /* 0x0050 */
    s32 unk54;              /* 0x0054 */
    s32 unk58;              /* 0x0058 */
    s32 unk5C;              /* 0x005C */
    u8 unk60[8];
    u16 w[8];               /* 0x0068: per slot, its picture's size */
    u16 h[8];               /* 0x0078 */
    f32 x;                  /* 0x0088: the picture's place */
    f32 y;                  /* 0x008C */
    f32 zoom;               /* 0x0090: the zoom asked for */
    f32 shown;              /* 0x0094: the zoom it is shown at */
    f32 unk98;              /* 0x0098 */
    s32 unk9C;              /* 0x009C */
    s32 unkA0;              /* 0x00A0 */
    u8 unkA4[4];
    u8 unkA8;               /* 0x00A8 */
    u8 unkA9[3];
    u8 unkAC[8];            /* 0x00AC: the entry's four bytes per item */
    u8 unkB4[8];
    u8 unkBC[8];
    u8 unkC4[8];
    u8 unkCC[0xE0 - 0xCC];
    s16 unkE0;              /* 0x00E0 */
    u8 unkE2[0x20F0 - 0xE2];
    s32 unk20F0;            /* 0x20F0: a request is queued */
    s32 unk20F4;            /* 0x20F4 */
    s32 unk20F8;            /* 0x20F8 */
    s32 unk20FC;            /* 0x20FC: its slot */
    u8 unk2100[8];          /* 0x2100: per slot: 1 asked, 2 done */
    void *adxf;             /* 0x2108 */
    s32 sectors;            /* 0x210C */
    u8 *unk2110;            /* 0x2110: where it goes */
    u8 *unk2114;            /* 0x2114: the read buffer */
    char name[0x100];       /* 0x2118: the file asked for */
    s32 unk2218;            /* 0x2218: GS memory (a handle) */
    s32 unk221C;            /* 0x221C */
    s32 unk2220;            /* 0x2220 */
    u8 *pixels;             /* 0x2224 */
    u8 *clut;               /* 0x2228 */
    u32 queue[2];           /* 0x222C */
    u32 *unk2234[2];        /* 0x2234: where each packet's drawing part starts */
    s32 queueSide;          /* 0x223C */
    s32 unk2240;            /* 0x2240 */
    u8 unk2244[4];
    struct CollectionEntry *unk2248;    /* 0x2248 */
    u32 unk224C;            /* 0x224C */
    CollectionEntry *unk2250;   /* 0x2250 */
    s32 unk2254;            /* 0x2254 */
    struct CollectionRow *unk2258;  /* 0x2258 */
    u32 unk225C;            /* 0x225C */
    struct CollectionRow *unk2260;  /* 0x2260 */
    u32 unk2264;            /* 0x2264 */
    u8 unk2268[0x22B0 - 0x2268];
    void *unk22B0;          /* 0x22B0 */
    u8 unk22B4[0x22C0 - 0x22B4];
    u8 unk22C0[0x20];       /* 0x22C0: a notice (0x8 its frames left, 0x10) */
    s32 unk22E0;            /* 0x22E0: frames */
} CollectionWork;

typedef struct {
    u8 unk0[0x18];
    s32 sel;                /* 0x18 */
    u8 unk1C[0x24 - 0x1C];
    s32 unk24;              /* 0x24 */
    s32 top;                /* 0x28: sel's page of 16 */
} CollectionList;

extern CollectionWork *D_0024B074;
extern CollectionList *D_0024B078;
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

/* The list screen's own fields. */
typedef struct {
    u8 unk0[0x18];
    s32 sel;                /* 0x18 */
    u8 unk1C[0x60 - 0x1C];
    s32 first;              /* 0x60: where the picked one is listed */
    s32 top;                /* 0x64 */
    s32 n;                  /* 0x68 */
    u8 unk6C[0xAD8 - 0x6C];
    struct {
        s16 id;
        s16 unk2;
    } shown[0xE];           /* 0xAD8 */
} UnlockList;

/* A packed table being appended to (0x18-byte records, their offsets relative to its base). */
typedef struct {
    s32 base;               /* 0x00 */
    s32 n;                  /* 0x04 */
    u8 unk8[8];
    u8 *rec;                /* 0x10 */
} PackTable;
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
void func_0054A190(CollectionList *l);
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
    D_0024B074->entries = D_0024B074->unk2250;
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
    D_00311D34[0] = D_0024B078->unk24;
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
void func_0054E2C0(UnlockList *l) {
    u16 i;
    u16 n;
    UnlockItem *it;

    l->first = 0;
    for (n = 0, i = 0; i < 0xE; i++) {
        it = &D_00565450[i];
        if (func_00549A20(3, it->n) != 0) {
            l->shown[n].id = it->id;
            l->shown[n].unk2 = 0;
            if (i == l->sel) {
                l->first = n;
            }
            n++;
        }
    }
    l->n = n;
    if (n < 4) {
        l->top = 0;
    } else if (n - l->first >= 4) {
        l->top = l->first;
    } else {
        l->top = n - 4;
    }
}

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
