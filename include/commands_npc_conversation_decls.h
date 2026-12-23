/* BOTH GAMES | include > commands_npc_conversation_decls.h */
#ifndef COMMANDS_NPC_CONVERSATION_DECLS_H
#define COMMANDS_NPC_CONVERSATION_DECLS_H

#include "common.h"
#include "npc.h"

/* An NPC's turn in a conversation (at 0x10A4). */
extern Npc *gNpcList; /* the list */
extern DrawObjFull *gEnemyList; /* the things */
void Npc_SendActionToOthers(Npc *o, u8 kind);

#endif
