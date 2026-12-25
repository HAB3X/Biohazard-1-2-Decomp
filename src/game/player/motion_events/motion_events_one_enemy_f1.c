/* FILE 1 ONLY | game > player > motion events > motion_events_one_enemy_f1.c */
/* File 1's scenario motion events (motion set 10): one list for each scenario. The file's name is old; it holds no
   enemy code.

   Games: File 1 only.
   Versions: Japanese. */
#include "options.h"
#include "motionm.h"
#include "enums/scenario.h"

void motion_event_callback_5a0920_no_op(MotionActor *t, f32 speed);
void scenario_one_motion640_position_audio34(MotionActor *t, f32 speed);
void motion_event_callback_5a0990_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a09a0_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a09b0_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a09c0_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a09d0_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a09e0_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a09f0_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0a00_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0a10_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0a20_no_op(MotionActor *t, f32 speed);
void Char_PlayMotion64A64BFootsteps(MotionActor *t, f32 speed);
void motion_event_callback_5a0b30_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0b40_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0b50_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0b60_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0b70_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0b80_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0b90_no_op(MotionActor *t, f32 speed);

/* File 1's scenario motion events (motion set 10): the scenario now played (gOptions.scenario) picks its own list.
   Most are empty; scenario 1 (Outbreak) and 28 (The Hive) have events.
   The called lists are named by their address: a name ending in _no_op does nothing (that scenario has no events);
   scenario_one_motion640_position_audio34 is Outbreak's (a sound during animation 0x640) and
   Char_PlayMotion64A64BFootsteps The Hive's (footsteps). Scenario numbers 4, 16, 18, 19, 24, 32, 34, 37 and 39 are in
   neither game's list of scenario names.
   When the game runs it: once a frame for a character on motion set 10 (MotionEvents_Dispatch).
   In: t, the character; speed. Out: nothing. File 2's copy is in motion_events_3_f2.c.
   Name: worked out from what it does (the address keeps it apart; the job is the scenario's events).

   Games: File 1 only.
   Versions: Japanese. */
void MotionEvents_00570310(MotionActor *t, f32 speed) {
    switch (gOptions.scenario) {
    case 0:
        motion_event_callback_5a0920_no_op(t, speed);
        break;
    case SCENARIO_OUTBREAK:
        scenario_one_motion640_position_audio34(t, speed);
        break;
    case SCENARIO_HELLFIRE:
        motion_event_callback_5a0990_no_op(t, speed);
        break;
    case 4:
        motion_event_callback_5a09a0_no_op(t, speed);
        break;
    case SCENARIO_END_OF_THE_ROAD:
        motion_event_callback_5a09b0_no_op(t, speed);
        break;
    case SCENARIO_UNDERBELLY:
        motion_event_callback_5a09c0_no_op(t, speed);
        break;
    case SCENARIO_DESPERATE_TIMES:
        motion_event_callback_5a09d0_no_op(t, speed);
        break;
    case 16:
        motion_event_callback_5a09e0_no_op(t, speed);
        break;
    case 18:
        motion_event_callback_5a09f0_no_op(t, speed);
        break;
    case 19:
        motion_event_callback_5a0a00_no_op(t, speed);
        break;
    case 24:
        motion_event_callback_5a0a10_no_op(t, speed);
        break;
    case SCENARIO_FLASHBACK:
        motion_event_callback_5a0a20_no_op(t, speed);
        break;
    case SCENARIO_THE_HIVE:
        Char_PlayMotion64A64BFootsteps(t, speed);
        break;
    case 32:
        motion_event_callback_5a0b30_no_op(t, speed);
        break;
    case 34:
        motion_event_callback_5a0b40_no_op(t, speed);
        break;
    case SCENARIO_BELOW_FREEZING_POINT:
        motion_event_callback_5a0b50_no_op(t, speed);
        break;
    case 37:
        motion_event_callback_5a0b60_no_op(t, speed);
        break;
    case 39:
        motion_event_callback_5a0b70_no_op(t, speed);
        break;
    case SCENARIO_WILD_THINGS:
        motion_event_callback_5a0b80_no_op(t, speed);
        break;
    case SCENARIO_DECISIONS_DECISIONS:
        motion_event_callback_5a0b90_no_op(t, speed);
        break;
    }
}
