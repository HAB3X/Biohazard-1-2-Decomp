/* FILE 2 ONLY | include > job_ask_to_use_item_f2.h */
#ifndef JOB_ASK_TO_USE_ITEM_F2_H
#define JOB_ASK_TO_USE_ITEM_F2_H

#include "common.h"
#include "options.h"
#include "game.h"
#include "world_state.h"
#include "vu0.h"
#include "job.h"
#include "npc.h"
#include "enemy_f2_steps.h"
#include "object.h"
#include "item.h"
#include "motion_ref.h"
#include "row_views_f2.h"
#include "effect.h"
#include "zone.h"
#include "clearbytes.h"
#include "game_player_types.h"

extern DrawObjFull gPlayers[];
extern u32 gEventFlags[];
extern PlayerByte D_47C804[];
extern PlayerWord D_47C8E8[];
extern u8 gGamePlayerNo[];

void Actor_QueueReaction(DrawObjFull *o, u8 code);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void Job_Clear();
void Char_ConsumeItemById(DrawObjFull *o, u16 item);
void Prompt_StartChoice();
void Prompt_ShowMessageAndConfirm();
s8 Prompt_StepChoice();

void Job_AskThenUseUpItem(Job *j);

#endif
