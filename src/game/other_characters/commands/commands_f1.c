/* FILE 1 ONLY | game > other characters > commands > commands_f1.c */
/* Command states of computer-run characters. */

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

/* The update of NPC model 0xCE (the NPC pool sets it by model): runs the handler for the NPC's current
   command state, then its common updates.
   File 1 only. */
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

/* Clears the NPC's way and step bytes, puts it in action 0 and state 1 and, unless flag 0x80000 is set, shows it.
   File 1 only. */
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

/* Sets the NPC's command state to 2, shows it and steps its conversation turn (Npc_StepConversationTurn).
   File 1 only. */
void NpcCE_Start(Npc *n) {
    n->state = 2;
    n->visible = 1; /* drawn */
    Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* Calls Npc_StepRestoreSavedPose with its arguments.
   File 1 only. */
void NpcCE_RestorePose(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* Calls Npc_WalkRouteToNextRoom with its arguments.
   File 1 only. */
void NpcCE_WalkRoute(Npc *n) {
    Npc_WalkRouteToNextRoom(n);
}

/* Calls Npc_WaitForLifeToSettle with its arguments.
   File 1 only. */
void NpcCE_WaitForLife(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* Steps the NPC's conversation turn (Npc_StepConversationTurn).
   File 1 only. */
void NpcCE_ConversationTurn(Npc *n) {
    Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty)
   File 1 only. */
void NpcCE_Dead(Npc *n) {
}

/* Runs the room 1 or room 2 script routine selected by the actor's id (0x1E2) and phase (0x1150).
   File 1 only. */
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

/* Waits for a global flag and then moves the room script on; resets the actor while its flag is clear.
   File 1 only. */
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

/* NpcCB_Update: NPC callback, update.
   The update of NPC model 0xCB (the NPC pool sets it by model): runs the handler for the NPC's current
   command state, then its common updates.
   File 1 only. */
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

/* Clears the NPC's way and step bytes, puts it in action 0 and state 1 and, unless flag 0x80000 is set, shows it.
   File 1 only. */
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

/* NpcCB_Start: NPC callback, start.
   Sets the NPC's command state to 2, shows it and steps its conversation turn (Npc_StepConversationTurn).
   File 1 only. */
void NpcCB_Start(Npc *n) {
    n->state = 2;
    n->visible = 1; /* drawn */
    Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* NpcCB_RestorePose: NPC callback, restore pose.
   Calls Npc_StepRestoreSavedPose with its arguments.
   File 1 only. */
void NpcCB_RestorePose(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* NpcCB_WalkRoute: NPC callback, walk route.
   Calls Npc_WalkRouteToNextRoom with its arguments.
   File 1 only. */
void NpcCB_WalkRoute(Npc *n) {
    Npc_WalkRouteToNextRoom(n);
}

/* Calls Npc_WaitForLifeToSettle with its arguments.
   File 1 only. */
void NpcCB_WaitForLife(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* Steps the NPC's conversation turn (Npc_StepConversationTurn).
   File 1 only. */
void NpcCB_ConversationTurn(Npc *n) {
    Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty)
   File 1 only. */
void NpcCB_Dead(Npc *n) {
}

/* Runs the NPC's room script when the scenario is 0x29.
   File 1 only. */
void Npc_StepRoomScriptInScenario29(Thing *t) {
    switch (gOptions.scenario) {
    case SCENARIO_DECISIONS_DECISIONS:
        Npc_RunScenario29Job(t);
        break;
    }
}

/* Scenario 0x29: in room 0x50 runs the handler for the NPC's script phase (0x1150); in room 0x4C keeps it at request
   0x64D (way 8), asking again each time it ends.
   File 1 only. */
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
