/* DEMO.BIN, File 2 only: helpers of its list screens (from 0x551FC0 on): picked lists, unlock files, saved
   options and music. */
#include "common.h"
#include "demopages.h"
void *memset(void *p, s32 c, u32 n);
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
    u8 unk9[0x8F8 - 9];
    u8 unk8F8[0x871C - 0x8F8];  /* 0x8F8 */
    s32 unk871C;            /* 0x871C */
    s32 unk8720;            /* 0x8720 */
    u8 unk8724[0xAD00 - 0x8724];
} ScreenWork;                /* 0xAD00 */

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
extern DemoPages *D_0024B090;
extern u8 D_00569AC0[];
extern u8 D_00569B30[];

void func_005518F0(void *a, void *t, s32 n);
void func_00555450(void *w);
void func_0055C710(void);
void func_005548E0(void *w);
void func_00560630(void);
void func_00560730(void);
void func_0054D050(void);

extern u8 *D_0031381C[];
extern u8 D_0030809A[];
extern u8 D_00308071[];
void func_001AE8E0(s32 a);
s32 func_001D6FC0(u8 *p);
void func_001D9290(s32 a, void *p, s32 n);
void func_001D0440(s32 id);

/* Makes the screen's work (0xAD00 bytes, 64-byte aligned past the loaded file), with task's pointer
   and two saved values, and starts its textures. */
void func_00551840(void *task) {
    u8 *p;

    func_001AE8E0(0);
    p = D_0031381C[0];
    p += func_001D6FC0(p);
    p = (u8 *)(((u32)p + 0x3F) & ~0x3F);
    memset(p, 0, sizeof(ScreenWork));
    D_0024B080 = (ScreenWork *)p;
    ((ScreenWork *)p)->unk4 = task;
    func_001D9290(0, ((ScreenWork *)p)->unk8F8, 0x23);
    ((ScreenWork *)p)->unk871C = D_0030809A[0];
    ((ScreenWork *)p)->unk8720 = D_00308071[0];
    func_001D0440(0x4200);
}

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
static void func_005520A0(PickWork *w, s32 row, s32 id) {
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

extern s32 D_0024B084;
extern s32 D_0024B088;
s32 func_0034A290(void);
void func_001AD1E0(s32 a);
s32 func_001ADBA0(s32 a);
void func_001ADC30(s32 a);

/* Stops the sound, by D_0024B084 (0 or 1: waits for func_0034A290, stopping with func_001AD1E0
   when 1; 2: stops by D_0024B088's steps); 1 once done. */
s32 func_0055C210(void) {
    switch (D_0024B084) {
    case 0:
    case 1:
        if (func_0034A290() == 2) {
            if (D_0024B084 != 0) {
                func_001AD1E0(0);
            }
            return 1;
        }
        break;
    case 2:
        switch (D_0024B088) {
        case 0:
            if (!func_001ADBA0(0)) {
                break;
            }
            D_0024B088++;
        case 1:
            if (func_0034A290() == 2) {
                func_001ADC30(0);
                D_0024B088++;
                return 1;
            }
            break;
        }
        break;
    }
    return 0;
}

/* Saves the options for the screen (File 2's func_00549A50 puts them back), keeping them in range,
   then puts them back. */
void func_0055C590(void) {
    D_0023BE40->unk2C = D_00306590.unk2C;
    D_0023BE40->vibration = D_00306590.vibration;
    D_0023BE40->sound = D_00306590.sound;
    D_0023BE40->seVol = D_00306590.seVol;
    D_0023BE40->bgmVol = D_00306590.bgmVol;
    D_0023BE40->adjustX = D_00306590.adjustX;
    D_0023BE40->adjustY = D_00306590.adjustY;
    D_0023BE40->brightness = D_00306590.brightness;
    D_0023BE40->unk3D = D_00306590.unk3D;
    if (D_0023BE40->unk2C > 5) {
        D_0023BE40->unk2C = 0;
    }
    D_0023BE40->vibration &= 1;
    D_0023BE40->sound &= 1;
    if (D_0023BE40->bgmVol > 7) {
        D_0023BE40->bgmVol = 7;
    }
    if (D_0023BE40->seVol > 7) {
        D_0023BE40->seVol = 7;
    }
    if (D_0023BE40->adjustX < -10 || D_0023BE40->adjustX > 10) {
        D_0023BE40->adjustX = 0;
    }
    if (D_0023BE40->adjustY < -10 || D_0023BE40->adjustY > 10) {
        D_0023BE40->adjustY = 0;
    }
    if (D_0023BE40->brightness < 0x38 || D_0023BE40->brightness > 0xA4) {
        D_0023BE40->brightness = 0x80;
    }
    func_0055C710();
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
        if (D_0024B090->page >= 3 && D_0024B090->page < 11) {
            func_00560730();
        } else {
            func_00560630();
        }
    }
}

