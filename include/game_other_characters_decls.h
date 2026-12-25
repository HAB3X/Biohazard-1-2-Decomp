/* BOTH GAMES | include > game_other_characters_decls.h */
#ifndef GAME_OTHER_CHARACTERS_DECLS_H
#define GAME_OTHER_CHARACTERS_DECLS_H

#include "common.h"
#include "actor_f2.h"
#include "npc.h"

void func_006A08C0(ActorF2 *a);
void func_006A09C0(Npc *n);
void func_006A09D0(Npc *n);
void func_006A09E0(Npc *n);
void func_006A0A00(void);
void func_006A0A10(Npc *n);
void Npc_WaitForCharacterWithin300(Actor *a);
void func_00712E00(ActorF2 *a);
void func_00712FB0(Npc *n);
void func_00712FC0(Npc *n);
void func_00712FD0(Npc *n);
void func_00712FE0(void);
void func_00712FF0(Npc *n);
void func_00713BB0(ActorF2 *a);
void func_00713C90(Npc *n);
void func_00713CB0(Npc *n);
void func_00713CC0(void);
void func_00713CD0(Npc *n);
void func_00713CE0(Npc *n);
void func_00713CF0(void);
void run_npc_commands_while_alive(u8 *arg0);
void func_00713D80(ActorF2 *a);
void func_00713EA0(ActorF2 *a);

extern u32 D_0048FE78[];
void Npc_RunPhaseHandler();

#endif
