/* DEMO.BIN, File 2 only: helpers of its list screens (from 0x551FC0 on): picked lists, unlock files, saved
   options and music. */
#include "common.h"
#include "options.h"

/* The unlock files (D_0035A080, id 999 ends them). */
typedef struct {
    u16 id;
    u8 unk2[0xA];
} UnlockFile;               /* 0xC */
extern UnlockFile D_0035A080[];

/* Each of eight rows' ids picked so far. */
typedef struct {
    u8 unk0[0x8740];
    s32 list[8][0x20];      /* 0x8740 */
    s32 count[8];           /* 0x8B40 */
} PickWork;

typedef struct {
    u8 unk0[0x14];
    u8 sound;               /* 0x14 */
    u8 bgmVol;              /* 0x15 */
    u8 seVol;               /* 0x16 */
    u8 unk2C;               /* 0x17 */
    u8 vibration;           /* 0x18 */
    u8 brightness;          /* 0x19 */
    s8 adjustX;             /* 0x1A */
    s8 adjustY;             /* 0x1B */
    s8 unk3D;               /* 0x1C */
} SavedOptions;

typedef struct {
    u8 unk0[4];
    void *unk4;
    s8 step;                /* 0x8 */
} ScreenWork;

extern ScreenWork *D_0024B080;
extern s32 D_0024B084;
extern u8 D_00301D60[];         /* the system save */
extern s32 D_00565540[];
extern s16 D_00569F70[];
s32 func_0034A2F0(void);
void func_001ADD90(s32 n);
void func_001AD420(s32 n);
void func_0054BDB0(void *items, void *font, s32 n, u32 color);
extern SavedOptions *D_0023BE40;
extern u8 *D_0023BE34;
extern s8 *D_0024B090;
extern u8 D_00569AC0[];
extern u8 D_00569B30[];

void func_005518F0(void *a, void *t, s32 n);
void func_00555450(void *w);
void func_005548E0(void *w);
void func_00560630(void);
void func_00560730(void);

#ifdef NON_MATCHING   /* the address of the item list is formed in another order (3 instructions short) */
/* Draws the list of kind k's first entry when its picture asks for one. */
void func_00551FC0(u8 *w, s32 k) {
    u8 *t;

    switch (k) {
    case 0:
        t = D_00569AC0 + 0x14;
        break;
    case 1:
        t = D_00569B30;
        break;
    case 2:
        t = D_00569B30 + 0x14;
        break;
    default:
        return;
    }
    if (*t != 0xFF) {
        if (*(s16 *)(w + 0x4850) == 1) {
            func_005518F0(w + 0x2D98 + 0x1AB8, t, -1);
        }
    }
}
#endif

/* Adds id to row's picked list unless it is there; full lists stay. */
void func_005520A0(PickWork *w, s32 row, s32 id) {
    s32 i;
    s32 *p;

    p = w->list[row];
    for (i = 0; i < 0x20; p++, i++) {
        if (*p == id) {
            return;
        }
        if (*p == -1) {
            *p = id;
            w->count[row]++;
            return;
        }
    }
}

s32 func_005533E0(s8 *w) {
    if (w[9] == 3) {
        return 1;
    }
    if (w[9] == 6) {
        return 2;
    }
    return 0;
}

s32 func_00554830(s8 *w) {
    if (w[9] == 6) {
        return 1;
    }
    if (w[9] == 7) {
        return 2;
    }
    return 0;
}

#ifdef NON_MATCHING   /* the work pointer is loaded in another order */
void func_00554870(void) {
    switch (D_0024B080->step) {
    case 15:
    case 10:
    case 9:
        if (D_0024B080->step == 15) {
            func_00555450(D_0024B080->unk4);
        } else {
            func_005548E0(D_0024B080->unk4);
        }
        break;
    }
}
#endif

s32 func_005553D0(PickWork *w, s32 row, s32 i) {
    return w->list[0][row * 32 + i];    /* match: the index is formed in one piece */
}

/* Which unlock file's id is n - 1 (-1: none). */
s32 func_005553F0(void *unused, s32 n) {
    UnlockFile *f;
    s32 k;
    u16 id;

    n--;
    if (n < 0) {
        return -1;
    }
    for (f = D_0035A080, k = 0; (id = f->id) != 999; f++, k++) {
        if (id == n) {
            return k;
        }
    }
    return -1;
}

/* Puts the options the screen saved back (File 2's func_00549A50). */
void func_0055C710(void) {
    D_00306590.unk2C = D_0023BE40->unk2C;
    D_00306590.vibration = D_0023BE40->vibration;
    D_00306590.sound = D_0023BE40->sound;
    D_00306590.seVol = D_0023BE40->seVol;
    D_00306590.bgmVol = D_0023BE40->bgmVol;
    D_00306590.adjustX = D_0023BE40->adjustX;
    D_00306590.adjustY = D_0023BE40->adjustY;
    D_00306590.brightness = D_0023BE40->brightness;
    D_00306590.unk3D = D_0023BE40->unk3D;
}