/* The page screens' task, with its menu work after it. */
typedef struct {
    u8 unk0;
    s8 sub;             /* 0x01 */
    u8 unk2[0x18 - 2];
    s32 unk18;          /* 0x18: the textures */
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    u8 unk28[8];
    s32 unk30;
    u8 unk34[0x58 - 0x34];
    u16 pressed;        /* 0x58: buttons pressed */
    u8 unk5A[0x228 - 0x5A];
    u8 menu[0x624];     /* 0x228: D_0024B08C */
} PageTask;

typedef struct {
    u8 unk0[0x20];
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 unk30[4];
    s32 unk34;
    u8 unk38[0x60 - 0x38];
    s32 unk60;
    u8 unk64[4];
    s32 unk68;
    u8 unk6C[0x15C - 0x6C];
    s32 wait;           /* 0x15C */
    u8 unk160[0x624 - 0x160];
} PageMenu;

extern PageMenu *D_0024B08C;
extern f32 D_0024B098;
extern f32 D_0024B09C;
extern f32 D_00249198;
extern f32 D_002491EC;
extern u8 *D_003137FC[];
void func_001B39B0(s32 n);
void func_001AEC40(void (*fn)(void));
void func_001AECB0(void (*fn)(void));
void func_001BA7A0(s32 n);
void func_001B6EF0(s32 id);
void func_001DAC70(void);
void flSndAllStop(void);
void func_001BA870(void);
void func_001DAC60(void);
void func_001AEDF0(void);
void func_005403B0(void *w);
void func_0055F720(void);
void func_005442B0(void);

/* File 2's demo screen pages: sets its work up, runs the pages (func_0054C370) until page 100, then
   goes back to the title; the background scrolls meanwhile. */
void func_0054CBB0(PageTask *w) {
    u16 pressed = w->pressed;

    D_0024B098 += D_00249198;
    if (D_0024B098 >= 512.0f) {
        D_0024B098 -= 512.0f;
    }
    D_0024B09C += D_002491EC;
    if (D_0024B09C >= 512.0f) {
        D_0024B09C -= 512.0f;
    }
    switch (w->sub) {
    case 0:
        func_001B39B0(7);
        D_0024B08C = (PageMenu *)w->menu;
        memset(D_0024B08C, 0, sizeof(PageMenu));
        D_0024B08C->unk20 = w->unk18;
        D_0024B08C->unk24 = w->unk1C;
        D_0024B08C->unk28 = w->unk20;
        D_0024B08C->unk2C = w->unk24;
        D_0024B08C->unk34 = w->unk30;
        D_0024B08C->unk60 = 0;
        D_0024B08C->unk68 = 0;
        func_001AEC40(func_005442B0);
        func_001AEC40(func_00560350);
        func_001BA7A0(10);
        D_0024B08C->wait = 10;
        w->sub++;
        break;
    case 1:
        if (--D_0024B08C->wait == 0) {
            func_001DAC70();
            func_001B6EF0(0);
            D_0024B090 = (DemoPages *)D_003137FC[0];
            memset(D_0024B090, 0, sizeof(DemoPages));
            w->sub++;
        }
        break;
    case 2:
        D_0024B090->pressed = pressed;
        func_0054C370(D_0024B090, w);
        if (D_0024B090->page == 100) {
            w->sub++;
        }
        break;
    case 3:
        func_001BA7A0(9);
        D_0024B08C->wait = 10;
        w->sub++;
        break;
    case 4:
        if (--D_0024B08C->wait == 0) {
            func_001AECB0(func_005442B0);
            func_001AECB0(func_00560350);
            func_001B39B0(6);
            flSndAllStop();
            func_001BA870();
            func_001DAC60();
            func_001AEDF0();
            func_005403B0(w);
            func_0055F720();
            return;
        }
        break;
    }
    /* match: File 1 draws the page here once set up; File 2 draws from func_00560350, and only the
       early return is left. */
    if (w->sub < 2) {
        return;
    }
}

typedef struct {
    s16 v[6];
} Item12;

extern Item12 D_0056ADC0[];     /* the page's boxes */
void func_0054BFF0(Item12 *t, s32 n, u32 color);
void func_001B4300(s32 a);
void func_001B4320(s32 x, s32 y);
void func_001B4340(s32 a);
void func_001B4370(s32 a);
void func_001B4380(u32 color);
void func_001B43C0(char *s);
s32 measure_text_width(char *s);
char **func_001C0220(s32 a);

/* The list screen's record of what is open (as func_00552160 reads PickWork's start). */
typedef struct {
    u8 unk0[8];
    s8 step;                /* 0x0008 */
    u8 unk9[0x7598 - 9];
    s32 nOpen;              /* 0x7598 */
    s32 unk759C;
    s32 open[0x80];         /* 0x75A0 */
} UnlockWork;

/* A yes/no step in the screen's work (D_0023BE40). */
typedef struct {
    u8 unk0[2];
    u8 step;                /* 0x2 */
    u8 yes;                 /* 0x3 */
    u8 unk4[0x164 - 4];
    s32 unk164;
    s32 timer;              /* 0x168 */
} ConfirmWork;

#define CW ((ConfirmWork *)D_0023BE40)

