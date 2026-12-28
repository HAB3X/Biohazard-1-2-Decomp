/* FILE 1 ONLY | game > other characters > commands > npc_models_0x65_0x67_f1.c */
/* File 1's code of two computer-run characters, NPC models 0x67 and 0x65 (who they are is not known): their updates
   (state machines, see npc_models_0x65_0x67.c) and the steps they call, laid out the way File 1 has the NPC. File
   2's copies are in npc_models_0x65_0x67_f2.c.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"
#include "ver.h"
#include "options.h"
#include "enums/scenario.h"
#include "actor_step.h"
#include "game_player_commands_decls.h"

void Npc67_Init(Npc *n);
void Npc65_Init(Npc *n);
/* match: (kept this way to rebuild the original exactly) the original hands Npc67_AdvancePhase the flags it has just
   read as a second number, which Npc67_AdvancePhase does not use. */
void Npc67_AdvancePhase(Npc *t, s32 flags);
s32 Npc_GetLifeStatus(Npc *n);
s32 Npc_StepConversationTurn(Npc *n, u8 *c);
void Npc_StepRestoreSavedPose(Npc *n);
void Npc_WaitForLifeToSettle(Npc *n);
void queue_actor_message_with_zero_payload(u8 id);
void Npc_SendActionToOthers(Npc *o, u8 kind);
s32 Player_StepReduced(Npc *n);
void send_periodic_actions_to_others(Npc *n);
void actor_command_post_update_original_noop(Npc *n);
void Npc67_Start(Npc *n);
void Npc67_UpdateNormal(Npc *n);
void Npc67_Hurt(Npc *n);
void Npc67_RestoreSavedPose(Npc *n);
void Npc67_EndRoute(Npc *n);
void Npc67_ConversationTurn(Npc *n);
void Npc67_Dead(Npc *n);
void Npc67_RunRoomScript(Npc *n);
void Npc67_WaitForEventFlag(Npc *t);
void Npc65_Start(Npc *n);
void Npc65_UpdateNormal(Npc *n);
void Npc65_Hurt(Npc *n);
void Npc65_RestoreSavedPose(Npc *n);
void Npc65_EndRoute(Npc *n);
void Npc65_ConversationTurn(Npc *n);
void Npc65_Dead(Npc *n);
void Npc65_RunScenarioScript(Npc *t);
void Npc65_RepeatRequest(Npc *t);
void Npc67_WalkToSpot(Npc *n);
void Npc67_FinishRoomScript(Npc *n);

/* The members of an NPC the room scripts read (File 1 offsets). */
typedef struct {
    u8 pad[0xBA0];
    s32 bits;        /* 0xBA0: bit 19 keeps the NPC from changing motion */
    u8 padBA4[0xFB7 - 0xBA4];
    u8 mode;         /* 0xFB7 */
    s8 sub;          /* 0xFB8 */
    u8 padFB9[0xFCC - 0xFB9];
    s8 fcc;          /* 0xFCC */
    u8 padFCD[0xFD2 - 0xFCD];
    u8 phase;        /* 0xFD2 */
    u8 padFD3;
    s16 request;     /* 0xFD4 */
    u8 padFD6[0x1155 - 0xFD6];
    s8 flag1155;     /* 0x1155 */
} NpcScenarioView;

/* File 1: runs every frame for a computer-run character of NPC model 0x67 (103; which person it is is not known yet;
   the NPC code gives it this update by its model when the scenario places it): runs the step for its state, then the
   updates every such character gets. Its states: 0 set up (Npc67_Init), 1 start, 2 its scene while it lives, 3 hurt
   (wait for its health to settle), 4 dead (nothing), 5 back to its saved pose, 6 walk its route to the next room, 7 a
   turn in a conversation. After the state it moves its body (Player_StepReduced), plays any message waiting for it,
   sends its actions to the other players online, and runs an empty step the original keeps. File 2's copy in
   npc_models_0x65_0x67_f2.c is the same code for its own layout.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc67_Update(Npc *n) {
    switch (n->state) {
    case 0:
        Npc67_Init(n);
        break;
    case 1:
        Npc67_Start(n);
        break;
    case 2:
        Npc67_UpdateNormal(n);
        break;
    case 3:
        Npc67_Hurt(n);
        break;
    case 5:
        Npc67_RestoreSavedPose(n);
        break;
    case 6:
        Npc67_EndRoute(n);
        break;
    case 7:
        Npc67_ConversationTurn(n);
        break;
    case 4:
        Npc67_Dead(n);
        break;
    }
    Player_StepReduced(n);
    Npc_PlayQueuedTransitionMessage(n);
    send_periodic_actions_to_others(n);
    actor_command_post_update_original_noop(n);
}

/* State 1 of Npc67_Update: goes to state 2, shows the character and steps its conversation turn.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc67_Start(Npc *n) {
    n->state = 2;
    n->visible = 1; /* drawn */
    Npc_StepConversationTurn(n, (u8 *)n + CHR(0x10A4));
}

