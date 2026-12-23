/* BOTH GAMES | include > game_player_commands_decls.h */
#ifndef GAME_PLAYER_COMMANDS_DECLS_H
#define GAME_PLAYER_COMMANDS_DECLS_H

#include "common.h"
#include "npc.h"

extern u8 D_0048AEA8[];
void Npc_FindWantedTarget(Npc *n);
void Npc_PlayQueuedTransitionMessage(Npc *n);
void Npc_QueueCommandSelector(void *o, u8 sel);
void Npc_SetAction(Npc *n, s8 s);
void reset_screen_load_flags_and_reload(void);
void Npc_WalkRouteToNextRoom(Npc *n);
void queue_pair_actor_message(u8 id, s32 b, s32 c);
void Npc_QueueTransitionMessage(Npc *n, u8 kind);
void Player_CancelForReaction(DrawObjFull *o);
s32 resume_turn_step_from_held_button(DrawObjFull *o, u8 dir);

#endif