extern s16 D_0056B010[][2];     /* the four prompts' places */
extern u8 D_0056B020[];
extern u8 D_0056B068[];
extern u8 D_0056B074[];
extern u8 D_0056B080[];
extern u8 D_0056B08C[];
extern u32 D_002496B4;
extern u8 D_00313867[];         /* (File 2's options, +0xC7) */
char **func_001C1CA0(void);
void func_001AD470(void);
void func_001BA7A0(s32 a);
void func_001AEC40(void (*fn)(void));
void func_001AECB0(void (*fn)(void));
void func_001B6EF0(s32 a);
void func_00549AC0(void);
void func_0055F650(void);
void func_0055F250(void);

/* A confirmation prompt's boxes and lines (D_00313867 picks the second set). */
void func_0055F0D0(void) {
    s32 i;
    char **msg;

    msg = func_001C1CA0();
    func_0054BFF0((Item12 *)D_0056B020, 6, -1);
    func_0054BFF0((Item12 *)D_0056B068, 1, D_002496B4);
    if (D_00313867[0] == 0) {
        func_0054BFF0((Item12 *)D_0056B074, 1, -1);
    } else {
        func_0054BFF0((Item12 *)D_0056B080, 1, -1);
    }
    func_0054BFF0((Item12 *)D_0056B08C, 0xA, -1);
    func_001B4340(-2);
    func_001B4300(0x14);
    func_001B4370(0);
    func_001B4380(0x80808080);
    for (i = 0; i < 4; i++) {
        if (D_00313867[0] == 1) {
            if (i == 1) {
                continue;
            }
        } else if (i == 2) {
            continue;
        }
        func_001B4320(D_0056B010[i][0], D_0056B010[i][1]);
        func_001B43C0(msg[i]);
    }
    func_001B4300(0x14);
    func_001B4320(0x88, 0xD4);
    func_001B43C0(msg[D_00313867[0] * 2 + 4]);
    func_001B43C0(msg[D_00313867[0] * 2 + 5]);
}

/* The yes/no steps: fade in, choose (8 and 4 switch, 0x20 takes it), fade out, then act. */
#ifdef NON_MATCHING   /* the last read of yes takes v0 where the original takes v1 */
void func_0055F4C0(void *unused, u16 pad) {
    switch (CW->step) {
    case 0:
        func_001AD470();
        CW->unk164 = 0;
        CW->timer = 10;
        func_001BA7A0(10);
        CW->step++;
        CW->yes = 0;
        func_001AEC40(func_0055F250);
        break;
    case 1:
        if (--CW->timer == 0) {
            CW->step++;
        }
        break;
    case 2:
        if ((pad & 8) || (pad & 4)) {
            CW->yes ^= 1;
            func_001B6EF0(2);
        } else if (pad & 0x20) {
            func_001B6EF0(4);
            CW->step++;
        }
        break;
    case 3:
        CW->timer = 10;
        func_001BA7A0(9);
        CW->step++;
        break;
    case 4:
        if (--CW->timer == 0) {
            func_001AECB0(func_0055F250);
            if (CW->yes == 0) {
                func_00549AC0();
            } else {
                func_0055F650();
            }
        }
        break;
    }
}
#endif

extern s32 D_0028FCB0[];            /* the DMA channel and handler to remove */
extern s32 D_0028FCB8[];
extern s32 D_0024AC78;              /* the interrupt handler to remove */
extern char D_0056C6F0[];           /* the program to load */
extern char *D_002496D0;
void func_001A83F0(void);
void flPS2DmaWait(void);
void sceGsSyncPath(s32 mode, u16 timeout);
void func_001BF860(void);
void flPADDestroy(void);
void func_001BBAD0(void);
void DIntr(void);
void DisableDmac(s32 ch);
void RemoveDmacHandler(s32 ch, s32 id);
void DisableIntc(s32 ch);
void RemoveIntcHandler(s32 ch, s32 id);
void EIntr(void);
void func_001A8430(void);
void sceGsSyncVCallback(s32 fn);
void sceCdInit(s32 mode);
void sceSifExitCmd(void);
void LoadExecPS2(const char *name, s32 argc, char **argv);

/* Shuts the machine's services down and loads another program. */
void func_0055F650(void) {
    func_001AD470();
    func_001A83F0();
    flPS2DmaWait();
    sceGsSyncPath(0, 0);
    func_001BF860();
    flPADDestroy();
    func_001BBAD0();
    DIntr();
    DisableDmac(D_0028FCB0[0]);
    RemoveDmacHandler(D_0028FCB0[0], D_0028FCB8[0]);
    DisableIntc(0);
    RemoveIntcHandler(0, D_0024AC78);
    EIntr();
    func_001A8430();
    sceGsSyncVCallback(0);
    sceCdInit(5);
    sceSifExitCmd();
    LoadExecPS2(D_0056C6F0, 2, &D_002496D0);
}

