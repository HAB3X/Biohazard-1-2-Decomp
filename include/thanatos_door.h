/* BOTH GAMES | include > thanatos_door.h */
#ifndef THANATOS_DOOR_H
#define THANATOS_DOOR_H

#include "thanatos.h"

typedef struct {
    u8 v;
    u8 pad[0x5F];
} ThanatosSetPlaceRow;

extern u8 gFrameStep;
extern ThanatosSetPlaceRow D_0071A054[];

/* match: empty parameter list passes s32 mode/door without u8 narrowing while agreeing with other callers. */
void Char_StartDoorOrPose();
void Enemy_ForgetTargets(Thing *t);
/* match: empty parameter list passes s32 door without u8 mask in caller while agreeing with thanatos_f1.c. */
s32 Thanatos_PlaceAtRoomEntry();
void Thanatos_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void Thanatos_ChooseNext(Thing *t);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
s32 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);

#endif
