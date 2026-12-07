#include "common.h"
#include "game.h"
#include "gamedecl.h"
#include "options.h"

extern u32 D_0048AC10[][0x10];
s32 is_idle(void);

void PlayerFlag_Set(u32 n, u8 player) {
    if (n < 0x200) {
        if (is_idle() == 1) {
            D_0048AC10[player][n >> 5] |= 1 << (n & 0x1F);
        } else {
            D_0048AC10[0][n >> 5] |= 1 << (n & 0x1F);
        }
    }
}

void PlayerFlag_Clear(u32 n, u8 player) {
    if (n < 0x200) {
        if (is_idle() == 1) {
            D_0048AC10[player][n >> 5] &= ~(1 << (n & 0x1F));
        } else {
            D_0048AC10[0][n >> 5] &= ~(1 << (n & 0x1F));
        }
    }
}
