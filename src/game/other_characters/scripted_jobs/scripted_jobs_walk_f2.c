/* FILE 2 ONLY | game > other characters > scripted jobs > scripted_jobs_walk_f2.c */
/* Scripted jobs of computer-run characters. */

#include "common.h"
#include "actor_f2.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "job.h"
#include "object.h"
#include "options.h"
#include "thing.h"
#include "ver.h"
#include "model.h"
#include "item.h"
#include "crow_actions.h"
#include "npc_door_f1.h"
#include "game_player_commands_decls.h"
#include "game_setup.h"
#include "game_player_decls.h"

void Player_StepReduced(Npc *n);
void send_periodic_actions_to_others(Npc *n);
void actor_command_post_update_original_noop(Npc *n);
void reset_command_steps_and_mark_record(Npc *n);
void reset_command_steps_to_two_and_send(Npc *n);
void func_006F8380(Npc *n);
void func_006F8350(Npc *n);
void func_006F8330(Npc *n);
void func_006F8340(Npc *n);
void func_006F8360(Npc *n);
void func_006F8370(Npc *n);

s32 Npc_GetLifeStatus(Npc *n);
s32 Npc_StepConversationTurn(Npc *n, void *turn);
void queue_actor_message_with_zero_payload(u8 slot);
void Npc_SendActionToOthers(Npc *o, u8 kind);
void func_006F8410(Npc *n);

/* File 2 tests flag 0x8000000 where File 1 tests 0x80000. */
#define NPC_MODE2(n, m)                     \
    if (!((n)->status & 0x8000000)) {       \
        if ((n)->way != (m)) {           \
            (n)->act[0] = 0;                \
            (n)->act[1] = 0;                \
            (n)->act[2] = 0;                \
            (n)->act[3] = 0;                \
            (n)->wayStep[0] = 0;             \
        }                                   \
        (n)->way = (m);                  \
        (n)->visible = 1;                   \
    }
s32 refresh_script_target_cooldown_8(Npc *n);


/* Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it.
   File 2 only. */
void func_006F80B0(Npc *n) {
    switch (n->state) {
    case 0:
        reset_command_steps_and_mark_record(n);
        break;
    case 1:
        reset_command_steps_to_two_and_send(n);
        break;
    case 2:
        func_006F8380(n);
        break;
    case 3:
        func_006F8350(n);
        break;
    case 5:
        func_006F8330(n);
        break;
    case 6:
        func_006F8340(n);
        break;
    case 7:
        func_006F8360(n);
        break;
    case 4:
        func_006F8370(n);
        break;
    }
    Player_StepReduced(n);
    Npc_PlayQueuedTransitionMessage(n);
    send_periodic_actions_to_others(n);
    actor_command_post_update_original_noop(n);
}

/* While the NPC is well, runs its own step and its conversation turn; otherwise sets its state (3 hurt, 4 dead,
   with event flag 0x50 and its health cleared) and tells the others.
   File 2 only. */
void func_006F8380(Npc *n) {
    s32 life = Npc_GetLifeStatus(n);

    if (life == 0) {
        func_006F8410(n);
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

/* Sets bit 0 of the actor's flags at 0x546.
   File 2 only. */
void func_006F8DE0(ActorF2 *a) {
    a->moveFlags |= 1; /* for this frame: walls do not stop it */
}

/* Has the NPC stop following player unk103E - 1 (state 0) once the two are in different rooms; returns 1.
   File 2 only. */
s32 Npc_LetGoOfPlayerF2(ActorF2 *n) {
    DrawObjFull *o = &gPlayers[n->unk103E - 1];

    if (n->room != o->room) {
        ActorF2_EnterState(n, 0);
        n->unk103E = 0;
    }
    return 1;
}

/* Looks for the player the NPC follows, at most once in eight frames after a change; returns whether it has one.
   File 2 only. */
s32 refresh_script_target_cooldown_8(Npc *n) {
    s32 p;

    if (Room_ActorIsOurs(1, n->slot)) {
        if (n->lookWait2 == 0) {
            n->findKind = 4;
            Npc_FindWantedTarget(n);
            if (n->found == NULL) {
                p = 0;
                NPC_MODE2(n, 0);
            } else {
                p = n->found->kind + 1;
            }
            /* Written this way so it rebuilds the original exactly; the game plays the same. match: reading
               unk1021[1] by name here comes out 1 instruction shorter. */
            if (p != *(u8 *)((s32)n + 0x103E)) {
                n->unk1021[1] = p;
                Npc_QueueTransitionMessage(n, 3);
                n->lookWait2 = 8;
            }
            if (p == 0) {
                return 0;
            }
        } else {
            n->lookWait2--;
            return 0;
        }
    } else if (n->unk1021[1] == 0) {
        NPC_MODE2(n, 0);
        return 0;
    }
    return 1;
}
