/* FILE 2 ONLY | game > rooms > scenario_callbacks_f2.c */
/* Room tasks for the scenarios with callback tables in GAME.BIN. */
#include "scenario_callbacks.h"

/* End of the Road */
ScenarioTask D_0074ECF0[8] = {
    Task_FadeKindEffects,
    ModelTask_MoveByCurvesHere,
    Task_SinkRoomEffect,
    Task_StartRoomSoundA,
};

/* Underbelly */
ScenarioTask D_00750ED0[3] = {
    (ScenarioTask)start_room_scenario_sound,
    Room_TurnModelByFlag,
    task_announce_when_flag_22F_up,
};

/* Desperate Times */
ScenarioTask D_0074FDC0[8] = {
    ModelTask_SwingByKeys,
    ModelTask_MoveWhenSwitched,
    (ScenarioTask)Task_StartTableEffect,
    Task_StartRoomSoundB,
};

/* Flashback */
ScenarioTask D_00750440[8] = {
    Task_StartRoomSounds,
};
