/* BOTH GAMES | include > prompt_jobs_and_helpers_decls.h */
#ifndef PROMPT_JOBS_AND_HELPERS_DECLS_H
#define PROMPT_JOBS_AND_HELPERS_DECLS_H

#include "common.h"
#include "game_not_sorted_yet_types.h"

u8 Char_FindItemPlaceByCount(DrawObjFull *o, u8 mode, u16 id);
extern Vec3 D_006D54A0;
s32 func_0054AB30(f32 r, ContactRec *rec, f32 *prev, f32 *cur);
extern s16 D_473160[]; /* two countdowns the room script runs */
extern u32 D_48ACD0[];
s32 Actor_HasItem(void *o, s32 id);
void Camera_StopAndCancelInteraction(u8 n);
extern u8 D_0023A868[8];
extern s8 D_0023A870[8];
extern u8 D_006D6690[16][4];

void Prompt_ShowMessageAndConfirm(s32 msg, u16 color);

#define MSG_ARG(j) VER((j)->args[1], (j)->args[2])   /* File 2 keeps the message in args[2] */

#endif
