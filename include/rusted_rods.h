/* BOTH GAMES | include > rusted_rods.h */
#ifndef RUSTED_RODS_H
#define RUSTED_RODS_H

#include "common.h"
#include "enemy_hit.h"
#include "motionm.h"
#include "object.h"
#include "thing.h"

typedef struct LandingFx LandingFx;

typedef struct {
    u8 pad0[1];
    s8 visible;         /* 0x001 */
    u8 pad2[6];
    u8 act[4];          /* 0x008 */
    u8 padC[0x38 - 0xC];
    f32 pos[3];         /* 0x038 */
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
    u8 pad44[0xCFC - 0x44];
#else
    u8 pad44[0xCE4 - 0x44];
#endif
    s16 timer;          /* 0xCE4 / 0xCFC */
    u8 variantA;        /* 0xCE6 / 0xCFE */
    u8 variantB;        /* 0xCE7 / 0xCFF */
    s8 step;            /* 0xCE8 / 0xD00 */
    u8 padCE9[0xCF3 - 0xCE9];
    u8 step3Phase;      /* 0xCF3 / 0xD0B */
} RodsCluster;

typedef struct {
    f32 speed;
    u8 pad4[8];
} RodsSpeed;

extern s32 gSharedHitShapes[];
extern void (*gRustedRodsFollowSteps[1])(DrawObjFull *o);
extern void (*gRustedRodsFallSteps[1])(DrawObjFull *o);
extern DrawObjFull *gRustedRodsOwner;
extern u8 gFrameStep;
extern DrawObjFull *gQueenLeech;
extern void (*gRustedRodsActions[])(Thing *t);
extern u8 gRustedRodsDropDistances[][8];
extern RodsSpeed gEnemySpeeds[];

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void start_motion_on_unmarked_tracks(DrawObjFull *o, s32 bank,
                                                                                         s32 slot, f32 start);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
void RustedRods_SpawnLandingEffect(LandingFx *t);
void RustedRods_SendActionOnline(Thing *t);
s32 RustedRods_GetOwnerMotionCode(DrawObjFull *o);
void Actor_RotateVector(Thing *t, f32 *v, f32 *out);
void spawn_surface_effect89(const f32 *at);

void RustedRods_SyncMotion(DrawObjFull *o);
void RustedRods_FallAndStrike(DrawObjFull *o);
void RustedRods_StartDropAhead(RodsCluster *o);

#endif
