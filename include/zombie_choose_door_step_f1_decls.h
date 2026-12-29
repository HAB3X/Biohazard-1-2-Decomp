/* FILE 1 ONLY | include > zombie_choose_door_step_f1_decls.h */
#ifndef ZOMBIE_CHOOSE_DOOR_STEP_F1_DECLS_H
#define ZOMBIE_CHOOSE_DOOR_STEP_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "alpha_hunter_door_f2.h"

typedef struct {
    u8 pad0[0xAB8];
    u8 active;
    u8 kind;
    u8 padABA;
    u8 arg;
    u8 padABC[0x14];
    u8 door;
    u8 padAD1[ENM(0xD48) - 0xAD1];
    f32 goal[3];
} DoorStepView;

extern u8 gFrameStep;
void Actor_RotateVector(Thing *t, f32 *v, f32 *out);
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 kind);
void Enemy_EnterAction(Thing *t, s32 act, s32 step);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
s32 Switch_GetStatus(s32 id);
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
f32 Angle_Sin16(s16 a);
f32 Angle_Cos16(s16 a);
#endif
