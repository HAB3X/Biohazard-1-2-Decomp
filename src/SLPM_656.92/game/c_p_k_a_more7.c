#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"

extern u16 D_003065B2[];
extern u8 D_0048BF50[];
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void Job_Clear(void *j);
void func_006FC230(u8 *j, DrawObjFull *a);
void func_00714370(u8 *j, DrawObjFull *a);

void func_006FC230(u8 *j, DrawObjFull *a) {
    if ((FIELD(a, u8, 0xBB4) == 0 || FIELD(a, u16, 0x1E2) == D_003065B2[0]) && D_0048BF50[0] == 0 && (a->unkBA4 & 0x40)) {
        j[4] = j[3];
        j[3] = 3;
        return;
    }
    PlayerFlag_Put(*(s32 *)(j + 0x60), 0, j[0x100]);
    PlayerFlag_Put(*(s32 *)(j + 0x64), 0, j[0x100]);
    Job_Clear(j);
}

void func_00714370(u8 *j, DrawObjFull *a) {
    if ((FIELD(a, u8, 0xBB4) == 0 || FIELD(a, u16, 0x1E2) == D_003065B2[0]) && D_0048BF50[0] == 0 && (a->unkBA4 & 0x40)) {
        j[4] = j[3];
        j[3] = 3;
        return;
    }
    PlayerFlag_Put(*(s32 *)(j + 0x60), 0, j[0x100]);
    PlayerFlag_Put(*(s32 *)(j + 0x64), 0, j[0x100]);
    Job_Clear(j);
}
