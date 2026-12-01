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

s8 func_00820F20(void) {
    return D_00825CF5[0];
}

void func_00820F30(void) {
}

u8 func_00821570(int i) {
    return D_00825D28[i];
}

void func_00822300(void) {
    CngNetAQSessionInit_online(D_0023B9B8);
    D_00825CF0[0]++;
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

void func_008244F0(s32 v) {
    D_008B910C[0] = v;
}
