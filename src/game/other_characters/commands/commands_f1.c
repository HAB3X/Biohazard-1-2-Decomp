/* FILE 1 ONLY | game > other characters > commands > commands_f1.c */
/* The updates of two kinds of computer-run character (NPC models 0xCE and 0xCB) and their states, the room 1 and
   room 2 scenes, and the Decisions, Decisions scene (scenario 41).
   Games: File 1 only.
   Versions: Japanese. */
#include "common.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"
#include "job.h"
#include "ver.h"
#include "options.h"
#include "game_player_commands_decls.h"
#include "enums/scenario.h"

void classify_command_admission_or_tick_room(Npc *n);
void classify_command_admission_or_tick(Npc *n);
void NpcCE_Start(Npc *n);
void NpcCB_Start(Npc *n);
void NpcCE_RestorePose(Npc *n);
void NpcCE_WalkRoute(Npc *n);
void NpcCE_WaitForLife(Npc *n);
void NpcCE_ConversationTurn(Npc *n);
void NpcCE_Dead(Npc *n);
void NpcCB_RestorePose(Npc *n);
void NpcCB_WalkRoute(Npc *n);
void NpcCB_WaitForLife(Npc *n);
void NpcCB_ConversationTurn(Npc *n);
void NpcCB_Dead(Npc *n);
void Npc_InitRoomRouteCommandStep1(Npc *n);
void initialize_room_route_command_reset(Npc *n);
s32 Player_StepReduced(Npc *n);
void send_periodic_actions_to_others(Npc *n);
void actor_command_post_update_original_noop(Npc *n);

/* The NPC cycle record at 0x10A4 of an NPC (game/other_characters/scripted_jobs/scripted_jobs.c). */
typedef struct NpcCycle NpcCycle;
void Npc_StepRestoreSavedPose(Npc *n);
void Npc_WaitForLifeToSettle(Npc *n);
void Npc_StepConversationTurn(Npc *n, NpcCycle *c);
void idle_until_global_bit_then_advance(Actor *n);
void approach_fixed_exit_then_deactivate(Actor *n);
void Npc_WalkInToWaitPoint(Actor *n);
void wait_global400_then_advance(Npc *n);
void Npc_StepRoom2Route(Npc *n);

void Npc_AdvanceScriptPhase(void *n);
void save_actor_6d6de0_transform(void);

void idle_then_advance_script_phase(Actor *t);
void approach_scenario29_fixed_position(Thing *t);
void rotate_then_relocate_actor(Thing *t);

typedef struct {
    u8 pad0[0xBA0];
    u32 flags;
    u8 padBA4[0xFB7 - 0xBA4];
    u8 held;
    s8 heldB;
    u8 padFB9[0xFCC - 0xFB9];
    s8 fcc;
    u8 padFCD[0xFD1 - 0xFCD];
    u8 step;
    u8 padFD2[0xFD4 - 0xFD2];
    s16 motion;
    u8 padFD6[0x1150 - 0xFD6];
    s32 phase;
    u8 pad1154;
    s8 unk1155;
} CommandsScenarioView;
void Npc_RunScenario29Job(Thing *t);

