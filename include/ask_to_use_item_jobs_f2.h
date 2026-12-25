/* FILE 2 ONLY | include > ask_to_use_item_jobs_f2.h */
#ifndef ASK_TO_USE_ITEM_JOBS_F2_H
#define ASK_TO_USE_ITEM_JOBS_F2_H

#include "timed_job_f2.h"
#include "room_model_and_choice_jobs_f2.h"
#include "world_state.h"

s32 Actor_HasItem(void *o, s32 id);
void send_item_operation_if_held();

void Job_AskToUseItemHere(Job *j);
void Job_AskThenSetFlag(Job *j);

#endif
