/* FILE 2 ONLY | include > gamma_hunter_water_lunge_f2_decls.h */
#ifndef GAMMA_HUNTER_WATER_LUNGE_F2_DECLS_H
#define GAMMA_HUNTER_WATER_LUNGE_F2_DECLS_H

#include "common.h"
#include "thing.h"
#include "dog_f1.h"
typedef struct SndOwner SndOwner;

extern u8 gOptionsHalfRate[];
extern u8 gFrameStep;
s16 func_346C50(f32 *from, f32 *to);
void GammaHunter_StartAction(Thing *t, s32 a, s32 b);
void GammaHunter_PlayMotion(Thing *t, s32 motion, f32 start);
void Attack_StartFromList(SndOwner *owner, s32 id, u8 table);
void flvecRotY(void *lpvec, f32 y);
void func_3404F0(f32 *out, f32 *a, f32 *b);
#endif
