/* FILE 2 ONLY | include > caterpillar_dives_f2.h */
#ifndef CATERPILLAR_DIVES_F2_H
#define CATERPILLAR_DIVES_F2_H

#include "common.h"
#include "enemy_updates_and_steps_f2.h"

extern u8 gFrameStep;
extern EnemyRowByte gEnemySetsReleased[];
extern EnemyRowByte gEnemySetsStartDelay[];
extern EnemyRowByte D_0071A05A[];
extern FourFloats **D_007350C4[];

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void flvecApplyMat33(void *out, const void *v, const void *m);
void Nav_GetNodePos();
s8 flGetHierarchySI();
s32 Caterpillar_IsRoomOwner();
void or_primary_motion_track_flags_82();
void Sound_StartFromBank();

void Caterpillar_TurnRound(ActorF2 *o);
void Caterpillar_DiveAndComeUp(ActorF2 *o);
void Caterpillar_WaitThenComeOut(ActorF2 *o);
void Caterpillar_RiseAndLunge(ActorF2 *o);

#endif
