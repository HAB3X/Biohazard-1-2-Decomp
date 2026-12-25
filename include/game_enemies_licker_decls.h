/* BOTH GAMES | include > game_enemies_licker_decls.h */
#ifndef GAME_ENEMIES_LICKER_DECLS_H
#define GAME_ENEMIES_LICKER_DECLS_H

#include "common.h"
#include "actord.h"
#include "object.h"
#include "thing.h"

extern f32 D_00239E80;
extern u8 D_006DBCB0[];
extern Vec3 D_006DBDA0;

extern Vec3 gEnemySpeedsColumn1[];
s8 steer_actor_61c3e0_away_from_surface_boundaries_or_segments_candidate(Thing *t);
extern void (*D_006DBBC0[])(Thing *t);
s32 advance_track_and_extract_motion(DrawObjFull *o, u16 layer, f32 speed);
extern u32 D_0048ADA0[];
void Licker_SetStepTimers(Thing *t);
extern void (*jtbl_006DBC20[])(Thing *t);
extern void (*jtbl_006DBC30[])(Thing *t);
extern void (*jtbl_006DBC50[])(Thing *t);
extern void (*jtbl_006DBC80[])(Thing *t);
void Licker_ReactToTarget(Thing *t);
extern f32 gEnemySpeedsColumn2[][3];
void Licker_ChooseLieStepByHealth(Thing *t);
extern u8 D_0071A05A[];
extern u8 gEnemySetsReleased[];
u8 Licker_TickBlendedMotion(DrawObjFull *o, f32 speed);
extern Vec3 D_0071D9F0;
extern Vec3 D_0071DA00;
extern f32 kWheelTwoPi;
extern void (*D_0071D880[])(Thing *);
s8 Licker_SteerOffSurface();
void Licker_BuildMatrixAndMove(Thing *t);
extern Vec3 D_006DBCD8;
extern Vec3 D_006DBD80;
extern Vec3 D_006DBD90;
extern Vec3 D_006DB674[];
extern f32 D_006DB67C[][3];
extern void (*jtbl_0071D8C0[])(ActorD *a);
extern void (*jtbl_0071D8D0[])(ActorD *a);
extern void (*jtbl_0071D8F0[])(ActorD *a);
extern void (*jtbl_0071D920[])(ActorD *a);

#endif
