/* FILE 2 ONLY | include > choosing_a_goal_f2_decls.h */
#ifndef CHOOSING_A_GOAL_F2_DECLS_H
#define CHOOSING_A_GOAL_F2_DECLS_H

#include "common.h"

void func_006605C0(s32 a, u8 b);
s32 func_007E9AD0(DrawObjFull *, s32);
extern u16 D_003137BE[];
typedef struct {
    s32 stage;
    u8 *rows;
    u32 count;
} StageRows;
typedef struct {
    s32 stage;
    u8 *rows;
} StageAreas;
extern StageRows D_007F23C0[];
extern StageAreas D_008391A0[];

#endif