/* A page's boxes (six past page 10, else fifteen) and its title (func_001C0220 0x10). */
void func_00560630(void) {
    Item12 *t = D_0056ADC0;
    char **msg;
    s32 i;
    s32 width;

    if (D_0024B090->page > 10) {
        for (i = 0; i < 6; i++, t++) {
            func_0054BFF0(t, 1, -1);
        }
    } else {
        for (i = 0; i < 15; i++, t++) {
            func_0054BFF0(t, 1, -1);
        }
    }
    func_001B4340(-2);
    func_001B4300(0x14);
    func_001B4370(0);
    func_001B4380(0x80808080);
    msg = func_001C0220(0x10);
    width = measure_text_width(msg[0]);
    func_001B4320((0x280 - width * 10) / 2, 0x32);
    func_001B43C0(msg[0]);
}

extern Item12 D_0056AE80[];
extern Item12 D_0056AF40[];
extern f32 D_00249224;
extern s16 D_002496B8[2][2];

/* A page of the demo: its boxes, the bar (page 10 has none), the two prompts and the heading (as
   File 1's func_0054CEC0). */
void func_00560730(void) {
    Item12 bar;
    Item12 *t;
    f32 len;
    s32 i;
    s32 width;
    char **msg;

    func_001B4340(-2);
    func_001B4300(0x14);
    func_001B4370(0);
    func_001B4380(0x80808080);
    func_0054BFF0(D_0056AE80, 0xF, -1);
    if (D_0024B090->page != 10) {
        len = D_0024B090->percent;
        if (len < 0.0f) {
            len = 0.0f;
        }
        for (t = D_0056AF40, i = 0; i < 3; i++, t++) {
            func_0054BFF0(t, 1, -1);
        }
        bar = *t;
        bar.v[4] = D_00249224 * len;
        func_0054BFF0(&bar, 1, -1);
        func_0054D050();
        func_001B4300(0x12);
        msg = func_001C0220(9);
        func_001B4320(D_002496B8[0][0], D_002496B8[0][1]);
        func_001B43C0(msg[0]);
        func_001B4320(D_002496B8[1][0], D_002496B8[1][1]);
        func_001B43C0(msg[1]);
    }
    func_001B4300(0x14);
    msg = func_001C0220(0x10);
    width = measure_text_width(msg[0]);
    func_001B4320((0x280 - width * 10) / 2, 0x32);
    func_001B43C0(msg[0]);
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

#ifdef NON_MATCHING   /* the count pointer's registers (10 instructions) */
/* Takes id out of row's picked list, closing the gap. */
void func_00558FB0(PickWork *w, s32 row, s32 unused, s32 id) {
    s32 *count = &w->count[row];
    s32 n = *count;
    s32 *p;
    s32 i;

    if (n > 0) {
        p = w->list[row];
        for (i = 0; i < n; p++, i++) {
            if (*p == id) {
                break;
            }
        }
        if (i == n) {
            return;
        }
        for (; i < n - 1; p++, i++) {
            p[0] = p[1];
        }
        *p = -1;
        (*count)--;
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

extern u32 D_00311D40[];

/* Flag n of D_00311D40. Static, as func_005520A0: func_00552160 keeps values in registers over both. */
static u32 func_00552120(s32 n) {
    u32 w = D_00311D40[n >> 5];

    return w & (1 << (n % 32));
}

/* Empties the pick lists and, unless step 0xA with nothing, lists the opened entries. Static: func_00556020
   keeps its mode in t4 over it. */
static void func_00552160(PickWork *w) {
    UnlockWork *u = (UnlockWork *)w;
    s32 i;
    s32 j;
    s32 n;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 0x20; j++) {
            w->list[0][i * 0x20 + j] = -1;   /* match: the lists indexed as one array */
        }
        w->count[i] = 0;
    }
    u->nOpen = 0;
    if (u->step != 0xA || u->unk759C != 0) {
        UnlockFile *files = D_0035A080;

        for (i = 0; i < 0x80; i++) {
            if (func_00552120(i) != 0) {
                n = files[i].unk2[0];            /* match: read before the stores */
                u->open[u->nOpen] = i;
                u->nOpen++;
                func_005520A0(w, n, i);
            }
        }
    }
}

/* The list screen's rows and counts (views of the screen work). */
typedef struct {
    u8 unk0[0x759C];
    s32 unk759C;            /* 0x759C */
    u8 unk75A0[0x790C - 0x75A0];
    s32 unk790C;            /* 0x790C */
    u8 unk7910[0x8B80 - 0x7910];
    s32 unk8B80;            /* 0x8B80 */
    u8 unk8B84[0xACF4 - 0x8B84];
    s32 unkACF4;            /* 0xACF4 */
} RowsWork;

extern u8 D_00308076[];
extern u8 D_00308078[];
extern s16 D_00308080[];
extern u8 D_00308088[];
extern s16 D_0030808C[];
extern s16 D_0030808E[];
s32 func_00552060(u8 *w);

/* Eight rows, and one more for the picked entries' total when there are any. */
static inline void CountRows(PickWork *w) {
    ((RowsWork *)w)->unk790C = 8;
    if (func_00552060((u8 *)w) != 0) {
        ((RowsWork *)w)->unk8B80 = ((RowsWork *)w)->unk790C;
        ((RowsWork *)w)->unk790C++;
    } else {
        ((RowsWork *)w)->unk8B80 = -1;
    }
}

/* Rebuilds the pick lists for mode (0 a plain count; 1-3 also take out the ids the options name, and id
   0x5B from row 6 while unkACF4 is set), then counts the rows. */
void func_00556020(PickWork *w, s32 mode) {
    RowsWork *r = (RowsWork *)w;

    func_00552160(w);
    switch (mode) {
    case 0:
        r->unkACF4 = 0;
        if (D_00308076[0] == 0) {
            r->unk790C = 8;
            r->unk8B80 = -1;
        } else {
            CountRows(w);
        }
        return;
    case 1:
        if (D_0030808C[0] == 0x5B) {
            r->unkACF4 = 0;
        }
        if (D_00308080[0] != 0) {
            func_00558FB0(w, D_00308078[0], 0, func_005553F0(w, D_00308080[0]));
        }
        if (r->unkACF4 != 0) {
            func_00558FB0(w, 6, 0, func_005553F0(w, 0x5B));
        }
        break;
    case 2:
    case 3:
        if (D_0030808E[0] == 0x5B) {
            r->unkACF4 = 0;
        }
        if (D_00308080[0] != 0) {
            func_00558FB0(w, D_00308078[0], 0, func_005553F0(w, D_00308080[0]));
        }
        if (D_0030808C[0] != 0) {
            func_00558FB0(w, D_00308088[0], 0, func_005553F0(w, D_0030808C[0]));
        }
        if (r->unkACF4 != 0) {
            func_00558FB0(w, 6, 0, func_005553F0(w, 0x5B));
        }
        break;
    }
    if (D_00308076[0] != 0) {
        CountRows(w);
        if (r->unk759C != 0) {
            r->unk790C++;
        }
    } else {
        r->unk790C = 8;
        r->unk8B80 = -1;
    }
}

/* The records screen's view of the screen work (D_0023BE40). */
typedef struct {
    u8 unk0;
    u8 step;                /* 0x1 */
    u8 unk2[2];
    u16 pick;               /* 0x4 */
    u16 unk6;
    u16 unk8;
    u8 unkA[0x160 - 0xA];
    s32 count;              /* 0x160 */
    u8 unk164[0x178 - 0x164];
    f32 knob;               /* 0x178 */
    f32 per;                /* 0x17C */
    u8 unk180[0x1A8 - 0x180];
    s32 unk1A8;
    s32 unk1AC;
    s32 list[0xB];          /* 0x1B0: the player's opened entries */
    s32 nList;              /* 0x1DC */
    s32 unk1E0;
    s32 unk1E4;
    u8 unk1E8[4];
    s32 nRows;              /* 0x1EC */
    s32 unk1F0;
    s32 unk1F4;
    u8 unk1F8[4];
    s32 rows[0x104];        /* 0x1FC: the items listed */
    u8 unk60C[4];
    s32 unk610;
    s32 unk614;
} RecordWork;

#define RW ((RecordWork *)D_0023BE40)

/* A player's entries in the system save: bits from 0xA28. */
typedef struct {
    u8 unk0[0xA28];
    u32 got[1];
} RecordBits;

extern Item12 D_0056B170[];     /* the records menu's boxes */
extern s16 D_0056B130[][2];     /* its lines' places */
extern s16 D_0056B148[];
extern s16 D_0056B14A[];
extern u32 D_002496B0;
char **func_001C1E80(void);
s32 func_00561230(s32 a);
s32 func_005620F0(s32 a);
s32 func_00561850(s32 id, s32 entry, s32 player);
s32 func_00561C30(s32 id, s32 player);
s32 func_00561E20(s32 id, s32 player);
void func_005403B0(void *p);
void func_001B5030(s32 a);
void func_001B39B0(s32 a);
void func_005442B0(void);
s32 func_00562490(s32 player);
void func_00562550(RecordWork *w, u32 kind, s32 b);
void func_00562A20(void *p, u16 pad, u16 hold, s32 how);
void func_00563000(void);
void func_005638A0(void);

extern char D_0056CA90[][0x100];    /* the menu's text lines */
extern char D_0056CB90[];           /* line 1 */
extern char D_0056CC90[];           /* line 2 */
extern char D_0056C8C8[];           /* formats */
extern char D_0056C8D0[];
extern char D_0056C8D8[];
extern char D_0056C8F0[];
extern char D_0056C900[];
extern char D_0056C930[];
extern char D_0056C960[];
extern char D_0056C990[];
extern char D_0056C9A8[];
extern char D_0056C9B8[];
extern char D_0056C9D0[];
extern char D_0056C9F0[];
extern char D_0056CA10[];
extern char D_0056CA18[];
extern char D_0056CA20[];
extern u8 D_00312758[];             /* per player (0x964 apart): the entries' opened bits */
extern u8 D_003137DD[];
extern s32 *D_0056B870[];           /* per character, the items listed under it (-1 ends) */
char **func_001C1E00(void);
char **func_001C1E20(void);
char **func_001C1E40(void);
char **func_001C1E60(void);
char *func_001C1EC0(s32 id);
char *func_001C1EF0(s32 id);
char *func_001C1B20(s32 i);
char *func_001C02A0(s32 id, s32 i);
u8 func_00350CE0(u8 id);
void func_00350A70(u8 player, u8 *out);

/* The system save keeps a block per player (0x964 apart) with a table per character (0x90 apart); each
   column of it has its own symbol. */
extern u8 D_00311E18[];
extern u8 D_00311E20[];
extern u8 D_00311E28[];
extern u8 D_00311E38[];
extern u8 D_00311E98[];
extern u8 D_00311EA0[];

/* A column's value for the function's player, id and entry. */
#define PERCHAR(type, base) (((type *)((base) + player * 0x964 + id * 0x90))[entry])

/* Nine more counts per character and entry, 0x118 into a player's block. */
typedef struct {
    u8 unk0[0x118];
    u16 count[9][4];
} CharTable;

/* A player's record counts in the system save (0x964 apart). */
typedef struct {
    u16 count[6];
    u8 unkC[0x964 - 0xC];
} PlayCounts;

extern PlayCounts D_0031274C[];

#define CAP9999(n) ((n) > 9999 ? 9999 : (n))

/* A character's opened bits, 0x50 into its 8-byte slot of the system save. */
typedef struct {
    u8 unk0[0x50];
    u32 got[2];
} EntryBits;

/* The items' bits in the system save. */
typedef struct {
    u8 unk0[0x28];
    u32 got[8];
} SaveBits;

static inline u32 HasBit(u32 w, s32 i) {
    return w & (1 << (i % 32));
}

#pragma optimization_level 4

/* Fills the menu with the player's records for character id, entry; how many lines. */
s32 func_00561850(s32 id, s32 entry, s32 player) {
    char **msg;
    s32 v[9];
    s32 i;
    s32 t;
    s32 h;
    s32 m;

    msg = func_001C1E00();
    memset(D_0056CA90, 0, 0x40000);
    strcpy(D_0056CA90[0], msg[0]);
    sprintf(D_0056CA90[1], D_0056C8D8, func_001C1EC0(id), func_001C1EF0(id));
    strcpy(D_0056CA90[2], msg[1]);
    h = CAP9999(PERCHAR(u16, D_00311E20));
    m = CAP9999(PERCHAR(u16, D_00311E18));
    sprintf(D_0056CA90[3], D_0056C8F0, h, msg[7], m, msg[7]);
    strcpy(D_0056CA90[5], msg[2]);
    for (i = 0; i < 9; i++) {
        v[i] = CAP9999(((CharTable *)(D_00301D60 + player * 0x964 + id * 0x90))->count[i][entry]);
    }
    sprintf(D_0056CA90[6], D_0056C900, v[0], msg[7], v[1], msg[7], v[2], msg[7]);
    sprintf(D_0056CA90[7], D_0056C930, v[3], msg[7], v[4], msg[7], v[5], msg[7]);
    sprintf(D_0056CA90[8], D_0056C960, v[6], msg[7], v[7], msg[7], msg[8], v[8], msg[7]);
    strcpy(D_0056CA90[10], msg[3]);
    t = PERCHAR(u32, D_00311E28);
    t = (u32)t > 100 * 108000 - 1 ? 100 * 108000 - 1 : t;
    h = t / 108000;
    t -= h * 108000;
    m = t / 1800;
    t -= m * 1800;
    sprintf(D_0056CA90[11], D_0056C990, h, msg[9], m, msg[10], t / 30, msg[11]);
    strcpy(D_0056CA90[13], msg[4]);
    t = PERCHAR(u32, D_00311E38);
    if ((u32)t > 999999999) {
        t = 999999999;
    }
    sprintf(D_0056CA90[14], D_0056C9A8, t, msg[12]);
    strcpy(D_0056CA90[16], msg[5]);
    sprintf(D_0056CA90[17], D_0056C9B8, PERCHAR(u16, D_00311EA0), msg[7]);
    strcpy(D_0056CA90[19], msg[6]);
    sprintf(D_0056CA90[20], D_0056C9B8, PERCHAR(u16, D_00311E98), msg[7]);
    return 22;
}

#pragma optimization_level reset

/* Fills the menu with character id's name line and the entry titles the player has opened; how many lines. */
s32 func_00561C30(s32 id, s32 player) {
    char **title;
    char *a;
    char *b;
    s32 n;
    s32 i;
    EntryBits *got;

    memset(D_0056CA90, 0, 0x40000);
    title = func_001C1E40();
    n = 0;
    strcpy(D_0056CA90[0], title[0]);
    n++;
    if (D_003137DD[0] == 0) {
        a = func_001C1EC0(id);
        b = func_001C1EF0(id);
        sprintf(D_0056CA90[n], D_0056C9D0, a, b, func_00350CE0(id));
    } else {
        a = func_001C1EC0(id);
        b = func_001C1EF0(id);
        sprintf(D_0056CA90[n], D_0056C9F0, a, b, func_00350CE0(id));
    }
    if (HasBit(((u32 (*)[0x259])D_00312758)[player][id >> 5], id)) {
        n++;
        got = (EntryBits *)(D_00301D60 + id * 8);
        for (i = 0; i < 0x40; i++) {
            if (got->got[i >> 5] & (1 << (i & 0x1F))) {
                sprintf(D_0056CA90[n], D_0056CA10, func_001C02A0(id, i));
                n++;
            }
        }
    }
    return n + 1;
}

#ifdef NON_MATCHING   /* 7 instructions differ: two registers swapped in the second pass */
/* Fills the menu with the opened items of character id's range and those listed under it, and picks them
   into the work's rows; how many lines. */
s32 func_00561E20(s32 id, s32 player) {
    char *a;
    s32 *p;
    s32 *only;
    char **title;
    s32 first;
    s32 base;
    s32 n;
    s32 g;
    s32 i;
    s32 k;

    memset(D_0056CA90, 0, 0x40000);
    title = func_001C1E60();
    RW->nRows = 0;
    for (i = 0; i < 0x104; i++) {
        RW->rows[i] = -1;
    }
    n = 0;
    strcpy(D_0056CA90[0], title[0]);
    a = func_001C1EC0(id);
    sprintf(D_0056CB90, D_0056C8D8, a, func_001C1EF0(id));
    k = id - 1;
    if (k < 0) {
        k = 0;
    }
    n += 2;
    first = k * 20 + 0xA0;
    for (i = first; i < first + 20; i++) {
        if (((SaveBits *)D_00301D60)->got[i / 32] & (1 << (i % 32))) {
            sprintf(D_0056CA90[n], D_0056CA10, func_001C1B20(i));
            n++;
            RW->rows[RW->nRows++] = i;
        }
    }
    for (g = 0; g < 8; g++) {
        only = D_0056B870[id];
        base = g * 20;
        for (i = base; i < base + 20; i++) {
            if (((SaveBits *)D_00301D60)->got[i / 32] & (1 << (i % 32))) {
                for (p = only; *p != -1; p++) {
                    if (*p == i) {
                        sprintf(D_0056CA90[n], D_0056CA10, func_001C1B20(i));
                        n++;
                        RW->rows[RW->nRows++] = i;
                        break;
                    }
                }
            }
        }
    }
    return n;
}
#endif

/* Fills the menu with the player's record counts and the four values of func_00350A70; how many lines. */
s32 func_005620F0(s32 player) {
    u8 got[4];
    s32 line;
    char **msg;

    msg = func_001C1E20();
    memset(D_0056CA90, 0, 0x40000);
    line = 0;
    strcpy(D_0056CA90[line], msg[0]);
    strcpy(D_0056CA90[line + 1], msg[1]);
    sprintf(D_0056CA90[line + 2], D_0056CA18, CAP9999(D_0031274C[player].count[0]), msg[7]);
    strcpy(D_0056CA90[line + 4], msg[2]);
    func_00350A70(player, got);
    if (D_003137DD[0] == 0) {
        sprintf(D_0056CA90[line + 5], D_0056C8C8, msg[8], got[0]);
        sprintf(D_0056CA90[line + 6], D_0056C8C8, msg[9], got[1]);
        sprintf(D_0056CA90[line + 7], D_0056C8C8, msg[10], got[2]);
        line += 8;
        sprintf(D_0056CA90[line], D_0056C8C8, msg[11], got[3]);
    } else {
        sprintf(D_0056CA90[line + 5], D_0056C8D0, msg[8], got[0]);
        sprintf(D_0056CA90[line + 6], D_0056C8D0, msg[9], got[1]);
        sprintf(D_0056CA90[line + 7], D_0056C8D0, msg[10], got[2]);
        line += 8;
        sprintf(D_0056CA90[line], D_0056C8D0, msg[11], got[3]);
    }
    strcpy(D_0056CA90[line + 2], msg[3]);
    sprintf(D_0056CA90[line + 3], D_0056CA18, CAP9999(D_0031274C[player].count[1]), msg[7]);
    strcpy(D_0056CA90[line + 5], msg[4]);
    sprintf(D_0056CA90[line + 6], D_0056CA18, CAP9999(D_0031274C[player].count[2]), msg[7]);
    strcpy(D_0056CA90[line + 8], msg[5]);
    sprintf(D_0056CA90[line + 9], D_0056CA20, msg[12], CAP9999(D_0031274C[player].count[3]), msg[7]);
    sprintf(D_0056CA90[line + 10], D_0056CA20, msg[13], CAP9999(D_0031274C[player].count[4]), msg[7]);
    strcpy(D_0056CA90[line + 12], msg[6]);
    sprintf(D_0056CA90[line + 13], D_0056CA18, CAP9999(D_0031274C[player].count[5]), msg[7]);
    return line + 15;
}

/* Lists player's opened entries (1-0xB) into the work's list; how many. */
s32 func_00562490(s32 player) {
    RecordBits *bits;
    s32 i;

    RW->nList = 0;
    for (i = 0; i < 0xB; i++) {
        RW->list[i] = -1;
    }
    i = 1;
    bits = (RecordBits *)((u8 (*)[0x964])D_00301D60)[player];
    for (; i <= 0xB; i++) {
        if (bits->got[i >> 5] & (1 << (i % 32))) {
            RW->list[RW->nList] = i;
            RW->nList++;
        }
    }
    return RW->nList;
}

/* A scroll bar's knob (len long) and step for n entries, rows shown (most without scrolling). */
static inline void SetScroll(RecordWork *w, s32 n, s32 most, s32 rows, f32 len) {
    f32 share;

    if (n <= most) {
        share = 0.0f;
    } else {
        share = (f32)rows / (f32)n;
    }
    if (n - rows <= 0) {
        w->knob = len;
        w->per = 0.0f;
    } else {
        w->knob = len * share;
        w->per = (len - w->knob) / ((f32)(n - 1) - (f32)(rows - 1));
    }
}

/* Fills the picked list (kind) and sets its scroll bar. */
void func_00562550(RecordWork *w, u32 kind, s32 b) {
    s32 n;

    switch (kind) {
    case 0:
        kind = func_00561230(b);
        break;
    case 1:
        kind = func_005620F0(b);
        break;
    case 2:
        kind = RW->nList;
        SetScroll(w, kind, 4, 5, 200.0f);
        return;
    case 3:
        kind = func_00561850(w->unk1A8, w->unk1AC, b);
        break;
    case 4:
        w->unk610 = 0;
        w->unk614 = 0;
        kind = func_00561C30(w->unk1A8, b);
        break;
    case 5:
        w->unk1F0 = 0;
        w->unk1F4 = 0;
        n = func_00561E20(w->unk1A8, b);
        SetScroll(w, n, 8, 8, 120.0f);
        w->count = (s16)n;
        return;
    }
    SetScroll(w, kind, 13, 13, 200.0f);
    w->count = (s16)kind;
}

/* The records menu: back, or one of the two lists (0x20), picked with 1 and 2. */
void func_005627B0(void *p, u16 pad, u16 hold) {
    switch (RW->step) {
    case 0:
        RW->step++;
        func_001AEC40(func_005442B0);
        func_001AEC40(func_00563000);
    case 1:
        if (pad & 0x10) {
            func_001B6EF0(1);
            func_001B5030(0);
            func_001B39B0(6);
            func_001AECB0(func_005442B0);
            func_001AECB0(func_00563000);
            func_005403B0(p);
        } else if (pad & 0x20) {
            func_001B6EF0(4);
            RW->unk6 = 0;
            RW->unk8 = 0;
            switch (RW->pick) {
            case 0:
                func_00562490(1);
                RW->unk1E0 = 0;
                RW->unk1E4 = 0;
                RW->step = 2;
                func_00562550((RecordWork *)D_0023BE40, RW->unk6, 1);
                func_001AECB0(func_00563000);
                func_001AEC40(func_005638A0);
                break;
            case 1:
                func_00562490(0);
                RW->unk1E0 = 0;
                RW->unk1E4 = 0;
                RW->step = 3;
                func_00562550((RecordWork *)D_0023BE40, RW->unk6, 0);
                func_001AECB0(func_00563000);
                func_001AEC40(func_005638A0);
                break;
            case 2:
                break;
            }
        } else if ((hold & 1) && RW->pick != 0) {
            RW->pick--;
            func_001B6EF0(2);
        } else if ((hold & 2) && RW->pick != 1) {
            func_001B6EF0(2);
            RW->pick++;
        }
        break;
    case 2:
        func_00562A20(p, pad, hold, 1);
        break;
    case 3:
        func_00562A20(p, pad, hold, 0);
        break;
    case 4:
        break;
    }
}

/* The records menu drawn: its boxes, the picked line lit, title and prompts. */
void func_00563000(void) {
    Item12 box;
    s32 i;
    s32 y;
    char **msg;
    s32 width;

    func_0054BFF0(D_0056B170, 7, -1);
    for (i = 0; i < 2; i++) {
        box = D_0056B170[i + 7];
        if (i == RW->pick) {
            func_0054BFF0(&box, 1, D_002496B4);
        } else {
            func_0054BFF0(&box, 1, D_002496B0);
        }
    }
    msg = func_001C1E80();
    func_001B4340(-2);
    func_001B4300(0x18);
    func_001B4370(0);
    func_001B4380(0x80808080);
    width = measure_text_width(msg[0]);
    func_001B4320((0x280 - width * 12) / 2, D_0056B130[0][1]);
    func_001B43C0(msg[0]);
    func_001B4300(0x14);
    for (i = 1; i < 3; i++) {
        y = D_0056B130[i][1];
        width = measure_text_width(msg[i]);
        func_001B4320((0x280 - width * 10) / 2, y);
        func_001B43C0(msg[i]);
    }
    func_001B4300(0x14);
    func_001B4320(D_0056B148[0], D_0056B14A[0]);
    func_001B43C0(msg[6]);
}
