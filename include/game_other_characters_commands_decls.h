/* BOTH GAMES | include > game_other_characters_commands_decls.h */
#ifndef GAME_OTHER_CHARACTERS_COMMANDS_DECLS_H
#define GAME_OTHER_CHARACTERS_COMMANDS_DECLS_H

#include "common.h"
#include "actor_f2.h"
#include "npc.h"

void Npc65_Init(Npc *n);
void Npc67_AdvancePhase(Npc *n);
void Npc67_FinishRoomScript(Npc *n);
void Npc67_Init(Npc *n);
void classify_command_admission_or_tick(Npc *n);
void classify_command_admission_or_tick_room(Npc *n);
void NpcCE_Update(Npc *n);
void NpcCB_Update(Npc *n);
void dispatch_room_one_two_script(Npc *n);
void f2_func_006A4C70(ActorF2 *t);
void func_006A4650(Npc *n);
void NpcCC_WalkRoute(Npc *n);
void func_006A4670(Npc *n);
void func_006A4690(void);
void func_006A4720(ActorF2 *t);
void func_006A4820(ActorF2 *n);
void func_006A4BA0(Npc *n);
void NpcCD_WalkRoute(Npc *n);
void func_006A4BC0(Npc *n);
void func_006A4BE0(void);
void func_006A4D80(ActorF2 *n);
void func_006A4E50(ActorF2 *a);
void idle_until_global_bit_then_advance(Actor *t);
void idle_then_advance_script_phase(Actor *t);
void Npc_WalkInToWaitPoint(Actor *t);
void rotate_then_relocate_actor(Npc *n);
void save_actor_6d6de0_transform(Thing *t);

extern Vec3 D_006FBAE8;
extern Vec3 D_006FBAF8;
extern u32 D_00477970[][0x10E0 / 4];
extern Vec3 D_006FBB08;
extern Vec3 D_006FBB18;
extern Vec3 D_006FBB68;
extern Vec3 D_006FBB58;

#endif
