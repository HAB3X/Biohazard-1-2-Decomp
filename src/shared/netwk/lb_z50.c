/* NETWK.BIN: the browser's poster-page steps (Monster Hunter 1's lb_z50.c; the asm carries MH1's names). */
#define bsSys D_0023C090
#include "mh1/lobby_f.h"
#include "netwk_browser.h"
#include "netwk_ver.h"
extern u8 *bsSys;

#ifdef VERSION_F2
extern u8 f2_D_0024B328;      /* File 2 only: cleared when a browser request answers, set while idle */
#endif

/* The four poster-page steps have the same body: each advances the browser's step counter (bsSys byte 2). */

// src: MH1 0x005F2940
void BsPoster01_PostData1(void) {
    void *temp_a0;

    temp_a0 = bsSys;
    F(u8, temp_a0, 2) = (u8) (F(u8, temp_a0, 2) + 1);
}

// src: MH1 0x005F2960
void BsPoster02_PostData2(void) {
    void *temp_a0;

    temp_a0 = bsSys;
    F(u8, temp_a0, 2) = (u8) (F(u8, temp_a0, 2) + 1);
}

// src: MH1 0x005F2980
void BsPoster03_PostData3(void) {
    void *temp_a0;

    temp_a0 = bsSys;
    F(u8, temp_a0, 2) = (u8) (F(u8, temp_a0, 2) + 1);
}

// src: MH1 0x005F29A0
void BsPoster04_PostData4(void) {
    void *temp_a0;

    temp_a0 = bsSys;
    F(u8, temp_a0, 2) = (u8) (F(u8, temp_a0, 2) + 1);
}

s32 func_0056ED60(void *);
extern s32 D_0023C05C;
extern u8 *D_0023C090;

typedef struct { char *url; s8 unk4; s8 unk5; } NetBsResult;

void func_00561880(void) {
    NetBsResult *r = (NetBsResult *)func_0056ED60(D_0023C08C->unk4F97C);

    if (r != 0) {
#ifdef VERSION_F2
        f2_D_0024B328 = 0;
#endif
        switch (r->unk4) {
        case 0:
            if (r->unk5 == 9) {
                if (++*((u8 *)D_0023C08C + 0x60DCC) != BY_GAME(3, 2)) {
                    D_0023C05C = 0;
                    D_0023C090[1] = 0;
                    D_0023C090[2] = 0;
                } else {
                    D_0023C090[1] = 2;
                }
            } else {
                D_0023C090[1] = 2;
            }
            break;
        default:
            D_0023C090[1] = 2;
            break;
        }
    }
}

void func_00561950(void) {
    if (func_0056ED60(D_0023C08C->unk4F97C) != 0) {
#ifdef VERSION_F2
        f2_D_0024B328 = 0;
#endif
        D_0023C05C = -1;
        D_0023C090[1] = 3;
    }
}
