/* NETWK.BIN: the browser's poster-page steps (Monster Hunter 1's lb_z50.c; the asm carries MH1's names). */
#define bsSys D_0023C090
#include "mh1/lobby_f.h"
extern u8 *bsSys;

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
