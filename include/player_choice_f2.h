/* FILE 2 ONLY | include > player_choice_f2.h */
#ifndef PLAYER_CHOICE_F2_H
#define PLAYER_CHOICE_F2_H

#include "common.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"
#include "effect.h"

extern DrawObjFull gPlayers[];
extern EnemyRowByte D_00760672[];
extern u8 D_0073C220[3][8][5];
extern u8 D_0073C248[8][5];
extern u16 D_0073C2D0[];
extern u8 gBestTargetKind;
extern u8 gBestTargetIndex;
extern f32 D_0024B13C;

f32 Enemy_MeasurePlayerDistance(Thing *t, s8 p);
s32 get_session_mode_byte(void);
s32 Enemy_CanTargetPlayerF2();

void Enemy_PickBestPlayer(ActorF2 *t, s16 range);
void Enemy_LoadTargetPriorities(ActorF2 *t);

#endif
