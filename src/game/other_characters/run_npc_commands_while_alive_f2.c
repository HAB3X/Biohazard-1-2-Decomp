/* FILE 2 ONLY | game > other characters > run_npc_commands_while_alive_f2.c */
/* Story characters run by the computer (NPCs), File 2: the "alive" state of the third kind of NPC. The function still
   reads the NPC by its byte places, not by name: byte 0xFEB is its state, 0x540 its health, 0xFD1 the number of its
   saved record.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "gamedecl.h"

s32 Npc_GetLifeStatus();
s32 Npc_StepConversationTurn(u8 *, u8 *);
void queue_actor_message_with_zero_payload(u8);
s32 Npc_SendActionToOthers(u8 *, s32);
s32 Npc81_RunScript(u8 *);
void run_npc_commands_while_alive(u8 *arg0);

/* File 2: state 2 of the third kind of NPC (alive), every frame while it is in that state (from func_00713AC0, the
   third kind's update). While it is well it runs its scene (Npc81_RunScript: it waits for the story, plays its motion
   and is gone) and its turn in a conversation. When it is hurt it goes to state 3; when it dies, to state 4 with no
   health left, and the message that says so is queued. A change of state is sent to the other players. The life check
   (Npc_GetLifeStatus) is called with nothing handed over: the NPC is still in the processor's first argument place, as
   the original's code has it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void run_npc_commands_while_alive(u8 *arg0) {
    s32 life;

    life = Npc_GetLifeStatus();
    if (life == 0) {
        Npc81_RunScript(arg0);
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
