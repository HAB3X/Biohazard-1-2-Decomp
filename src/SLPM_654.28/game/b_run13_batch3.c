/* GAME.BIN (File 1 only): the random action pickers of the 0x6C4000 and 0x6D3A00 actor groups. */

#include "common.h"
#include "thing.h"

extern s16 D_0023C000;
extern u8 D_0023BFF8;
extern s16 D_0023B2F0[4];
extern s16 D_0023C034;
extern u8 D_0023C02C;
extern s16 D_0023B3D0[4];
extern u8 D_0023BF7C;
extern Thing *D_0023BFF4;
extern u8 D_00707BA0[][4];
extern u8 D_00707BE0[][4];
extern u8 D_00707BE3[];
extern u8 D_00707C20[][4];
extern u8 D_00707C23[];
extern u8 D_007092B0[][4];

u16 func_001ADEF0(s32 n);
s32 func_006C45B0(Thing *t);
s8 func_006C4A00(Thing *t);
s32 func_006D4380(Thing *t);
void func_006D3F80(Thing *t);
s16 draw_signed_byte_row_value_divide_clock_factor_and_replace_zero_candidate(u8 row);

/* Picks a new four-step action for the actor from the table row the dice choose and arms its wait, unless the actor's state check refuses. */
void func_006C44D0(Thing *t) {
    s32 i;

    if (func_006C45B0(t) == 0) {
        func_006C4A00(t);
        D_0023BFF8 = func_001ADEF0(1) & 0xF;
        for (D_0023C000 = 0; (i = D_0023C000) < 4; D_0023C000++) {
            t->act[i] = D_00707BA0[D_0023BFF8][i];
        }
        t->act[2] = 0xFF;
        t->unkE = D_0023B2F0[func_001ADEF0(1) & 3];
        t->unkE = t->unkE / D_0023BF7C;
    }
}

/* As func_006C44D0 for a three-step row: also copies the row's fourth byte into the actor and clears the last step. */
void func_006C4640(Thing *t) {
    s32 i;

    if (func_006C45B0(t) == 0) {
        D_0023BFF8 = func_001ADEF0(1) & 0xF;
        for (D_0023C000 = 0; (i = D_0023C000) < 3; D_0023C000++) {
            t->act[i] = D_00707BE0[D_0023BFF8][i];
        }
        t->act[2] = 0xFF;
        t->act[3] = 0;
        t->unkD65 = D_00707BE3[D_0023BFF8 * 4];
        t->unkE = D_0023B2F0[func_001ADEF0(1) & 3];
        t->unkE = t->unkE / D_0023BF7C;
    }
}

/* As func_006C4640, also timing its next move from the actor's step row; a player of mode 2 turns step 2 into step 1. */
void func_006C4730(Thing *t) {
    s32 i;

    if (func_006C45B0(t) == 0) {
        D_0023BFF8 = func_001ADEF0(1) & 0xF;
        for (D_0023C000 = 0; (i = D_0023C000) < 3; D_0023C000++) {
            t->act[i] = D_00707C20[D_0023BFF8][i];
        }
        t->act[2] = 0xFF;
        t->unkD65 = D_00707C23[D_0023BFF8 * 4];
        t->unkE = D_0023B2F0[func_001ADEF0(1) & 3];
        t->unkE = t->unkE / D_0023BF7C;
        t->unk12 = draw_signed_byte_row_value_divide_clock_factor_and_replace_zero_candidate(t->unkC88);
        if (D_0023BFF4->unkB9B == 2 && t->act[1] == 2) {
            t->act[1] = 1;
        }
    }
}

/* Picks a new action for the 0x6D3A80 actor from the table row the dice choose, after the actor's own set-up, and arms its wait. */
void func_006D3A80(Thing *t) {
    s32 i;

    if (func_006D4380(t) == 0) {
        func_006D3F80(t);
        D_0023C02C = func_001ADEF0(1) & 0xF;
        for (D_0023C034 = 0; (i = D_0023C034) < 4; D_0023C034++) {
            t->act[i] = D_007092B0[D_0023C02C][i];
        }
        t->act[2] = 0xFF;
        t->unkE = D_0023B3D0[func_001ADEF0(1) & 3];
        t->unkE = t->unkE / D_0023BF7C;
    }
}
