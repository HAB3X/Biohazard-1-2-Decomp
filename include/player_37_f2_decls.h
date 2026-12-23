/* BOTH GAMES | include > player_37_f2_decls.h */
#ifndef PLAYER_37_F2_DECLS_H
#define PLAYER_37_F2_DECLS_H

#include "common.h"
#include "actord.h"
#include "enemy.h"

void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
s32 Enemy_PickIdleMotion(Thing *t);
void func_0070DA60(Thing *t);
extern ActorD gPlayers[];
extern u32 gCharacterCount;
void request_class0_actor_sound();
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
void Scissortail_PlayMotion6(Thing *t);
void func_0062FA30(Thing *t);
void Scissortail_StartMotion(Thing *t, s32 motion);
void Scissortail_ReactToTarget(Thing *t);
extern Thing *D_0023BE00;
extern Thing *gNpcList;
extern Thing *D_00386BA0[];
extern Thing *gEnemyList;
extern u16 gOptionsRoom[];
void Enemy_ClearAndSendEvent(Thing *t, s32 a);
void Enemy_EnterAction(Thing *t, s32 act,
s32 step);
void Enemy_StartMotionLayers(Thing *t, s16 motion, f32 start, f32 blend);
s32 Enemy_PickTarget(Thing *t, s32 range);
void Enemy_GoAfterTarget(Thing *t);
extern EnemySet gEnemySets[];
s32 Npc_GetLifeStatus();
void queue_actor_message_with_zero_payload(u8);
typedef struct SpawnPoint {
    s32 x;
    s32 z;
    s32 yaw;
    u8 pad0C[0x14 - 0x0C];
    s32 y;
    u8 pad18[0x20 - 0x18];
} SpawnPoint;
extern SpawnPoint D_48EC70[];

s32 func_006F2270(void *set, void *work);
s32 func_006F23F0(void *set, void *work);

#endif
