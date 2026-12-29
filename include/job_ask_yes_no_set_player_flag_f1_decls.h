/* FILE 1 ONLY | include > job_ask_yes_no_set_player_flag_f1_decls.h */
#ifndef JOB_ASK_YES_NO_SET_PLAYER_FLAG_F1_DECLS_H
#define JOB_ASK_YES_NO_SET_PLAYER_FLAG_F1_DECLS_H

#include "common.h"
#include "thing.h"

extern Vec3 D_006D6680;     /* where the sound of a yes comes from */
#define OUR_ACTOR (&gPlayers[gGame.playerNo])
extern DrawObjFull gPlayers[];
s32 Player_IsBusyOrFlagged(void);
void Actor_QueueReaction(DrawObjFull *o, u8 code);
void Prompt_StartChoice(Job *j, s8 side);
void Prompt_ShowMessageAndConfirm(s32 msg, u16 color);
s8 Prompt_StepChoice(Job *j, s8 yes, s8 no);
void PlayerFlag_Put(s32 id, u8 on, u8 player);
void Job_Clear(Job *j);
#endif
