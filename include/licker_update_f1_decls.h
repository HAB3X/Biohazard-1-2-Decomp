/* BOTH GAMES | include > licker_update_f1_decls.h */
#ifndef LICKER_UPDATE_F1_DECLS_H
#define LICKER_UPDATE_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "enemy_knock.h"
#include "game_enemies_licker_types.h"

typedef struct {
    s16 x, y, z, w;
} LickerAngles4;



extern f32 D_0047092C[];
extern void (*gLickerActions[])(void *t);
extern KnockDef D_006DBC98[2];     /* how far a blow shakes it */
f32 Enemy_MeasureTargetDistance(void *t, void *target);
s16 Licker_GetHeadingToPoint(void *t, f32 *pos);
void Enemy_DecayKnockDown(Thing *t);
s32 Licker_TakeHit(Thing *t);
void Licker_SetStepTimers(void *t);
void Enemy_SendChangedMessage(Thing *t, s32 se);
void Licker_ApplyMotionMovement(DrawObjFull *o);
void *memset(void *p, s32 c, u32 n);
void Licker_PitchToSlope(Thing *t);
void Enemy_AddToHittableList(Thing *t);
void Licker_StepOntoWallAhead(void *t);
void Licker_FollowSurfaceEdge(Thing *t);
void Licker_BuildMatrixAndMove(Thing *t);
int is_session_submode_1_or_2(void);
#endif
