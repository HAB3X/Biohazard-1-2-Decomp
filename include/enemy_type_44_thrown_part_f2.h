/* FILE 2 ONLY | include > enemy_type_44_thrown_part_f2.h */
#ifndef ENEMY_TYPE_44_THROWN_PART_F2_H
#define ENEMY_TYPE_44_THROWN_PART_F2_H

#include "enemy_type_44_spot_and_turn_f2.h"
#include "options.h"

/* Three sizes. */
typedef struct {
    f32 v[3];
} ThreePartSizes;

/* Six sizes. */
typedef struct {
    f32 v[6];
} SixPartSizes;

extern const Vec3 D_00750360[3];
extern const ThreePartSizes D_007503C8;
extern const SixPartSizes D_007503E0;
extern const SixPartSizes D_00750400;
extern const SixPartSizes D_00750420;

void Attack_StartFromList();
void flvecApplyMat33(void *out, void *v, void *m);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);
f32 flvecCalcDistance(const void *a, const void *b);
f32 flvecCalcLength(const void *v);
f32 flArcCos(f32 x);
void flvecRotY(void *v, f32 angle);
void start_motion_on_all_tracks_set_two(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void Actor_SetTrackRestartMarks();
void Effect_SpawnSpill(ActorF2 *o, Vec3 *at, s32 kind);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);

s16 Enemy44_AimThrow(ActorF2 *o, f32 *out, f32 height);
void Enemy44_StepThrownPart(ActorF2 *o);

#endif
