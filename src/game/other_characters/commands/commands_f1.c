/* FILE 1 ONLY | game > other characters > commands > commands_f1.c */
/* File 1: the updates of two kinds of computer-run character (NPC models 0xCE and 0xCB; which people they are is not
   known yet) and their states, the room 1 and room 2 scenes, and the Decisions, Decisions scene (scenario 41). The
   NpcCB and NpcCE names come from these model numbers. Words used here (state, way, request, held) are explained in
   ../command_steps/command_steps.c. */
#include "common.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"
#include "job.h"
#include "ver.h"
#include "options.h"
#include "game_player_commands_decls.h"
#include "enums/scenario.h"

void NpcCE_StepWhileAlive(Npc *n);
void NpcCB_StepWhileAlive(Npc *n);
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
void NpcCE_Reset(Npc *n);
void NpcCB_Reset(Npc *n);
s32 Npc_StepReduced(Npc *n);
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
    u8 pad0[CHR(0xBA0)];
    u32 flags;
    u8 padBA4[CHR(0xFB7) - CHR(0xBA4)];
    u8 way;             /* 0xFB7: how it moves */
    s8 wayStep;         /* 0xFB8 */
    u8 padFB9[0xFCC - 0xFB9];
    s8 scriptKind;      /* 0xFCC: back to 0 once the motion has ended */
    u8 padFCD[0xFD1 - 0xFCD];
    u8 step;
    u8 padFD2[0xFD4 - 0xFD2];
    s16 scriptRequest;  /* 0xFD4: the motion to play */
    u8 padFD6[0x1150 - 0xFD6];
    s32 phase;
    u8 pad1154;
    s8 unk1155;
} CommandsScenarioView;
void Npc_RunScenario29Job(Thing *t);

/* Runs every frame for a computer-run character of NPC model 0xCE (206; which person it is is not known yet; the NPC
   code gives it this update by its model when the scenario places it): runs the step for its state, then the updates
   every such character gets. Its states: 0 reset, 1 start, 2 its room's scene while it lives
   (NpcCE_StepWhileAlive), 3 hurt (wait for its health to settle), 4 dead (nothing), 5 back to its
   saved pose, 6 walk its route to the next room, 7 a turn in a conversation. After the state it moves its body
   (Npc_StepReduced), plays any message waiting for it, sends its actions to the other players online, and runs an
   empty step the original keeps. */
void NpcCE_Update(Npc *n) {
    switch (n->state) {
    case 0:
        NpcCE_Reset(n);
        break;
    case 1:
        NpcCE_Start(n);
        break;
    case 2:
        NpcCE_StepWhileAlive(n);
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
    Npc_StepReduced(n);
    Npc_PlayQueuedTransitionMessage(n);
    send_periodic_actions_to_others(n);
    actor_command_post_update_original_noop(n);
}

/* State 0 of NpcCE_Update: clears the character's scene steps, actions and way (back to 0, standing) and moves it on to
   state 1 (start); unless it is held (status bit 0x80000: a scripted action running) it is also shown. Runs once, on
   the frame the character is placed.
   Name: from a fan's label list. */
void NpcCE_Reset(Npc *n) {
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

/* State 1 of NpcCE_Update: goes to state 2, shows the character and steps its conversation turn. */
void NpcCE_Start(Npc *n) {
    n->state = 2;
    n->visible = 1; /* drawn */
    Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + CHR(0x10A4)));
}

/* State 5 of NpcCE_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose). */
void NpcCE_RestorePose(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* State 6 of NpcCE_Update: walks the character's route to the next room (Npc_WalkRouteToNextRoom). */
void NpcCE_WalkRoute(Npc *n) {
    Npc_WalkRouteToNextRoom(n);
}

/* State 3 of NpcCE_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle). */
void NpcCE_WaitForLife(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* State 7 of NpcCE_Update: steps the character's turn in a conversation (Npc_StepConversationTurn). */
void NpcCE_ConversationTurn(Npc *n) {
    Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + CHR(0x10A4)));
}

/* State 4 of NpcCE_Update (dead): does nothing. */
void NpcCE_Dead(Npc *n) {
}

/* Every frame while an NPC model 0xCE character lives (NpcCE_StepWhileAlive calls it): runs the step
   of its scene for its room and phase. Room 1: phase 0 waits for event flag 0x20 (idle_until_global_bit_then_advance),
   1 walks to the exit and leaves for room 2, 2 stands. Room 2: phase 0 walks in to the waiting place, 1 waits for event
   flag 0x2A (wait_global400_then_advance), 2 walks the room 2 route.
   Name: from a fan's label list. */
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

/* Phase 1 of the room 2 scene (NPC model 0xCE), every frame: once event flag 0x2A is set (bit 0x400 of word 0x61 of the
   flags, the "global400" in the name), the scene moves on to phase 2 and the character's place is saved to its record;
   until then it stands (way 0) and is shown.
   Name: from a fan's label list. */
