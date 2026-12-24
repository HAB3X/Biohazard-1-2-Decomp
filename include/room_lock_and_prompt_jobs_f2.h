/* FILE 2 ONLY | include > room_lock_and_prompt_jobs_f2.h */
#ifndef ROOM_LOCK_AND_PROMPT_JOBS_F2_H
#define ROOM_LOCK_AND_PROMPT_JOBS_F2_H

#include "common.h"
#include "game.h"
#include "job.h"
#include "enemy_f2_steps.h"
#include "effect.h"
#include "zone.h"
#include "row_views_f2.h"
#include "model_slot_curve.h"

/* A word of a player (0x1100 bytes). */
typedef struct {
    u32 v;
    u8 unk4[0x10FC];
} PlayerWord;

/* A byte of a room camera (0x198 bytes). */
typedef struct {
    u8 v;
    u8 unk1[0x197];
} CameraByte;

/* What a camera job keeps after its arguments. */
typedef struct {
    s32 args[6];
    u16 left;
} CameraWaitWork;

typedef struct {
    s32 unk0;
    s32 last;           /* 0x04 */
    s32 model;          /* 0x08 */
    s32 room;           /* 0x0C */
    s32 slot;           /* 0x10 */
    s32 unk14;
    TurnTask *task;     /* 0x18 */
    u8 unk1C[0xC];
    u8 count;           /* 0x28 */
    u8 unk29;
} HealthWatch;

typedef struct {
    u8 unk0[0x12];
    s16 digit;          /* 0x12 */
    s16 digits[4];      /* 0x14 */
} CodeLockWork;

typedef struct {
    u8 unk0[0xC];
    s16 left;           /* 0x0C */
    u8 unkE[4];
    s16 digit;          /* 0x12 */
    s16 digits[4];      /* 0x14 */
} CodeMenuWork;

typedef struct {
    u8 unk0[0x8A0];
    u8 shown[1];
} RoomModels;

extern DrawObjFull gPlayers[];
extern s16 D_004776E0[][0x20];
extern u32 gEventFlags[];
extern u8 gEventFlagOwners[];
extern PlayerByte D_47C804[];
extern PlayerWord D_47C8E8[];
extern s8 D_00491359[];
extern u8 D_24A568[4];
extern CameraByte gRoomCameraUse[];
extern u8 gRoomCamerasCurrent[];
extern s16 gForcedCameraTime[];
extern u32 D_0048ACD0[];
extern u32 gMenuPadRepeat[];
extern u32 D_00491360[];
extern u8 *D_0070E2A4[];    /* the prompt of the menu */
extern Vec3 D_0074FD40;    /* where its sound comes from */
extern RoomModels D_00470090;

u16 random_number(s32 n);
s32 Player_IsBusyOrFlagged(void);
void Actor_QueueReaction(DrawObjFull *o, u8 code);
void CodeMenu_UpdateDisplay();
s32 compare_four_task_digit_bytes_code();
void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void request_bank2_sound_remapped();
void TimedText_ShowMode0();
void Job_Clear();
void Camera_ForceRoomCamera(u8 n, u16 v);
void Prompt_ShowMessage();
s32 is_session_offline();
void Claim_RequestOrRelease();
s32 classify_timed_claim_slot_against_local();
void *create_callback_task();
u8 resolve_resource_byte_id_table32();
void send_item_operation_if_held(DrawObjFull *o, u16 id);
void Char_ConsumeItemById(DrawObjFull *o, u16 item);
s32 Zone_Contains();
void EvFlag_Clear();
void Prompt_DrawLines();

void CodeMenu_TakeInput(Job *j, s16 max, s32 back, s32 msg);
void Job_RunFourDigitLock(Job *j);
void Job_FlickerModelByFlag(Job *j);
void Job_ShowTwoCamerasAndPrompt(Job *j);
void Job_ShowCameraAndPrompt(Job *j);
void Job_ShowCameraAndPromptB(Job *j);
void Job_RollOneOfThree(Job *j);
void Job_KeepDoorWhole(Job *j);
void Job_UseItemAtSpot(Job *j);
void Job_FlagActionInZone(Job *j);

#endif
