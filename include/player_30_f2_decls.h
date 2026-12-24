/* BOTH GAMES | include > player_30_f2_decls.h */
#ifndef PLAYER_30_F2_DECLS_H
#define PLAYER_30_F2_DECLS_H

#include "common.h"
#include "actor_f2.h"
#include "actord.h"
#include "enemy.h"
#include "job.h"
#include "npc.h"

extern EnemySet gEnemySets[];
extern f32 gEnemySpeeds[][3];
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void Scissortail_SetAction();
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
extern ActorD gPlayers[];
extern s32 gCharacterCount;
void Scissortail_ReactToHit(ActorD *a);
extern u8 gRoomObjects[][0x40];
extern u8 gWeapons[][0x44];
extern f32 D_006E6C50[];
extern ActorD *gNpcList;
s32 get_first_room_owner(s32 room);
s32 Room_ActorIsOurs(s32 a, s32 slot);
extern u8 gClaimHolders[];
extern s16 gClaimTimes[];
extern s16 gClaimCounts[];
void Job_Clear(Job *job);
void Char_StartDoorOrPose(u8 mode, s32 b, DrawObjFull *player);
void send_periodic_actions_to_others(Npc *n);
void actor_command_post_update_original_noop(Npc *n);
void Enemy44_SetStepTimer(ActorF2 *a);
typedef struct Bytes2 {
    u8 v[2];
} Bytes2;
extern Bytes2 D_249ADC;

void Enemy_ResetToIdle(Thing *t);
void func_0058D2D0(Thing *t);
void Char_StartMotionIfNew(DrawObjFull *o, s32 id, f32 start);
void request_spatial_actor_sound_bank12(DrawObjFull *t, s32 sound, s32 a);

/* Two rows of four values by difficulty (offline, online), copied whole. */
typedef struct {
    s32 v[2][4];
} Times16;

extern Times16 D_0074EF10;
extern s32 gScriptCounters[];
s32 is_session_offline(void);

DrawObjFull *Char_TakeIfNearer(DrawObjFull *o, DrawObjFull *p, f32 *best, s32 how);

#endif