void wait_global400_then_advance(Npc *n) {
    if (gWorldState.flags[0x61] & 0x400) {
        Npc_AdvanceScriptPhase(n);
        /* match: (kept this way to rebuild the original exactly) called with nothing handed over: the character is
           still in the processor's first argument place from the call before, and handing it over again adds two
           instructions. */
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

/* NpcCB_Update: CB is the NPC model number 0xCB here, not callback.
   Runs every frame for a computer-run character of NPC model 0xCB (203; which person it is is not known yet; the NPC
   code gives it this update by its model when the scenario places it): runs the
   step for its state, then the updates every such character gets. Its states: 0 reset, 1 start, 2 its scene while it
   lives (NpcCB_StepWhileAlive), 3 hurt (wait for its health to settle), 4 dead (nothing), 5 back to its
   saved pose, 6 walk its route to the next room, 7 a turn in a conversation. After the state it moves its body
   (Npc_StepReduced), plays any message waiting for it, sends its actions to the other players online, and runs an
   empty step the original keeps. */
void NpcCB_Update(Npc *n) {
    switch (n->state) {
    case 0:
        NpcCB_Reset(n);
        break;
    case 1:
        NpcCB_Start(n);
        break;
    case 2:
        NpcCB_StepWhileAlive(n);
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
    Npc_StepReduced(n);
    Npc_PlayQueuedTransitionMessage(n);
    send_periodic_actions_to_others(n);
    actor_command_post_update_original_noop(n);
}

/* NpcCB_Reset: CB is the NPC model number 0xCB here, not callback.
   State 0 of NpcCB_Update (it resets the character): clears its scene steps, actions and way (back to 0, standing) and
   moves it on to state 1 (start); unless it is held (status bit 0x80000: a scripted action running) it is also shown.
   Runs once, on the frame the character is placed.
   Name: from a fan's label list. */
void NpcCB_Reset(Npc *n) {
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

/* NpcCB_Start: CB is the NPC model number 0xCB here, not callback.
   State 1 of NpcCB_Update (NPC model 0xCB): moves it on to state 2, shows the
   character and steps its conversation turn. */
void NpcCB_Start(Npc *n) {
    n->state = 2;
    n->visible = 1; /* drawn */
    Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + CHR(0x10A4)));
}

/* NpcCB_RestorePose: CB is the NPC model number 0xCB here, not callback.
   State 5 of NpcCB_Update (NPC model 0xCB): puts the character back in its saved
   pose (Npc_StepRestoreSavedPose). */
void NpcCB_RestorePose(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* NpcCB_WalkRoute: CB is the NPC model number 0xCB here, not callback.
   State 6 of NpcCB_Update (NPC model 0xCB): walks the character along its route
   to the next room (Npc_WalkRouteToNextRoom). */
void NpcCB_WalkRoute(Npc *n) {
    Npc_WalkRouteToNextRoom(n);
}

/* State 3 of NpcCB_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle). */
void NpcCB_WaitForLife(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* State 7 of NpcCB_Update: steps the character's turn in a conversation (Npc_StepConversationTurn). */
void NpcCB_ConversationTurn(Npc *n) {
    Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + CHR(0x10A4)));
}

/* State 4 of NpcCB_Update (dead): does nothing. */
void NpcCB_Dead(Npc *n) {
}

/* Every frame while an NPC model 0xCB character lives (NpcCB_StepWhileAlive calls it): runs its scene,
   only in Decisions, Decisions (scenario 41, which is 0x29 in hex: the "29" in the name).
   Name: from a fan's label list. */
void Npc_StepRoomScriptInScenario29(Thing *t) {
    switch (gOptions.scenario) {
    case SCENARIO_DECISIONS_DECISIONS:
        Npc_RunScenario29Job(t);
        break;
    }
}

/* The Decisions, Decisions scene of an NPC model 0xCB character, every frame ("29" in the name is scenario 41 in hex).
   In room 0x50 (room 80) it runs the step for its phase: 0 stand, then move on; 1 walk to a set place; 2 turn, then go
   to room 0x4C. In room 0x4C (room 76) it is written to play scripted motion 0x64D (way 8) and start it again each time
   it ends, but see the bug below.
   @bug: in room 0x4C its phase 0 adds one to the wrong counter (byte 0xFD1, not the phase it tests at 0x1150), so it
   never reaches phase 1 and starts the motion afresh every frame.
   Name: from a fan's label list. */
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
            v->scriptRequest = 0x64D;
            v->unk1155 = 1;
            v->scriptKind = 1;
            v->way = 0xFF;
            if (!(v->flags & 0x80000)) {
                if (v->way != 8) {
                    t->act[0] = 0;
                    t->act[1] = 0;
                    t->act[2] = 0;
                    t->act[3] = 0;
                    v->wayStep = 0;
                }
                v->way = 8;
                t->visible = 1; /* drawn */
            }
            v->step++;
            break;
        case 1:
            if (v->scriptKind == 0) {
                v->scriptRequest = 0x64D;
                v->unk1155 = 1;
                v->scriptKind = 1;
                v->way = 0xFF;
                if (!(v->flags & 0x80000)) {
                    if (v->way != 8) {
                        t->act[0] = 0;
                        t->act[1] = 0;
                        t->act[2] = 0;
                        t->act[3] = 0;
                        v->wayStep = 0;
                    }
                    v->way = 8;
                    t->visible = 1; /* drawn */
                }
            }
            break;
        case 2:
            break;
        }
    }
}
