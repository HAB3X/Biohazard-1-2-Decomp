/* FILE 1 ONLY | game > player > motion events > motion_events_scenario_f1.c */
/* File 1's scenario motion events (motion set 10): one list for each scenario. */
#include "options.h"
#include "motionm.h"
#include "enums/scenario.h"

void MotionEvents_Scenario0(MotionActor *t, f32 speed);
void scenario_one_motion640_position_audio34(MotionActor *t, f32 speed);
void MotionEvents_Scenario2(MotionActor *t, f32 speed);
void MotionEvents_Scenario4(MotionActor *t, f32 speed);
void MotionEvents_Scenario6(MotionActor *t, f32 speed);
void MotionEvents_Scenario10(MotionActor *t, f32 speed);
void MotionEvents_Scenario15(MotionActor *t, f32 speed);
void MotionEvents_Scenario16(MotionActor *t, f32 speed);
void MotionEvents_Scenario18(MotionActor *t, f32 speed);
void MotionEvents_Scenario19(MotionActor *t, f32 speed);
void MotionEvents_Scenario24(MotionActor *t, f32 speed);
void MotionEvents_Scenario26(MotionActor *t, f32 speed);
void Char_PlayMotion64A64BFootsteps(MotionActor *t, f32 speed);
void MotionEvents_Scenario32(MotionActor *t, f32 speed);
void MotionEvents_Scenario34(MotionActor *t, f32 speed);
void MotionEvents_Scenario35(MotionActor *t, f32 speed);
void MotionEvents_Scenario37(MotionActor *t, f32 speed);
void MotionEvents_Scenario39(MotionActor *t, f32 speed);
void MotionEvents_Scenario40(MotionActor *t, f32 speed);
void MotionEvents_Scenario41(MotionActor *t, f32 speed);

/* File 1's scenario motion events (motion set 10): the scenario now played (gOptions.scenario) picks its own list.
   Most are empty; scenario 1 (Outbreak) and 28 (The Hive) have events.
   The called lists are named by their address: a name ending in _no_op does nothing (that scenario has no events);
   scenario_one_motion640_position_audio34 is Outbreak's (a sound during animation 0x640) and
   Char_PlayMotion64A64BFootsteps The Hive's (footsteps). Scenario numbers 4, 16, 18, 19, 24, 32, 34, 37 and 39 are in
   neither game's list of scenario names.
   When the game runs it: once a frame for a character on motion set 10 (MotionEvents_Dispatch).
   In: t, the character; speed. Out: nothing. File 2's copy is in motion_events_3_f2.c.
   Name: worked out from what it does (the address keeps it apart; the job is the scenario's events). */
void MotionEvents_RunScenario(MotionActor *t, f32 speed) {
    switch (gOptions.scenario) {
    case 0:
        MotionEvents_Scenario0(t, speed);
        break;
    case SCENARIO_OUTBREAK:
        scenario_one_motion640_position_audio34(t, speed);
        break;
    case SCENARIO_HELLFIRE:
        MotionEvents_Scenario2(t, speed);
        break;
    case 4:
        MotionEvents_Scenario4(t, speed);
        break;
    case SCENARIO_END_OF_THE_ROAD:
        MotionEvents_Scenario6(t, speed);
        break;
    case SCENARIO_UNDERBELLY:
        MotionEvents_Scenario10(t, speed);
        break;
    case SCENARIO_DESPERATE_TIMES:
        MotionEvents_Scenario15(t, speed);
        break;
    case 16:
        MotionEvents_Scenario16(t, speed);
        break;
    case 18:
        MotionEvents_Scenario18(t, speed);
        break;
    case 19:
        MotionEvents_Scenario19(t, speed);
        break;
    case 24:
        MotionEvents_Scenario24(t, speed);
        break;
    case SCENARIO_FLASHBACK:
        MotionEvents_Scenario26(t, speed);
        break;
    case SCENARIO_THE_HIVE:
        Char_PlayMotion64A64BFootsteps(t, speed);
        break;
    case 32:
        MotionEvents_Scenario32(t, speed);
        break;
    case 34:
        MotionEvents_Scenario34(t, speed);
        break;
    case SCENARIO_BELOW_FREEZING_POINT:
        MotionEvents_Scenario35(t, speed);
        break;
    case 37:
        MotionEvents_Scenario37(t, speed);
        break;
    case 39:
        MotionEvents_Scenario39(t, speed);
        break;
    case SCENARIO_WILD_THINGS:
        MotionEvents_Scenario40(t, speed);
        break;
    case SCENARIO_DECISIONS_DECISIONS:
        MotionEvents_Scenario41(t, speed);
        break;
    }
}
