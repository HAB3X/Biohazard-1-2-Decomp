/* FILE 2 ONLY | game > other characters > run_npc_commands_while_alive_f2.c */
/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */

#include "common.h"
#include "gamedecl.h"

s32 Npc_GetLifeStatus();
s32 Npc_StepConversationTurn(u8 *, u8 *);
void queue_actor_message_with_zero_payload(u8);
s32 Npc_SendActionToOthers(u8 *, s32);
s32 func_00713D80(u8 *);
void run_npc_commands_while_alive(u8 *arg0);

/* Runs the NPC's command sequence while it lives; when it is hurt or dead, sets its state and sends the change.
   File 2 only. */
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
