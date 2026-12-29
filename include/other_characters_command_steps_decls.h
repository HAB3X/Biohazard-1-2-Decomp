/* BOTH GAMES | include > other_characters_command_steps_decls.h */
#ifndef OTHER_CHARACTERS_COMMAND_STEPS_DECLS_H
#define OTHER_CHARACTERS_COMMAND_STEPS_DECLS_H

#include "common.h"
#include "npc.h"

void advance_demo_room_script_phase(Npc *n);
void Npc0C_StepWhileAlive(Npc *n);
void Npc0C_Update(Npc *n);
void Npc26_Update(Npc *n);
void func_006A5610(Npc *n);
void Npc79_WalkRoute(Npc *n);
void func_006A5630(Npc *n);
void func_006A5650(void);
void Npc26_StepWhileAlive(Npc *n);
void Npc26_ReplayMotion(Npc *t);
void Npc26_Reset(Npc *n);
void Npc_StepRoom8DemoEnter(Npc *n);

void admit_actor_6c_command_sequence(Npc *n);

#endif
