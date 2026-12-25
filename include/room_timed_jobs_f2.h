/* FILE 2 ONLY | include > room_timed_jobs_f2.h */
#ifndef ROOM_TIMED_JOBS_F2_H
#define ROOM_TIMED_JOBS_F2_H

#include "common.h"
#include "game.h"
#include "job.h"
#include "zone.h"
#include "actor_f2.h"
#include "script.h"
#include "player_head_look_f2.h"

typedef struct {
    s32 id[2];
} TwoSounds;

extern TwoSounds D_0024A420;    /* 0x68 and 0x69 */
extern DrawObjFull gPlayers[];
extern u8 D_475080[];    /* by model slot: flags, 0x80 hides it */
extern const Vec3 D_0074FD50;    /* where the sounds play */
extern u32 gEventFlags[];

u16 random_number(s32 n);
s32 Zone_Contains();
void Job_Clear();
s32 is_session_offline();
s32 Player_IsBusyOrFlagged(void);
u8 resolve_resource_byte_id_table32(u8 id);
void request_bank2_sound_remapped();
void Actor_QueueReaction();
void Camera_ForceRoomCamera(u8 n, u16 v);
void close_status_menu();
typedef struct ActorC4View ActorC4View;
ActorC4View *Zone_FindKind1ById(u8 id);
void Zone_RunKindCallback();
struct Shot *Shot_CreateAt();

void Job_ShowFiveModelPairs(Job *job);
void Job_PlayTwoChanceSounds(Job *job);
void Job_AlternateTwoSounds(Job *job);
void Job_SendPlayerThroughDoor(Job *job);
void Job_RepeatEffectWhileFlags(Job *job);
void Job_SetFlagIfPlayerInZone(Job *job);

#endif
