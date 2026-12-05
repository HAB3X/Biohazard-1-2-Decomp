/* DEMO.BIN, File 2 only: the list screen after the Collection menu (D_0024B074's models, D_0024B078's
   counters). */
#include "common.h"
#include "options.h"

typedef struct {
    u8 b[0x1468];
} ModelSlot;

typedef struct {
    u8 unk0[0x16C];
    u8 unk16C[0x20B4 - 0x16C];  /* 0x016C */
    ModelSlot *slots;           /* 0x20B4: eight of them */
    u8 unk20B8[0x20C8 - 0x20B8];
    f32 unk20C8;                /* 0x20C8 */
    f32 unk20CC;                /* 0x20CC */
    f32 unk20D0;                /* 0x20D0 */
    f32 unk20D4;                /* 0x20D4 */
    f32 eye[3];                 /* 0x20D8 */
    f32 unk20E4[3];             /* 0x20E4 */
} ViewWork;

typedef struct {
    s32 step;                   /* 0x00 */
    s32 unk4;
    s32 unk8;
    u8 unkC[4];
    s32 unk10;                  /* 0x10 */
    u8 unk14[8];
    s32 timer;                  /* 0x1C */
    u8 unk20[4];
    s32 points;                 /* 0x24 */
    u8 unk28[0x34 - 0x28];
    s32 unk34;                  /* 0x34: where the count stops */
    u32 unk38;                  /* 0x38: how fast it falls */
    u8 unk3C[0x94 - 0x3C];
    s32 done;                   /* 0x94 */
    u8 unk98[0x2B4 - 0x98];
    s32 unk2B4;                 /* 0x2B4 */
} CountWork;

extern ViewWork *D_0024B074;
extern CountWork *D_0024B078;
extern u32 D_00311D34[];
extern s32 D_003137FC[];        /* File 2's D_00306590 (Options) at 0x5C; include/options.h lacks File 2's layout */
extern f32 D_00568730[3];
extern char *D_005684BC[];      /* three prompts */
extern s32 D_00565540[];
extern s32 D_00565FA4[];
extern char D_0056BC40[];       /* the screen's picture file */

int sprintf(char *s, const char *fmt, ...);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
void lz_decompress_halfwords(void *src, void *dst);
void rescache_alloc_load_variantA(s32 id, void *data);
void func_001B0C60(void *p);
void func_001B0450(void *p);
void f2_func_001B1E30(void *p);
void func_001D0300(s32 id, s32 n);
void flCompact(void);
f32 flvecCalcDistance(const f32 *a, const f32 *b);
void func_00549B70(s32 a, s32 b, s32 c);
void func_00549C50(CountWork *w);
void func_001B6EF0(s32 a);
void func_0054BDB0(void *items, void *font, s32 n, u32 color);
void func_001B4300(s32 a);
void func_001B4320(s32 x, s32 y);
void func_001B4340(s32 a);
void func_001B4370(s32 a);
void func_001B4380(u32 color);
void func_001B43C0(char *s);

#ifdef NON_MATCHING   /* the entry pointer and the counter swap registers */
/* Loads the screen's pictures (rescache 0x2600 on) from its packed file. */
void func_005447E0(void) {
    char buf[0x100];
    u8 *out;
    s32 *entry;
    s32 n;
    u8 *file;
    s32 i;

    D_00306590.unk1A = 0xFFFF;
    sprintf(buf, D_0056BC40);
    file = (u8 *)D_003137FC[0];
    if (gfx_decode_image_dispatch(buf, file, 0x10001, 0) > 0) {
        n = ((s32 *)file)[1];
        out = (u8 *)D_003137FC[0] + 0x180000;
        for (entry = (s32 *)(file + 8), i = 0; i < n; i++, entry += 2) {
            lz_decompress_halfwords(file + *entry, out);
            rescache_alloc_load_variantA(i + 0x2600, out);
        }
    }
}
#endif

/* Frees the screen's models (those it made when keep is 0) and its textures. */
void func_005485F0(s32 keep) {
    s32 i;

    if (keep == 0) {
        func_001B0C60(D_0024B074->unk16C);
    }
    for (i = 0; i < 8; i++) {
        ModelSlot *slot = D_0024B074->slots + i;

        if (slot != NULL) {
            func_001B0450(slot);
            f2_func_001B1E30(D_0024B074->slots + i);
        }
    }
    func_001D0300(0x1000, 0x40);
    func_001D0300(0x1400, 0x40);
    flCompact();
}

/* The view's start: the eye 550 back, looking at 105 up. */
void func_00548840(void) {
    D_0024B074->eye[0] = 0.0f;
    D_0024B074->eye[1] = 0.0f;
    D_0024B074->eye[2] = 550;
    D_0024B074->unk20C8 = flvecCalcDistance(D_0024B074->eye, D_00568730);
    D_0024B074->eye[1] = 105.0f;
    D_0024B074->unk20CC = D_0024B074->eye[0];
    D_0024B074->unk20D0 = 105.0f;
    D_0024B074->unk20D4 = D_0024B074->eye[2] - 100.0f;
    D_0024B074->unk20E4[0] = 0.0f;
    D_0024B074->unk20E4[1] = 0.0f;
    D_0024B074->unk20E4[2] = 0.0f;
}

#ifdef NON_MATCHING   /* the work pointer's register */
/* Starts the count from the points (at most 999999999), then runs it. */
void func_00549BB0(void) {
    u32 points;

    switch (D_0024B078->step) {
    case 0:
        D_0024B078->step++;
        D_0024B078->unk4 = 0;
        D_0024B078->timer = 30;
        D_0024B078->done = 0;
        D_0024B078->unk10 = 0;
        points = D_00311D34[0];
        if (points >= 1000000000) {
            points = 999999999;
        }
        D_0024B078->points = points;
    case 1:
        func_00549C50(D_0024B078);
        break;
    }
}
#endif

/* One step of the points counting down to unk34; button 0x20 jumps there. */
void func_0054AAF0(CountWork *w, u16 pressed) {
    w->points -= w->unk38;
    if (w->points <= w->unk34 || (pressed & 0x20)) {
        w->unk8 = 6;
        w->timer = 10;
        D_00311D34[0] = w->unk34;
        w->points = w->unk34;
        func_00549B70(w->unk10, w->unk2B4, 1);
        w->done = 1;
    }
    func_001B6EF0(3);
}

/* The three prompts along the bottom. */
/* match: with constant propagation the original's pointer to the prompts (kept in a saved register) is
   folded away. */
#pragma push
#pragma opt_propagation off
void func_0054AD70(void) {
    char **prompt;

    func_0054BDB0(D_00565FA4, D_00565540, 3, -1);
    prompt = D_005684BC;
    func_001B4340(-2);
    func_001B4370(0);
    func_001B4380(0x80808080);
    func_001B4300(0x12);
    func_001B4320(0xC8, 0x1A8);
    func_001B43C0(prompt[0]);
    func_001B4320(0x160, 0x1A8);
    func_001B43C0(prompt[1]);
    func_001B4320(0x1B8, 0x1A8);
    func_001B43C0(prompt[2]);
}
#pragma pop
