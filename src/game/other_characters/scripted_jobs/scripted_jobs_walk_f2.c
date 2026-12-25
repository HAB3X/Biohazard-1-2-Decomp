/* FILE 2 ONLY | game > other characters > scripted jobs > scripted_jobs_walk_f2.c */
/* File 2's scripted-job character: its update (func_006F80B0) and life state, the player it follows, and a wall
   pass.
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
void Npc_RunRoomStep();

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


/* Runs every frame for a computer-run character: File 2's NPC pool (still in assembly) gives it as the update by NPC
   model, as File 1 does ScriptedNpc_Update. Its states: 0 reset, 1 start, 2 its scripted job while it lives
   (func_006F8380), 3 hurt, 4 dead, 5 back to its saved pose, 6 walk its route to the next room, 7 a conversation
   turn. After the state it plays any queued message and sends its actions to the other players online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* State 2 of func_006F80B0, every frame: while the character lives it runs its job step (Npc_RunRoomStep) and its
   conversation turn. Hurt, it goes to state 3; dead, to state 4 with no health and event flag 0x50 set, and the
   other players are told.
   Games: File 2 only.
   Versions: Japanese. */
void func_006F8380(Npc *n) {
    s32 life = Npc_GetLifeStatus(n);

    if (life == 0) {
        Npc_RunRoomStep(n);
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

/* Lets the character pass through walls for this frame (bit 0 of its move flags).
   Games: File 2 only.
   Versions: Japanese. */
void func_006F8DE0(ActorF2 *a) {
    a->moveFlags |= 1; /* for this frame: walls do not stop it */
}

/* Stops the character following its player (number unk103E - 1) once the two are in different rooms: it goes back to
   state 0 and follows no one. Always answers 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Npc_LetGoOfPlayerF2(ActorF2 *n) {
    DrawObjFull *o = &gPlayers[n->unk103E - 1];

    if (n->room != o->room) {
        ActorF2_EnterState(n, 0);
        n->unk103E = 0;
    }
    return 1;
}

/* On the machine that runs the character: looks for the player it should follow, at most once every 8 frames (about
   a quarter of a second) after a change, and tells the other players when it changes. Elsewhere it keeps the choice
   the owner sent. Answers 1 while it has someone to follow.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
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
