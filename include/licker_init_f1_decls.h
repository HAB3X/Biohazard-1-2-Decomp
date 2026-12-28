/* BOTH GAMES | include > licker_init_f1_decls.h */
#ifndef LICKER_INIT_F1_DECLS_H
#define LICKER_INIT_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "game_enemies_licker_types.h"



extern s32 D_0023ACA4[];
extern s32 D_0023ACA8[];
extern LickerVec4 *D_0023ACAC[];
extern f32 D_0047092C[];
extern u8 D_0071A050[];
s16 Licker_ProbeSurfaces(Thing *t, Vec3 *outNormal, Vec3 *outHit);
void Quat_AlignToAxis(void *q, Vec3 *nrm, s32 mode);
void Vec3_Add(Vec3 *out, Vec3 *a, Vec3 *b);
void Licker_ClearLookHistory(Actor *t);
void *memset(void *p, s32 c, u32 n);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void Licker_SetStepTimers(void *t);
void Licker_StartFirstMotion(Thing *t);
#endif