/* State 2 of Npc67_Update, every frame: while the character lives it runs its room script (Npc67_RunRoomScript) and
   its conversation turn. Hurt, it goes to state 3; dead, to state 4 with no health, and the other players are told.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc67_UpdateNormal(Npc *n) {
    s32 life = Npc_GetLifeStatus(n);

    if (life == 0) {
        Npc67_RunRoomScript(n);
        Npc_StepConversationTurn(n, (u8 *)n + CHR(0x10A4));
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

/* State 3 of Npc67_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc67_Hurt(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* State 5 of Npc67_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc67_RestoreSavedPose(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* State 6 of Npc67_Update: walks the character's route into the next room (Npc_WalkRouteToNextRoom).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc67_EndRoute(Npc *n) {
    Npc_WalkRouteToNextRoom(n);
}

/* State 7 of Npc67_Update: steps the character's turn in a conversation (Npc_StepConversationTurn).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc67_ConversationTurn(Npc *n) {
    Npc_StepConversationTurn(n, (u8 *)n + CHR(0x10A4));
}

/* State 4 of Npc67_Update: dead: does nothing.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc67_Dead(Npc *n) {
}

/* File 1: every frame while an NPC model 0x67 character lives: in room 0x16 (room 22) it runs the step of its scene for
   its phase (0 wait for event flag 0x79, which the room's script sets; 1 walk to a set place; 2 finish and set event
   flag 0x7A; 3 stand); in any other room it just stands (way 0).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc67_RunRoomScript(Npc *n) {

    if (n->room == 0x16) {
        switch (n->phase) {
        case 0:
            Npc67_WaitForEventFlag(n);
            break;
        case 1:
            Npc67_WalkToSpot(n);
            break;
        case 2:
            Npc67_FinishRoomScript(n);
            break;
        case 3:
            if (!(n->status & 0x80000)) {
                if (n->way != 0) {
                    n->act[0] = 0;
                    n->act[1] = 0;
                    n->act[2] = 0;
                    n->act[3] = 0;
                    n->wayStep[0] = 0;
                }
                n->way = 0;
                n->visible = 1; /* drawn */
            }
            break;
        }
    } else if (!(n->status & 0x80000)) {
        if (n->way != 0) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->wayStep[0] = 0;
        }
        n->way = 0;
        n->visible = 1; /* drawn */
    }
}

/* File 1: phase 0 of NPC model 0x67's room 0x16 scene: the character stands (way 0), then waits each frame until event
   flag 0x79 is set (the room's script sets it; what story moment that is is not known yet) and moves the scene on to
   phase 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc67_WaitForEventFlag(Npc *t) {
    NpcScenarioView *v = (NpcScenarioView *)t;
    s32 flags;

    switch (v->phase) {
    case 0:
        if (!(v->bits & 0x80000)) {
            if (v->mode != 0) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                v->sub = 0;
            }
            v->mode = 0;
            t->visible = 1; /* drawn */
        }
        v->phase++;
    case 1:
        flags = gWorldState.flagBanks[6][3];
        if (flags & 0x02000000) {
            Npc67_AdvancePhase(t, flags);
        }
        return;
    }
}

