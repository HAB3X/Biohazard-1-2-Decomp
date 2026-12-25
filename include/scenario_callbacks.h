/* BOTH GAMES | include > scenario_callbacks.h */
#ifndef SCENARIO_CALLBACKS_H
#define SCENARIO_CALLBACKS_H

/* The room script gives a task number to resolve_scenario_callback_pointer.
   A linked task of type 5 calls the selected handler with its own work area. */
#include "common.h"

typedef void (*ScenarioTask)(void *task);

#ifdef VERSION_F1
#include "effect.h"
#include "object.h"
#include "scenario_room_tasks.h"

typedef struct ActorTask ActorTask;

void repeat_npc_sound(Obj250L *e);
void emit_random_sound_below_height(Obj250L *e);
void tick_position_sounds(DrawObjFull *o);
void update_periodic_sound_effect(Obj250L *p);
void update_z_crossing_sound_effect(Obj250L *p);
void Eff_PlaySoundCrossHeight(Obj250L *fxIn);
void Task_PlaySoundAtFollowedPart(ActorTask *task);

#else
#include "actor_steps_f2.h"

void Task_FadeKindEffects(void *task);
void ModelTask_MoveByCurvesHere();
void func_006F7F80(void *task);
void Task_StartRoomSoundA(void *task);
void Room_TurnModelByFlag();
void task_announce_when_flag_22F_up(void *task);
void ModelTask_SwingByKeys();
void ModelTask_MoveWhenSwitched();
void Task_StartTableEffect(ActorF2 *a);
void Task_StartRoomSoundB(void *task);
void Task_StartRoomSounds();
#endif

#endif
