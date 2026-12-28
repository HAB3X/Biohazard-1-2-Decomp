/* BOTH GAMES | include > prompt_jobs_and_helpers_decls.h */
#ifndef PROMPT_JOBS_AND_HELPERS_DECLS_H
#define PROMPT_JOBS_AND_HELPERS_DECLS_H

#include "common.h"
#include "game_not_sorted_yet_types.h"
#include "hit_sweep_f1.h"

/* A door of the room that a job makes a player hold, as far as where it is and the flag it sets. */
typedef struct {
    u8 pad0[0x48];
    s32 yaw;            /* 0x48 */
    u8 pad4C[0x58 - 0x4C];
    s32 flagMode;       /* 0x58: 1 an event flag, 2 a player flag */
    s32 flagId;         /* 0x5C */
    u8 pad60[0x78 - 0x60];
    s32 part;           /* 0x78 */
} PoseSpotAction;

/* The job of holding a door (a Job, with its last two arguments used as a wait and a signal). */
typedef struct {
    u8 pad0[3];
    u8 unk3;            /* 0x03 */
    s8 step;            /* 0x04 */
    u8 pad5[7];
    s16 timerC;         /* 0x0C */
    u8 padE[0x60 - 0xE];
    s32 args[2];        /* 0x60 */
    s16 wait;           /* 0x68: frames left of its step */
    u8 pad6A[2];
    s32 signal;         /* 0x6C: set by other code: let go now */
    u8 pad70[0x100 - 0x70];
    u8 player;          /* 0x100 */
} PoseActionJob;

u8 Char_FindItemPlaceByCount(DrawObjFull *o, u8 mode, u16 id);
extern Vec3 D_006D54A0;
extern s16 D_473160[]; /* two countdowns the room script runs */
extern u32 D_48ACD0[];
s32 Actor_HasItem(void *o, s32 id);
void Camera_StopAndCancelInteraction(u8 n);
extern u8 D_0023A868[8];
extern s8 D_0023A870[8];
extern u8 D_006D6690[16][4];

void Prompt_ShowMessageAndConfirm(s32 msg, u16 color);

#define MSG_ARG(j) VER((j)->args[1], (j)->args[2])   /* File 2 keeps the message in args[2] */

extern u8 D_0070E2A0[];
extern void SFXLIB_Error(void *a, void *b, void *s);
extern f32 gZoneKind14Offset[];
extern u16 D_006F1730[][4][4]; /* a hit's motions by [side][strength]: their ids to look up */
extern u16 D_006F1770[][4][4]; /* ... and the motions to play */
#endif
