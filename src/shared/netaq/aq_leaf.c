/* Small functions of the AQ session layer (netaq), decompiled by hand. */
#include "mh1/types.h"

void *memcpy(void *, const void *, int);
void *memset(void *, int, int);
void CngNetAQcommandExec(void);
void func_001CCB50(int, int);
void CngNetAQSessionInit_online(int);
void CngNetAQSessionExit(int);
void CngNetAQSessionExit_online(int);

extern u8 D_0023C280;
extern u32 D_0023C284;
extern s32 D_0023C288;
extern s32 D_0023B9B8;
extern u8 D_00825CF0[];
extern s8 D_00825CF5[];
extern u8 D_00825D28[];
extern u8 D_008B4C40[];
extern s32 D_008B910C[];
extern u8 D_00301D60[];
typedef struct { s8 used; u8 pad[0x2F]; } AQSLOT;
extern AQSLOT D_0035E270[];
extern s8 D_003065CA[];

extern u8 D_00825400[][3];
extern u8 D_00825410[], D_00825610[];
extern u8 D_00825810[][4];
extern u16 D_003065AC[];
extern u8 D_0048BF7D[];
void func_00822800(int chan, u8 *msg, int mode, u8 seq);
extern u8 lbShop[][0x24];
extern u8 D_008B4BB3[][0x24];

s8 func_00820F20(void) {
    return D_00825CF5[0];
}

void func_00820F30(void) {
}

/* 1 if player i (0-3) is the one the table D_00825810 gives for the current id D_003065AC */
s32 func_008214A0(s32 i) {
    u16 r;

    if (i > 3) {
        return 0;
    }
    r = D_003065AC[0];
    if (r >= 0x80) {
        return 0;
    }
    return (u8)i == D_00825810[r][0];
}

u8 func_00821570(int i) {
    return D_00825D28[i];
}

/* the table D_00825810's byte for id i, or -1 (out of range or 0xFF) */
s32 func_00821590(s32 i) {
    s32 v;

    if (i >= 0x80) {
        return -1;
    }
    v = D_00825810[i][0];
    if (v == 0xFF) {
        return -1;
    }
    return v;
}

/* how many of the 4 entries of D_00825400 are in use (not 0xFF) */
s32 func_008219A0(void) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_00825400[i][0] != 0xFF) {
            n++;
        }
    }
    return n;
}

void func_00822300(void) {
    CngNetAQSessionInit_online(D_0023B9B8);
    D_00825CF0[0]++;
}

/* copies the 0x200-byte table D_00825810 into D_00825610 and D_00825410 */
void func_008223D0(void) {
    memcpy(D_00825610, D_00825810, 0x200);
    memcpy(D_00825410, D_00825810, 0x200);
}

void func_00822420(void) {
    CngNetAQcommandExec();
}

void func_008229C0(void) {
    CngNetAQSessionExit(D_0023B9B8);
    D_003065CA[0] = 0;
    D_003065CA[1] = 0;
}

void func_008229F0(void) {
    CngNetAQSessionExit_online(D_0023B9B8);
    D_003065CA[0] = 0;
    D_003065CA[1] = 0;
}

void func_00822A20(void) {
    func_001CCB50(1, 11);
}

void func_00822DC0(void *dst) {
    memcpy(dst, D_008B4C40, 0x800);
}

/* clamps a time to 999,999,999 */
void func_00822D40(u32 t) {
    if (t > 999999999) {
        t = 999999999;
    }
    D_0023C284 = t;
}

void func_00822DA0(s32 *a, u32 *b) {
    *a = D_0023C288;
    *b = D_0023C284;
}

void func_00824360(u8 v) {
    D_0023C280 = v;
}

u8 func_00824370(void) {
    return D_0023C280;
}

void func_00824380(u8 i) {
    memset(D_00301D60 + i * 12 + 0x4154, 0, 12);
}

/* the free slots of a table of 50 (0x30 bytes each) */
int func_008243B0(void) {
    int n = 0;
    int i;
    AQSLOT *p = D_0035E270;

    for (i = 0; i < 50; i++, p++) {
        if (p->used == 0) {
            n++;
        }
    }
    return n;
}

/* sets the flag byte of the lbShop entry (of 4) whose id byte is id */
void func_00824490(s32 id) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (id == (s8)lbShop[i][1]) {
            D_008B4BB3[i][0] = 1;
            return;
        }
    }
}

void func_008244F0(s32 v) {
    D_008B910C[0] = v;
}