/* Runs every frame for a computer-run character of NPC model 0xCE (the NPC pool gives it this update by model when
   the scenario places it): runs the step for its state (state 2: classify_command_admission_or_tick_room), then the
   common updates. Its states: 0 reset, 1 start, 2 its room's scripted steps while it lives, 3 hurt (wait for its
   health to settle), 4 dead (nothing), 5 back to its saved pose, 6 walk its route to the next room, 7 a conversation
   turn. After the state it plays any queued message and sends its actions to the other players online.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void NpcCE_Update(Npc *n) {
    switch (n->state) {
    case 0:
        Npc_InitRoomRouteCommandStep1(n);
        break;
    case 1:
        NpcCE_Start(n);
        break;
    case 2:
        classify_command_admission_or_tick_room(n);
        break;
    case 3:
        NpcCE_WaitForLife(n);
        break;
    case 5:
        NpcCE_RestorePose(n);
        break;
    case 6:
        NpcCE_WalkRoute(n);
        break;
    case 7:
        NpcCE_ConversationTurn(n);
        break;
    case 4:
        NpcCE_Dead(n);
        break;
    }
    Player_StepReduced(n);
    Npc_PlayQueuedTransitionMessage(n);
    send_periodic_actions_to_others(n);
    actor_command_post_update_original_noop(n);
}

/* State 0 of NpcCE_Update: clears the character's script steps, action and way (its walk-and-motion program), goes
   to state 1 and, unless it is held (status bit 0x80000), shows it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Npc_InitRoomRouteCommandStep1(Npc *n) {
    n->scriptStep[3] = 0;
    n->scriptStep[2] = 0;
    n->scriptStep[1] = 0;
    n->scriptStep[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->wayStep[0] = 0;
    n->way = 0;
    n->state = 1;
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
}

/* State 1 of NpcCE_Update: goes to state 2, shows the character and steps its conversation turn.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void NpcCE_Start(Npc *n) {
    n->state = 2;
    n->visible = 1; /* drawn */
    Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* State 5 of NpcCE_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void NpcCE_RestorePose(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* State 6 of NpcCE_Update: walks the character's route to the next room (Npc_WalkRouteToNextRoom).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void NpcCE_WalkRoute(Npc *n) {
    Npc_WalkRouteToNextRoom(n);
}

/* State 3 of NpcCE_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void NpcCE_WaitForLife(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* State 7 of NpcCE_Update: steps the character's turn in a conversation (Npc_StepConversationTurn).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void NpcCE_ConversationTurn(Npc *n) {
    Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* State 4 of NpcCE_Update (dead): does nothing.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void NpcCE_Dead(Npc *n) {
}

/* Every frame while the character lives (classify_command_admission_or_tick_room calls it): runs the step of its
   scripted scene for its room and phase. Room 1: 0 wait for a flag, 1 walk to the exit and leave, 2 stand. Room 2: 0
   walk in to the waiting point, 1 wait for event flag 0x2A (wait_global400_then_advance), 2 walk the room 2 route.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void dispatch_room_one_two_script(Npc *n) {

    if (n->room == 1) {
        switch (n->phase) {
        case 0:
            idle_until_global_bit_then_advance(&n->actor);
            break;
        case 1:
            approach_fixed_exit_then_deactivate(&n->actor);
            break;
        case 2:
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
    } else if (n->room == 2) {
        switch (n->phase) {
        case 0:
            Npc_WalkInToWaitPoint(&n->actor);
            break;
        case 1:
            wait_global400_then_advance(n);
            break;
        case 2:
            Npc_StepRoom2Route(n);
            break;
        }
    }
}

/* Phase 1 of the room 2 scene, every frame: once event flag 0x2A is set, moves the scene on and saves the
   character's place; until then it stands (way 0) and is shown.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void wait_global400_then_advance(Npc *n) {
    if (gWorldState.flags[0x61] & 0x400) {
        Npc_AdvanceScriptPhase(n);
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: called without its
           actor, which the call before leaves in a0; passing it adds two instructions */
        save_actor_6d6de0_transform();
        return;
    }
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
}

