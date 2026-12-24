/* BOTH GAMES | include > player_22_f2_decls.h */
#ifndef PLAYER_22_F2_DECLS_H
#define PLAYER_22_F2_DECLS_H

#include "common.h"
#include "actor_f2.h"

extern s8 gCharacterCount;
void start_motion_on_unmarked_tracks(Thing *t, s16 motion,
s32 blend, f32 start);

extern u8 D_0024B2F0;

extern s16 D_0024B2F8;

extern u8 D_00750280[][4];

extern u8 D_00750283[];

extern s16 D_0024A5D0[4];

s32 Player_OwnsActorRoom(Thing *t);

s16 draw_signed_byte_row_value_divide_clock(u8 row);

s32 Enemy_FindNextRouteDoorPose(DrawObjFull *o, s8 *edge, s16 *frame, Vec3 *pos);
s32 notice_if_run_by_this_machine(Thing *t, void *p, s32 a, s32 b, f32 c);
void Enemy_ChaseOrPickStepA(ActorF2 *a);
extern u32 D_00719FB0[];   /* shadow per kind */
extern u32 f2_D_0071A060[]; /* hit shape per kind */
extern f32 **D_007350E4[];  /* [0]: posture per kind */

#endif
