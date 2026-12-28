/* BOTH GAMES | include > game_enemies_g_mutant_decls.h */
#ifndef GAME_ENEMIES_G_MUTANT_DECLS_H
#define GAME_ENEMIES_G_MUTANT_DECLS_H

#include "common.h"
#include "thing.h"

extern u8 gGMutantFlinchMotionsSide1[8];
extern u8 gGMutantFlinchMotionsSide2[8];
extern f32 D_0023BF20;
extern s8 D_0023BF2C;
extern u16 D_0070BF30[];
extern s16 gLoopIndex;

extern void (*D_006E0500[])(Thing *);
extern void (*D_006E0550[])(Thing *);
extern void (*jtbl_006E0520[])(Thing *t);
extern s16 D_006DF5F0[];
extern s16 D_006DF5F6[];
extern void (*jtbl_006E0530[])(Thing *); /* the steps of action 3 */
extern void (*D_006E0570[])(Thing *t); /* the steps of action 5 */
extern void (*jtbl_00721290[])(Thing *); /* the steps of action 3 */
extern u8 D_006E0730[][6]; /* the patterns: steps of action 5, 0xFF ends one */
extern u8 D_006E0690[][5]; /* per variation: each layer's motion bank */
extern s16 D_00720774[][3];
extern u8 D_007213E0[][5];

s32 Motion_PassesFrame(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void Shot_Create(DrawObjFull *owner, f32 *matrix, f32 *pos, s16 *rot, s32 item, s32 variant);

#endif
