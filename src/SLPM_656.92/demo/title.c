// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* DEMO.BIN, File 2: its own title screen functions that compile from the C of File 1's in src/shared/demo/title.c,
   renamed and pointed at File 2's own callees. The declarations and notes below are that file's. */
#include "common.h"

/* A screen element (0x48 bytes). */
typedef struct {
    s16 used;
    s16 visible;        /* 0x02 */
    u8 anim;            /* 0x04 */
    u8 unk5[3];
    s16 timer;          /* 0x08 */
    u8 unkA[4];
    s16 frame;          /* 0x0E */
    s32 alpha;          /* 0x10 */
    s32 phase;          /* 0x14 */
    u8 unk18[8];
    s16 x, y, w, h;     /* 0x20 */
    s16 u0, v0, u1, v1; /* 0x28 */
    s32 page;           /* 0x30 */
    s32 b;              /* 0x34 */
    s16 c;              /* 0x38 */
    s16 d;              /* 0x3A */
    s16 bx, by, bw, bh; /* 0x3C: where it started */
    u32 color;          /* 0x44 */
} UiElem;               /* 0x48 */

/* The work of a screen task: only its step is used here. */
typedef struct {
    s8 state;           /* 0x00 */
    s8 sub;             /* 0x01 */
    s8 step;            /* 0x02 */
} ScreenWork;

f32 func_00191B60(f32 x);   /* sin */
extern f32 D_002491B4;      /* a turn of 0x10000 in radians */
void func_001B6EF0(s32 snd);
s32 func_001B6980(s32 key);
void func_0034E220(void);
void clr_eft_work(void);
void func_00551840(ScreenWork *w);
void func_00552660(ScreenWork *w);
void func_0055BAE0(ScreenWork *w);
void func_0055BC70(ScreenWork *w);

/* As func_00541240. */
void func_0054FAD0(void) {
    if (func_001B6980(0xE) == 0) {
        func_0034E220();
    }
}

/* A screen task step (as func_00541FB0). */
void func_00550C20(ScreenWork *w) {
    switch (w->step) {
    case 0:
        clr_eft_work();
        func_00551840(w);
        w->step++;
        break;
    case 1:
        func_00552660(w);
        break;
    }
}

/* The same for another screen. */
void func_00550C90(ScreenWork *w) {
    switch (w->step) {
    case 0:
        clr_eft_work();
        func_0055BAE0(w);
        w->step++;
        break;
    case 1:
        func_0055BC70(w);
        break;
    }
}

/* Fades element 0x24 or 0x25 in and out (as func_005440C0). */
void func_0055A8A0(UiElem *e, s32 n) {
    if (n == 0x24 || n == 0x25) {
        switch (e->anim) {
        case 0:
            e->visible = 1;
            e->alpha = 0;
            e->phase = 0;
            e->anim++;
            break;
        case 1:
            e->alpha = 255.0f * func_00191B60(D_002491B4 * (f32)(u16)e->phase / 65536.0f);
            if (e->alpha >= 0xFF) {
                e->alpha = 0xFF;
                e->timer = 0x10;
                e->phase = 0x4000;
                e->anim++;
            } else {
                e->phase = (e->phase + 0x400) & 0xFFFF;
            }
            break;
        case 2:
            if (--e->timer == 0) {
                e->anim++;
            }
            break;
        case 3:
            e->alpha = 255.0f * func_00191B60(D_002491B4 * (f32)(u16)e->phase / 65536.0f);
            if (e->alpha <= 0) {
                e->alpha = 0;
                e->phase = 0;
                e->anim = 1;
            } else {
                e->phase = (e->phase + 0x400) & 0xFFFF;
            }
            break;
        }
        e->color = (e->alpha << 24) | 0xFFFFFF;
    }
}

/* The same for element 0x18 or 0x19. */
void func_0055B870(UiElem *e, s32 n) {
    if (n == 0x18 || n == 0x19) {
        switch (e->anim) {
        case 0:
            e->visible = 1;
            e->alpha = 0;
            e->phase = 0;
            e->anim++;
            break;
        case 1:
            e->alpha = 255.0f * func_00191B60(D_002491B4 * (f32)(u16)e->phase / 65536.0f);
            if (e->alpha >= 0xFF) {
                e->alpha = 0xFF;
                e->timer = 0x10;
                e->phase = 0x4000;
                e->anim++;
            } else {
                e->phase = (e->phase + 0x400) & 0xFFFF;
            }
            break;
        case 2:
            if (--e->timer == 0) {
                e->anim++;
            }
            break;
        case 3:
            e->alpha = 255.0f * func_00191B60(D_002491B4 * (f32)(u16)e->phase / 65536.0f);
            if (e->alpha <= 0) {
                e->alpha = 0;
                e->phase = 0;
                e->anim = 1;
            } else {
                e->phase = (e->phase + 0x400) & 0xFFFF;
            }
            break;
        }
        e->color = (e->alpha << 24) | 0xFFFFFF;
    }
}

/* Moves a cursor by step with buttons 1 and 2, within 0 to n - 1. */
s32 func_0055D3C0(u16 pad, s32 cur, s32 n, s32 step) {
    s32 old = cur;

    if ((pad & 1) && cur - step >= 0) {
        cur -= step;
    }
    if ((pad & 2) && cur + step < n) {
        cur += step;
    }
    if (cur != old) {
        func_001B6EF0(2);
    }
    return cur;
}

/* The same with buttons 4 and 8. */
s32 func_0055D4B0(u16 pad, s32 cur, s32 n, s32 step) {
    s32 old = cur;

    if ((pad & 4) && cur - step >= 0) {
        cur -= step;
    }
    if ((pad & 8) && cur + step < n) {
        cur += step;
    }
    if (cur != old) {
        func_001B6EF0(2);
    }
    return cur;
}
