/* FILE 1 ONLY | include > slot_slide_and_event_jobs_f1_decls.h */
#ifndef SLOT_SLIDE_AND_EVENT_JOBS_F1_DECLS_H
#define SLOT_SLIDE_AND_EVENT_JOBS_F1_DECLS_H

#include "common.h"
#include "thing.h"

/* Whether flag n is set in a list of flags kept 32 to a word. */
#define FLAG_ON(flags, n) ((flags)[(n) >> 5] & (1 << ((n) & 0x1F)))

/* Room.partFlags: the part is not drawn. */
#define PART_HIDDEN 0x80

/* The job of choosing between two of the room's models. */
typedef struct {
    s32 flag;           /* 0x60 */
    s32 unk64;          /* 0x64 */
    u8 unk68[4];
    s32 choice;         /* 0x6C: the model id picked, 2 or 3 */
    u8 unk70[0xAA - 0x70];
    u16 blink;          /* 0xAA: the blink (and wait) counter */
    s32 model;          /* 0xAC: the room model slot in use */
} PickWork;

typedef struct {
    u8 pad0[4];
    s8 step;            /* 0x04 */
    u8 pad5[0x60 - 5];
    PickWork w;         /* 0x60 */
    u8 padB0[0x100 - 0xB0];
    u8 player;          /* 0x100 */
} PickModelJob;

/* The job that turns the room's models: Task_TurnRoomModelWithOwner reads its turn (0xE: 1 one way, 2 the other,
   255 let go) and its height (0x54). */
typedef struct {
    u8 pad0[4];
    s8 step;          /* 0x04 */
    u8 pad5[7];
    s16 wait;         /* 0x0C */
    s16 turn;         /* 0x0E */
    u8 pad10[0x54 - 0x10];
    f32 height;       /* 0x54 */
    u8 pad58[0x60 - 0x58];
    s32 first;        /* 0x60: the first model slot to turn */
    u8 pad64[0x100 - 0x64];
    u8 player;        /* 0x100 */
} TurnModelsJob;

void Task_TurnRoomModelWithOwner();

extern f32 D_00239DA8;

void Camera_ForceRoomCamera(u8 n, u16 v);

void RoomCamera_ReleaseForced(void);

void TimedText_ShowMode0(s32 text, s32 frames);

s32 Player_IsBusy(void);

void Task_SlideRoomModelAlongY(void *task);
void Prompt_ShowMessage(s32 msg, u16 color);
void play_bank_sound_default(s32 id, s32 a);
void EvFlag_PutAsOurs(s32 id, s32 on);
#endif
