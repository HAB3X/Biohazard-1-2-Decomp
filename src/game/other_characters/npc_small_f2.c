/* FILE 2 ONLY | game > other characters > npc_small_f2.c */
/* File 2: the every-frame update of two kinds of computer-run character (NPC), and small helpers. Which NPC models are
   of each kind is decided by File 2's NPC code (Npc_PlaceFromScenario, still in assembly). Words used here (state, way,
   request, held) are explained in command_steps/command_steps.c.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actor_f2.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "job.h"
#include "object.h"
#include "options.h"
#include "game_player_commands_decls.h"

/* An NPC's turn in a conversation: its record sits at 0x10C0 in the NPC's work area. */
typedef struct NpcCycle NpcCycle;
#define NPC_CYCLE(n) ((NpcCycle *)((u8 *)(n) + 0x10C0))
s32 Npc_GetLifeStatus(Npc *n);
void Npc_StepConversationTurn(Npc *n, NpcCycle *cycle);
void queue_actor_message_with_zero_payload(u8 slot);
void Npc_SendActionToOthers(Npc *n, u8 kind);
void Player_StepReduced(Npc *n);
void send_periodic_actions_to_others(Npc *n);
void actor_command_post_update_original_noop(Npc *n);
void func_006A0A90(Person *n);
void func_00712E00(Npc *n);
void func_00712EB0(Npc *n);
void func_00712FF0(Npc *n);
void func_00712FC0(Npc *n);
void func_00712FA0(Npc *n);
void func_00712FB0(Npc *n);
void func_00712FD0(Npc *n);
void func_00712FE0(Npc *n);
void func_00713BB0(Npc *n);
void func_00713C90(Npc *n);
void run_npc_commands_while_alive(Npc *n);
void func_00713CD0(Npc *n);
void func_00713CB0(Npc *n);
void func_00713CC0(Npc *n);
void func_00713CE0(Npc *n);
void func_00713CF0(Npc *n);

/* File 2: state 2 of the first kind of NPC (its update is func_006A07D0), every frame while it lives: runs its own
   scene (func_006A0A90) and its turn in a conversation. When it is hurt it goes to state 3 (hurt: it waits for its
   health to settle); when it dies, to state 4 with no health left, and the message that says so is queued. A change of
   state is sent to the other players.
   Games: File 2 only.
   Versions: Japanese. */
void func_006A0A10(Npc *n) {
    s32 life = Npc_GetLifeStatus(n);

    if (life == 0) {
        func_006A0A90(&n->person);
        Npc_StepConversationTurn(n, NPC_CYCLE(n));
        return;
    }
    if (life == 1) {
        n->state = 3;
    } else {
        n->state = 4;
        n->hp = 0; /* no health left */
        queue_actor_message_with_zero_payload(n->slot);
    }
    Npc_SendActionToOthers(n, 0);
}

/* File 2: runs the second kind of NPC for one frame: the step for its state, then the updates every such character gets
   (it moves its body with Player_StepReduced, plays any message waiting for it, sends its actions to the other players
   online, and runs an empty step the original keeps). File 2's NPC code (Npc_PlaceFromScenario, still in assembly)
   runs it every frame for each NPC of that kind.
   Games: File 2 only.
   Versions: Japanese. */
void func_00712D10(Npc *n) {
    switch (n->state) {
    case 0:
        func_00712E00(n);
        break;
    case 1:
        func_00712EB0(n);
        break;
    case 2:
        func_00712FF0(n);
        break;
    case 3:
        func_00712FC0(n);
        break;
    case 5:
        func_00712FA0(n);
        break;
    case 6:
        func_00712FB0(n);
        break;
    case 7:
        func_00712FD0(n);
        break;
    case 4:
        func_00712FE0(n);
        break;
    }
    Player_StepReduced(n);
    Npc_PlayQueuedTransitionMessage(n);
    send_periodic_actions_to_others(n);
    actor_command_post_update_original_noop(n);
}

/* File 2: runs the third kind of NPC for one frame: the step for its state, then the same updates every such character
   gets as func_00712D10. File 2's NPC code (Npc_PlaceFromScenario, still in assembly) runs it every frame for each NPC
   of that kind.
   Games: File 2 only.
   Versions: Japanese. */
void func_00713AC0(Npc *n) {
    switch (n->state) {
    case 0:
        func_00713BB0(n);
        break;
    case 1:
        func_00713C90(n);
        break;
    case 2:
        run_npc_commands_while_alive(n);
        break;
    case 3:
        func_00713CD0(n);
        break;
    case 5:
        func_00713CB0(n);
        break;
    case 6:
        func_00713CC0(n);
        break;
    case 7:
        func_00713CE0(n);
        break;
    case 4:
        func_00713CF0(n);
        break;
    }
    Player_StepReduced(n);
    Npc_PlayQueuedTransitionMessage(n);
    send_periodic_actions_to_others(n);
    actor_command_post_update_original_noop(n);
}

/* File 2: moves the third kind of NPC's scene on to its next step: adds one to its scene step (byte 0x1168) and clears
   the three bytes of the step's own progress. func_00713D80 calls it when the character's motion starts.
   Games: File 2 only.
   Versions: Japanese. */
void func_00713EA0(ActorF2 *a) {
    a->unkFEC = 0;
    a->scriptPhase++;
    a->unkFEE = 0;
    a->unkFEF = 0;
}
