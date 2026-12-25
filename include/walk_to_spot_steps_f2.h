/* FILE 2 ONLY | include > walk_to_spot_steps_f2.h */
#ifndef WALK_TO_SPOT_STEPS_F2_H
#define WALK_TO_SPOT_STEPS_F2_H

#include "char_step_helpers_f2.h"

extern MotRef D_006D54C8[];
extern u8 gGamePlayerNo[];
extern MotRef D_006D5978[];
extern MotRef D_006D5990[];
extern MotRef D_006DC220[];
extern MotRef D_00717950[];

s32 is_locally_controlled_actor();
void Log_EventRecordWithValues(u16 id, u16 a, u16 b);
s32 is_session_submode_1_or_2();
s32 pickup_confirmation_ui_service();

void Char_WalkToSpotThenSlideWithMotion(DrawObjFull *o);
void align_action30_offset_goal_wait_with_timeout_then_play_two_stage_exit_motion(DrawObjFull *o);
void Char_SlideIntoSpotThenEndAction(DrawObjFull *o);
void Char_WalkToSpotThenPlayDoorEntry(DrawObjFull *o);
void Char_AlignAndHoldForPickUpConfirm(DrawObjFull *o);

#endif