void func_00560350(void) {
    if ((s8)D_0023BE34[1] >= 2) {
        if (D_0024B090[0] >= 3 && D_0024B090[0] < 11) {
            func_00560730();
        } else {
            func_00560630();
        }
    }
}

/* A menu item (as title.c's File 2 MenuText2). */
typedef struct {
    s16 v[7];               /* 0: picture id, 3: x */
} DigitItem;                /* 0xE */

extern DigitItem D_005659F4;

typedef struct {
    u8 unk0[0x24];
    s32 value;              /* 0x24 */
} ValueWork;

#ifdef NON_MATCHING   /* the original copies the item halfword by halfword */
/* Draws value in digits (D_005659F4's picture ids from 0x15), right to left. */
void func_0054B8E0(ValueWork *w) {
    DigitItem item = D_005659F4;
    s32 v = w->value;

    if (v < 0) {
        v = 0;
    }
    do {
        item.v[0] = v % 10 + 0x15;
        func_0054BDB0(&item, D_00565540, 1, -1);
        v /= 10;
        item.v[3] -= 0x10;
    } while (v > 0);
}
#endif

typedef struct {
    u8 unk0[8];
    s8 step;                /* 0x8 */
    u8 unk9[0x759C - 9];
    s32 picked;             /* 0x759C */
    u8 unk75A0[0x7914 - 0x75A0];
    s32 has[8][8];          /* 0x7914 */
    s32 n[8];               /* 0x7A14 */
} RowWork;

#ifdef NON_MATCHING   /* the row loop's registers, 2 instructions short */
/* Lists, per row, the entries (1-7) whose bit the system save's byte 8 + row has; all rows are first
   emptied, and step 10 keeps them empty until something was picked. */
void func_00552250(RowWork *w) {
    s32 i;
    s32 k;
    s32 n;

    for (i = 0; i < 8; i++) {
        for (k = 0; k < 8; k++) {
            w->has[i][k] = -1;
        }
        w->n[i] = 1;
    }
    if (w->step != 10 || w->picked != 0) {
        for (i = 0; i < 8; i++) {
            w->has[i][0] = 0;
            n = 1;
            for (k = 1; k < 8; k++) {
                if (D_00301D60[i + 8] & (1 << (k - 1))) {
                    w->has[i][n] = k;
                    n++;
                }
            }
            w->n[i] = n;
        }
    }
}
#endif

#ifdef NON_MATCHING   /* registers */
/* Takes id out of row's picked list, closing the gap. */
void func_00558FB0(PickWork *w, s32 row, s32 unused, s32 id) {
    s32 *count = &w->count[row];
    s32 n = *count;
    s32 *p;
    s32 i;

    if (n > 0) {
        p = w->list[row];
        for (i = 0; i < n; i++, p++) {
            if (*p == id) {
                break;
            }
        }
        if (i != n) {
            for (; i < n - 1; i++, p++) {
                p[0] = p[1];
            }
            *p = -1;
            (*count)--;
        }
    }
}
#endif

typedef struct {
    u8 unk0[0xC];
    u8 first;               /* 0xC */
    u8 unkD;                /* 0xD */
} WheelState;

typedef struct {
    u8 unk0[0x77CC];
    s32 place[0x28];        /* 0x77CC: each entry's place on the wheel */
    f32 angle[0x28];        /* 0x786C */
    u8 unk790C[0];
} WheelWork;

#ifdef NON_MATCHING   /* the loop's reload of the first entry */
/* Puts the wheel's n entries at their places from entry 0. */
void func_0055B7C0(WheelState *s, u8 *w) {
    s32 n;
    s32 i;
    s32 k;

    n = *(s32 *)(w + 0x790C);
    s->first = 0;
    s->unkD = 0;
    for (i = 0; i < n; i++) {
        ((WheelWork *)w)->place[i] = i - s->first;
        if (((WheelWork *)w)->place[i] < 0) {
            ((WheelWork *)w)->place[i] += n;
        }
    }
    k = s->first;
    for (i = 0; i < n; i++) {
        ((WheelWork *)w)->angle[i] = D_00569F70[k];
        k++;
        if (k > n - 1) {
            k = 0;
        }
    }
}
#endif

/* Stops the screen's music once its movie is over (func_0034A2F0 is 0): 1 then. */
s32 func_0055C190(void) {
    switch (D_0024B084) {
    case 0:
    case 1:
        if (func_0034A2F0() == 0) {
            D_0024B084 = 0;
            func_001ADD90(0);
            return 1;
        }
        break;
    case 2:
        if (func_0034A2F0() == 0) {
            D_0024B084 = 0;
            func_001AD420(0);
            return 1;
        }
        break;
    }
    return 0;
}