/* File 1: runs every frame for a computer-run character of NPC model 0x65 (101; which person it is is not known yet;
   the NPC code gives it this update by its model): the same states and updates as Npc67_Update, with its own scene in
   state 2 (Npc65_RunScenarioScript). After the state it moves its body (Player_StepReduced), plays any message waiting
   for it, sends its actions to the other players online, and runs an empty step the original keeps.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc65_Update(Npc *n) {
    switch (n->state) {
    case 0:
        Npc65_Init(n);
        break;
    case 1:
        Npc65_Start(n);
        break;
    case 2:
        Npc65_UpdateNormal(n);
        break;
    case 3:
        Npc65_Hurt(n);
        break;
    case 5:
        Npc65_RestoreSavedPose(n);
        break;
    case 6:
        Npc65_EndRoute(n);
        break;
    case 7:
        Npc65_ConversationTurn(n);
        break;
    case 4:
        Npc65_Dead(n);
        break;
    }
    Player_StepReduced(n);
    Npc_PlayQueuedTransitionMessage(n);
    send_periodic_actions_to_others(n);
    actor_command_post_update_original_noop(n);
}

/* State 1 of Npc65_Update: goes to state 2, shows the character and steps its conversation turn.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc65_Start(Npc *n) {
    n->state = 2;
    n->visible = 1; /* drawn */
    Npc_StepConversationTurn(n, (u8 *)n + CHR(0x10A4));
}

/* State 2 of Npc65_Update, every frame: while the character lives it runs its scenario scene
   (Npc65_RunScenarioScript) and its conversation turn. Hurt, it goes to state 3; dead, to state 4 with no health,
   and the other players are told.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc65_UpdateNormal(Npc *n) {
    s32 life = Npc_GetLifeStatus(n);

    if (life == 0) {
        Npc65_RunScenarioScript(n);
        Npc_StepConversationTurn(n, (u8 *)n + CHR(0x10A4));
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

/* State 3 of Npc65_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc65_Hurt(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* State 5 of Npc65_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc65_RestoreSavedPose(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* State 6 of Npc65_Update: walks the character's route into the next room (Npc_WalkRouteToNextRoom).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc65_EndRoute(Npc *n) {
    Npc_WalkRouteToNextRoom(n);
}

/* State 7 of Npc65_Update: steps the character's turn in a conversation (Npc_StepConversationTurn).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc65_ConversationTurn(Npc *n) {
    Npc_StepConversationTurn(n, (u8 *)n + CHR(0x10A4));
}

/* State 4 of Npc65_Update: dead: does nothing.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc65_Dead(Npc *n) {
}

/* Every frame while an NPC model 0x65 character lives: runs its scene (Npc65_RepeatRequest) only in The Hive
   (scenario 28).
   Name: worked out from what it does.
   How the games differ: File 2's runs its own scene in Flashback (scenario 26) instead.
   Games: File 1 only.
   Versions: Japanese. */
void Npc65_RunScenarioScript(Npc *t) {
    switch (gOptions.scenario) {
    case SCENARIO_THE_HIVE:
        Npc65_RepeatRequest(t);
        break;
    }
}

/* File 1: The Hive scene of an NPC model 0x65 character, every frame: plays scripted motion 0x64D (way 8; what it looks
   like is not known yet), starting it again each time it ends, and stops (moves on to a step that does nothing) once
   event flag 0x27 is set by the room's script.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc65_RepeatRequest(Npc *t) {
    NpcScenarioView *v = (NpcScenarioView *)t;
    u8 phase = v->phase;
    switch (phase) {
    case 0:
        v->request = 0x64D;
        v->flag1155 = 1;
        v->fcc = 1;
        v->mode = 0xFF;
        if (!(v->bits & 0x80000)) {
            if (v->mode != 8) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                v->sub = 0;
            }
            v->mode = 8;
            t->visible = 1; /* drawn */
        }
        v->phase++;
        break;
    case 1:
        if (gWorldState.flagBanks[6][1] & 0x80) {
            v->phase = phase + 1;
        }
        if (v->fcc == 0) {
            v->request = 0x64D;
            v->flag1155 = 1;
            v->fcc = 1;
            v->mode = 0xFF;
            if (!(v->bits & 0x80000)) {
                if (v->mode != 8) {
                    t->act[0] = 0;
                    t->act[1] = 0;
                    t->act[2] = 0;
                    t->act[3] = 0;
                    v->sub = 0;
                }
                v->mode = 8;
                t->visible = 1; /* drawn */
            }
        }
        break;
    case 2:
        break;
    }
}
