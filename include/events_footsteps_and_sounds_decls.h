/* BOTH GAMES | include > events_footsteps_and_sounds_decls.h */
#ifndef EVENTS_FOOTSTEPS_AND_SOUNDS_DECLS_H
#define EVENTS_FOOTSTEPS_AND_SOUNDS_DECLS_H

#include "common.h"
#include "game_types.h"
#include "rwork.h"
#include "contact_effect_offsets.h"

extern WeaponMot D_006E5944[];
s32 Motion_PassesFrame(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void request_class0_actor_sound(DrawObjFull *o, s32 se);
void request_class1_actor_sound_bank13(DrawObjFull *o, s32 se);
void Door_PlayDoorSound(DrawObjFull *o, s32 a);
void Weapon_SelectMotionSet(DrawObjFull *o, s32 which);
void Effect_StartOwnerEffect(void *o, s32 b);
void Eff_SpawnWaterSplash(DrawObjFull *o, s32 which);
void Effect_SpawnInZone(f32 *pos);
void Effect_StartLocalFlight(void *o, f32 *mtx, s32 n);
void Effect_FollowParentAndPlaySound(RenderWork *e);
void Effect_SpawnInZone(f32 *pos);
typedef struct {
    u8 unk0[0x1C];
    u8 *obj;
    u8 unk20[0x3C - 0x20];
} HeldItem;
extern HeldItem gRoomItems[];

#endif
