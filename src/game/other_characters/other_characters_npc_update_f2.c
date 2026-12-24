/* FILE 2 ONLY | game > other characters > other_characters_npc_update_f2.c */
/* An NPC's update while it lives: its step and its conversation turn, and its action when it is hurt or dead
   (File 2). */
#include "common.h"
#include "thing.h"
#include "object.h"
#include "crow_actions.h"
#include "game_other_characters_decls.h"

s32 Npc_GetLifeStatus(Npc *n);
s32 Npc_StepConversationTurn(Npc *n, void *turn);
void queue_actor_message_with_zero_payload(u8 slot);
void Npc_SendActionToOthers(Npc *o, u8 kind);

/* While the NPC is well, runs its own step and its conversation turn; otherwise sets its state (3 hurt, 4 dead,
   with event flag 0x50 and its health cleared) and tells the others.
   File 2 only. */
void func_00712FF0(Npc *n) {
    s32 life = Npc_GetLifeStatus(n);

    if (life == 0) {
        func_00713080(n);
        Npc_StepConversationTurn(n, (u8 *)n + 0x10C0);
    } else {
        if (life == 1) {
            n->state = 3;
        } else {
            EvFlag_PutAsOurs(0x50, 1);
            n->state = 4;
            n->hp = 0; /* no health left */
            queue_actor_message_with_zero_payload(n->slot);
        }
        Npc_SendActionToOthers(n, 0);
    }
}