/* NpcCB_Update: CB stands for callback.
   Runs every frame for a computer-run character of NPC model 0xCB (the NPC pool gives it this update by model when
   the scenario places it): runs the step for its state (state 2: classify_command_admission_or_tick), then the
   common updates. Its states: 0 reset, 1 start, 2 its room's scripted steps while it lives, 3 hurt (wait for its
   health to settle), 4 dead (nothing), 5 back to its saved pose, 6 walk its route to the next room, 7 a conversation
   turn. After the state it plays any queued message and sends its actions to the other players online.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void NpcCB_Update(Npc *n) {
    switch (n->state) {
    case 0:
        initialize_room_route_command_reset(n);
        break;
    case 1:
        NpcCB_Start(n);
        break;
    case 2:
        classify_command_admission_or_tick(n);
        break;
    case 3:
        NpcCB_WaitForLife(n);
        break;
    case 5:
        NpcCB_RestorePose(n);
        break;
    case 6:
        NpcCB_WalkRoute(n);
        break;
    case 7:
        NpcCB_ConversationTurn(n);
        break;
    case 4:
        NpcCB_Dead(n);
        break;
    }
    Player_StepReduced(n);
    Npc_PlayQueuedTransitionMessage(n);
    send_periodic_actions_to_others(n);
    actor_command_post_update_original_noop(n);
}

/* State 0 of NpcCB_Update: clears the character's script steps, action and way (its walk-and-motion program), goes
   to state 1 and, unless it is held (status bit 0x80000), shows it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void initialize_room_route_command_reset(Npc *n) {
    n->scriptStep[3] = 0;
    n->scriptStep[2] = 0;
    n->scriptStep[1] = 0;
    n->scriptStep[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->wayStep[0] = 0;
    n->way = 0;
    n->state = 1;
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
}

/* NpcCB_Start: CB stands for callback.
   State 1 of NpcCB_Update: goes to state 2, shows the character and steps its conversation turn.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void NpcCB_Start(Npc *n) {
    n->state = 2;
    n->visible = 1; /* drawn */
    Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* NpcCB_RestorePose: CB stands for callback.
   State 5 of NpcCB_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void NpcCB_RestorePose(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* NpcCB_WalkRoute: CB stands for callback.
   State 6 of NpcCB_Update: walks the character's route to the next room (Npc_WalkRouteToNextRoom).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void NpcCB_WalkRoute(Npc *n) {
    Npc_WalkRouteToNextRoom(n);
}

/* State 3 of NpcCB_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void NpcCB_WaitForLife(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* State 7 of NpcCB_Update: steps the character's turn in a conversation (Npc_StepConversationTurn).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void NpcCB_ConversationTurn(Npc *n) {
    Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* State 4 of NpcCB_Update (dead): does nothing.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void NpcCB_Dead(Npc *n) {
}

/* Every frame while the character lives (classify_command_admission_or_tick calls it): runs its scripted scene, only
   in Decisions, Decisions (scenario 41, 0x29).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Npc_StepRoomScriptInScenario29(Thing *t) {
    switch (gOptions.scenario) {
    case SCENARIO_DECISIONS_DECISIONS:
        Npc_RunScenario29Job(t);
        break;
    }
}

/* The Decisions, Decisions scene of a character, every frame. In room 0x50 it runs the step for its phase: 0 wait,
   then move on; 1 walk to a fixed place; 2 turn, then move to another place. In room 0x4C it plays scripted request
   0x64D with way 8, starting it again each time it ends.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Npc_RunScenario29Job(Thing *t) {
    CommandsScenarioView *v = (CommandsScenarioView *)t;

    if (t->room == 0x50) {
        switch (v->phase) {
        case 0:
            idle_then_advance_script_phase(&t->actor);
            break;
        case 1:
            approach_scenario29_fixed_position(t);
            break;
        case 2:
            rotate_then_relocate_actor(t);
            break;
        }
    } else if (t->room == 0x4C) {
        switch (v->phase) {
        case 0:
            v->motion = 0x64D;
            v->unk1155 = 1;
            v->fcc = 1;
            v->held = 0xFF;
            if (!(v->flags & 0x80000)) {
                if (v->held != 8) {
                    t->act[0] = 0;
                    t->act[1] = 0;
                    t->act[2] = 0;
                    t->act[3] = 0;
                    v->heldB = 0;
                }
                v->held = 8;
                t->visible = 1; /* drawn */
            }
            v->step++;
            break;
        case 1:
            if (v->fcc == 0) {
                v->motion = 0x64D;
                v->unk1155 = 1;
                v->fcc = 1;
                v->held = 0xFF;
                if (!(v->flags & 0x80000)) {
                    if (v->held != 8) {
                        t->act[0] = 0;
                        t->act[1] = 0;
                        t->act[2] = 0;
                        t->act[3] = 0;
                        v->heldB = 0;
                    }
                    v->held = 8;
                    t->visible = 1; /* drawn */
                }
            }
            break;
        case 2:
            break;
        }
    }
}
