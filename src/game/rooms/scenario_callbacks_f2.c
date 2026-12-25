/* FILE 2 ONLY | game > rooms > scenario_callbacks_f2.c */
/* Room tasks for the scenarios with callback tables in GAME.BIN.

   Games: File 2 only.
   Versions: Japanese. */
#include "scenario_callbacks.h"

/* End of the Road */
ScenarioTask D_0074ECF0[4] = {
    Task_FadeKindEffects,
    ModelTask_MoveByCurvesHere,
    func_006F7F80,
    Task_StartRoomSoundA,
};

/* Underbelly */
ScenarioTask D_00750ED0[3] = {
    (ScenarioTask)start_room_scenario_sound,
    Room_TurnModelByFlag,
    task_announce_when_flag_22F_up,
};

/* Desperate Times */
ScenarioTask D_0074FDC0[4] = {
    ModelTask_SwingByKeys,
    ModelTask_MoveWhenSwitched,
    (ScenarioTask)Task_StartTableEffect,
    Task_StartRoomSoundB,
};

/* Flashback */
ScenarioTask D_00750440[1] = {
    Task_StartRoomSounds,
};
