/* BOTH GAMES | include > dog_motion_and_actions_decls.h */
#ifndef DOG_MOTION_AND_ACTIONS_DECLS_H
#define DOG_MOTION_AND_ACTIONS_DECLS_H

#include "common.h"
#include "thing.h"
#include "capcom/motion_2.h"
#include "model.h"


extern Slot1468 *D_00363994;

extern Mat44 gViewMatrix;

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);

#define CONV(x) (u16)(s16)(s32)(0.5f + 65536.0f * (x) / 6.2831855f)

void flCalcTransSISub(FlBone *bone, f32 *parent, f32 sx, f32 sy, f32 sz);

#endif
