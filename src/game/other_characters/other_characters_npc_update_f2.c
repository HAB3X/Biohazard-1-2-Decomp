/* FILE 2 ONLY | game > other characters > other_characters_npc_update_f2.c */
/* Story characters run by the computer (NPCs), File 2: the "alive" state of the second kind of NPC.

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "thing.h"
#include "object.h"
#include "crow_actions.h"
#include "game_other_characters_decls.h"

s32 Npc_GetLifeStatus(Npc *n);
s32 Npc_StepConversationTurn(Npc *n, void *turn);
void queue_actor_message_with_zero_payload(u8 slot);
void Npc_SendActionToOthers(Npc *o, u8 kind);

/* File 2: state 2 of the second kind of NPC (alive), every frame while it is in that state (from func_00712D10, the
   second kind's update). While it is well it runs its scene (Npc_RunPhaseHandler, still in assembly: the steps in
   other_characters_f2.c, which wait for a player and walk a route) and its turn in a conversation. When it is hurt it
   goes to state 3; when it dies it sets event flag 0x50, goes to state 4 with no health left, and the message that says
   so is queued. A change of state is sent to the other players.
   Games: File 2 only.
   Versions: Japanese. */
void func_00712FF0(Npc *n) {
    s32 life = Npc_GetLifeStatus(n);

    if (life == 0) {
        Npc_RunPhaseHandler(n);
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
