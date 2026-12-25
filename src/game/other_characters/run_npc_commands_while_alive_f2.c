/* FILE 2 ONLY | game > other characters > run_npc_commands_while_alive_f2.c */
/* Story characters run by the computer (NPCs), File 2: the "alive" state of the third kind of NPC. The function still
   reads the NPC as raw bytes (0xFEB its state, 0x540 its health, 0xFD1 its record's number).

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "gamedecl.h"

s32 Npc_GetLifeStatus();
s32 Npc_StepConversationTurn(u8 *, u8 *);
void queue_actor_message_with_zero_payload(u8);
s32 Npc_SendActionToOthers(u8 *, s32);
s32 func_00713D80(u8 *);
void run_npc_commands_while_alive(u8 *arg0);

/* State 2 of the third kind of NPC: alive.

   In: arg0, the NPC. Out: nothing.
        well: run its own step (func_00713D80) and its turn in the conversation
        dying: go to state 3
        dead: go to state 4 with no health, and queue the message that says so
   A change of state is sent to the other players.

   The third kind's update (func_00713AC0) runs it every frame in that state.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void run_npc_commands_while_alive(u8 *arg0) {
    s32 life;

    life = Npc_GetLifeStatus();
    if (life == 0) {
        func_00713D80(arg0);
        Npc_StepConversationTurn(arg0, arg0 + 0x10C0);
        return;
    }
    if (life == 1) {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 3;
    } else {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 4;
        *(s16 *)((u8 *)arg0 + 0x540) = 0;
        queue_actor_message_with_zero_payload(*(u8 *)((u8 *)arg0 + 0xFD1));
    }
    Npc_SendActionToOthers(arg0, 0);
}
