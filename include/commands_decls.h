/* BOTH GAMES | include > commands_decls.h */
#ifndef COMMANDS_DECLS_H
#define COMMANDS_DECLS_H

#include "common.h"
#include "npc.h"

s32 Char_CheckZonesAndIdle(DrawObjFull *o);
void queue_actor_message_with_zero_payload(u8 slot);
void Npc_SendActionToOthers(Npc *o, u8 kind);
void Char_SendUpdate(DrawObjFull *o, u8 kind);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);

#endif
