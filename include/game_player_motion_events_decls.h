/* BOTH GAMES | include > game_player_motion_events_decls.h */
#ifndef GAME_PLAYER_MOTION_EVENTS_DECLS_H
#define GAME_PLAYER_MOTION_EVENTS_DECLS_H

#include "common.h"
#include "motionm.h"

void MotEvent_RunEighteenPairedMotions(MotionActor *t, f32 speed);
void start_effect_for_motion_3_or_0x35(DrawObjFull *o, f32 speed);
void MotEvent_StartJimItemMove(s32 frame, DrawObjFull *o, f32 speed);
void MotionEvents_Dispatch(DrawObjFull *o, f32 speed);
void request_bank13_sound_on_frame(s32 frame, DrawObjFull *o, s32 n, s32 base,
    f32 speed);
void MotionEvents_Scenario0(void);
void MotionEvents_Scenario2(void);
void MotionEvents_Scenario4(void);
void MotionEvents_Scenario6(void);
void MotionEvents_Scenario10(void);
void MotionEvents_Scenario16(void);
void MotionEvents_Scenario18(void);
void MotionEvents_Scenario19(void);
void MotionEvents_Scenario24(void);
void MotionEvents_Scenario32(void);
void MotionEvents_Scenario34(void);
void MotionEvents_Scenario35(void);
void MotionEvents_Scenario37(void);
void MotionEvents_Scenario39(void);
void MotionEvents_Scenario40(void);
void MotionEvents_Scenario41(void);
void scenario_one_motion640_position_audio34(DrawObjFull *o, f32 speed);

#endif
