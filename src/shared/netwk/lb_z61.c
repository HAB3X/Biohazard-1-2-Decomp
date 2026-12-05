/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z61.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsCur D_0023C094
#define bsSys D_0023C090
#include "mh1/lobby_f.h"
extern u8 * bsCur;
extern u8 * bsSys;

#include "netwk_browser.h"
#include "netwk_ver.h"
void *memset(void *, int, unsigned int);
char *strcpy(char *, const char *);
extern u8 *D_0023C090;
void BsUrlSet(void *, char *);

void SetNextURL(char *url) {
    memset(D_0023C090 + 0x3B, 0, 0x100);
    strcpy((char *)D_0023C090 + 0x3B, url);
    BsUrlSet(D_0023C08C->unk4F97C, (char *)D_0023C090 + 0x3B);
}

// src: MH1 0x005FD3B0
void ScrollXY(s32 arg0, s32 arg1) {
    void *temp_a0;
    void *temp_a2;

    temp_a2 = bsSys;
    F(s32, temp_a2, 4) = (F(s32, temp_a2, 4) + arg0);
    temp_a0 = bsSys;
    F(s32, temp_a0, 8) = (F(s32, temp_a0, 8) + arg1);
    F(s8, bsCur, 4) = 0;
}

void func_0058D440(void);
void func_0058D450(void);
extern u8 *D_0023C094;

extern s32 D_0023C05C;

void func_0056CA50(s32 dx, s32 dy, u8 kind) {
    switch (kind) {
    case 1:
    case 2:
    case 3:
    case 4:
        *(s32 *)(D_0023C090 + 4) += dx;
        *(s32 *)(D_0023C090 + 8) += dy;
        break;
    case 5:
    case 6:
        D_0023C094[5] += (u8)dy;
        break;
    }
    *(s32 *)((u8 *)D_0023C08C + 0x69018) = 2;
    D_0023C094[3] = kind;
}

void func_0056CAD0(s8 result) {
    D_0023C05C = result;
    D_0023C090[1] = 3;
    D_0023C090[2] = 0;
    D_0023C090[3] = 0;
}

void func_0056CB00(u8 sound) {
    switch (sound) {
    case 0:
        func_0058D450();
        break;
    case 1:
        func_0058D440();
        break;
    }
    D_0023C094[1] = 0;
    D_0023C08C->unk68E85 = 1;
}

s32 func_0056C450(void);
void To_NetErrorDialog(s32);

void SetNextURL(char *);
s32 strcmp(const char *, const char *);
extern char D_008B5BCC[];
s32 func_0056C6C0(void);
void To_BodyMain_RcvSrc(void);
void func_0056C790(void);

s32 func_0056CFD0(void) {
    if (*((u8 *)D_0023C08C + 0x60DCB) != 1) {
        return 0;
    }
    SetNextURL((char *)D_0023C08C->unk4F7A0);
    if (++*((u8 *)D_0023C08C + 0x60DCC) != BY_GAME(3, 2)) {
        if (strcmp((char *)D_0023C08C->unk4F7A0, D_008B5BCC) == 0) {
            func_0056C6C0();
            To_BodyMain_RcvSrc();
        } else {
            func_0056C790();
        }
        return 2;
    }
    return 0;
}

s32 func_0056D090(void) {
    if (++*((u8 *)D_0023C08C + 0x60DCC) != BY_GAME(3, 2)) {
        if ((s8)func_0056C450() == 1) {
            return 1;
        }
    }
    D_0023C090[0x30] = 0;
    *((u8 *)D_0023C08C + 0x60DCA) = 3;
    To_NetErrorDialog(0);
    D_0023C094[2] = 1;
    return 2;
}
