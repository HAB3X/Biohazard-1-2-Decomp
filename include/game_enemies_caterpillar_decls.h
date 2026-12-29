/* BOTH GAMES | include > game_enemies_caterpillar_decls.h */
#ifndef GAME_ENEMIES_CATERPILLAR_DECLS_H
#define GAME_ENEMIES_CATERPILLAR_DECLS_H

#include "common.h"
#include "thing.h"
#include "actor_f2.h"

s32 Caterpillar_IsPlayerNearAfterFrame(ActorF2 *a, f32 frame);
s32 Caterpillar_SetGoalToNearestNode(ActorF2 *a, s32 node);
extern s16 D_249FC8[4];
void Caterpillar_ChooseNextF2(ActorF2 *a, s32 x);
s32 test_byte_is_one_or_five(void *o);

extern void (*gCaterpillarMoveSteps[])(Thing *t);
extern u8 gCaterpillarRandom;
extern u8 gCaterpillarMovePicks[];
extern u8 gCaterpillarTargetPicks[];
extern u8 D_006D74C1[];
extern u8 D_006D74C3[];
extern u8 gCaterpillarNearPicks[];
extern u8 D_006D7501[];
extern u8 D_006D7503[];
extern void (*gCaterpillarCrawlSteps)(Thing *t);
extern void (*gCaterpillarActions[])(Thing *t);  /* its actions */
s32 Caterpillar_IsRoomOwner();
extern void (*jtbl_249FB0)(Thing *t);
extern void (*jtbl_249FB8)(Thing *t);
extern void (*jtbl_0073C600[])(Thing *t);
extern void (*jtbl_0073C630[])(Thing *t);
extern s16 gCaterpillarLoop;
s32 Caterpillar_WaitIfNotRoomOwner();
extern s16 D_0073C524[];
extern u8 D_0073C928[];
extern f32 D_00239E4C;
extern s8 D_24B1FC;
extern s16 gCaterpillarChaseMotion[];
extern void (*jtbl_0073C660[])(Thing *);

#endif
