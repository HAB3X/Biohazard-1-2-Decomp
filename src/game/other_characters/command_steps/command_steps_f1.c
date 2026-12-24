/* FILE 1 ONLY | game > other characters > command steps > command_steps_f1.c */
/* Steps of the commands of computer-run characters. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"
#include "job.h"
#include "ver.h"
#include "npc_script_f1.h"
#include "prompt_wait_step.h"
#include "engine_sound_decls.h"
#include "other_characters_command_steps_decls.h"
#include "game_player_commands_decls.h"

void Npc26_Start(Npc *n);
void func_00692210(Npc *n);
void func_00692220(Npc *n);
void func_00692230(Npc *n);
void Npc0C_ConversationTurn(Npc *n);
void func_00692250(Npc *n);
void func_00692ED0(Npc *n);
void func_00692EE0(Npc *n);
void func_00692EF0(Npc *n);
void Npc26_ConversationTurn(Npc *n);
void func_00692F10(Npc *n);
void initialize_room_route_reset(Npc *n);
void Npc_SetCommandStep2(Npc *n);
s32 Player_StepReduced(Npc *n);
void send_periodic_actions_to_others(Npc *n);
void actor_command_post_update_original_noop(Npc *n);

/* The NPC cycle record at 0x10A4 of an NPC (game/other_characters/scripted_jobs/scripted_jobs.c). */
typedef struct NpcCycle NpcCycle;
void Npc_StepRestoreSavedPose(Npc *n);
void Npc_WaitForLifeToSettle(Npc *n);
void Npc_StepConversationTurn(Npc *n, NpcCycle *c);
void Npc_SendActionToOthers(Npc *n, u8 kind);
void advance_demo_room_script_phase(Npc *n);


/* The update of NPC model 0x0C (the NPC pool sets it by model): runs the handler for the NPC's current
   command state, then its common updates.
   File 1 only. */
void Npc0C_Update(Npc *n) {
    switch (n->state) {
    case 0:
        initialize_room_route_reset(n);
        break;
    case 1:
        Npc_SetCommandStep2(n);
        break;
    case 2:
        classify_command_admission_or_tick_room8(n);
        break;
    case 3:
        func_00692230(n);
        break;
    case 5:
        func_00692210(n);
        break;
    case 6:
        func_00692220(n);
        break;
    case 7:
        Npc0C_ConversationTurn(n);
        break;
    case 4:
        func_00692250(n);
        break;
    }
    Player_StepReduced(n);
    Npc_PlayQueuedTransitionMessage(n);
    send_periodic_actions_to_others(n);
    actor_command_post_update_original_noop(n);
}

/* Clears the NPC's way and step bytes, puts it in action 0 and state 1 and, unless flag 0x80000 is set, shows it.
   File 1 only. */
void initialize_room_route_reset(Npc *n) {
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

/* Sets the NPC's command state to 2 and shows it.
   File 1 only. */
void Npc_SetCommandStep2(Npc *n) {
    n->state = 2;
    n->visible = 1; /* drawn */
}

/* Calls Npc_StepRestoreSavedPose with its arguments.
   File 1 only. */
void func_00692210(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* Calls Npc_WalkRouteToNextRoom with its arguments.
   File 1 only. */
void func_00692220(Npc *n) {
    Npc_WalkRouteToNextRoom(n);
}

/* Calls Npc_WaitForLifeToSettle with its arguments.
   File 1 only. */
void func_00692230(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* Steps the NPC's conversation turn (Npc_StepConversationTurn).
   File 1 only. */
void Npc0C_ConversationTurn(Npc *n) {
    Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty)
   File 1 only. */
void func_00692250(Npc *n) {
}

/* Moves a demo room script to its next phase and clears its sub-phase state.
   File 1 only. */
void advance_demo_room_script_phase(Npc *n) {
    n->scriptStep[0] = 0;
    n->phase++;
    n->scriptStep[2] = 0;
    n->scriptStep[3] = 0;
}

/* Starts way 6 and forces room camera 7, then waits for a sound bank and moves the demo script on.
   File 1 only. */
void start_motion_six_then_wait_fcc(Npc *n) {

    switch (n->scriptStep[2]) {
    case 0:
        if (!(n->status & 0x80000)) {
            if (n->way != 6) {
                n->act[0] = 0;
                n->act[1] = 0;
                n->act[2] = 0;
                n->act[3] = 0;
                n->wayStep[0] = 0;
            }
            n->way = 6;
            n->visible = 1; /* drawn */
        }
        n->scriptStep[2]++;
        n->unkFCC = 1;
        n->visible = 1; /* drawn */
        Camera_ForceRoomCamera(7, 0xFFFF);
    case 1:
        if (n->scriptKind == 0 && query_sound_bank_request_state(0xC) >= 0) {
            Npc_SendActionToOthers(n, 1);
            advance_demo_room_script_phase(n);
        }
        break;
    }
}

/* Starts an NPC motion way unless held (bit 19 of status), resetting action steps on change. */
#define DEMO_SET_WAY(n, w)                  \
    if (!((n)->status & 0x80000)) {         \
        if ((n)->way != (w)) {              \
            (n)->act[0] = 0;                \
            (n)->act[1] = 0;                \
            (n)->act[2] = 0;                \
            (n)->act[3] = 0;                \
            (n)->wayStep[0] = 0;            \
        }                                   \
        (n)->way = (w);                     \
        (n)->visible = 1;                   \
    }

/* Plays room 8 demo phase 2 gestures, timed SPK speech lines and forced room cameras, then advances the demo phase.
   File 1 only. */
void Npc_StepRoom8DemoTalk(Npc *n) {
    s32 life;

    switch (n->scriptStep[2]) {
    case 0:
        n->scriptRequest = 0x64A;
        n->demoQueued = 1;
        n->scriptKind = 1;
        n->way = 0xFF;
        DEMO_SET_WAY(n, 8);
        n->demoTimer = 0;
        n->demoStep = 0;
        n->demoCount = 0;
        n->scriptStep[2]++;
        /* fall through */
    case 1:
        if (n->scriptKind == 0) {
            n->demoCount++;
            if (n->demoCount > 2) {
                n->scriptStep[2] = 2;
            } else {
                n->rot[1] = 0x271C;
                n->scriptRequest = 0x64C;
                n->demoQueued = 1;
                n->scriptKind = 1;
                n->way = 0xFF;
                DEMO_SET_WAY(n, 8);
            }
        }
        break;
    case 2:
        n->scriptStep[2]++;
        n->scriptRequest = 0x64B;
        n->demoQueued = 1;
        n->scriptKind = 1;
        n->way = 0xFF;
        DEMO_SET_WAY(n, 8);
        break;
    case 3:
        if (n->scriptKind == 0) {
            Npc_SendActionToOthers(n, 1);
            advance_demo_room_script_phase(n);
            return;
        }
        break;
    }
    if (n->scriptStep[3] == 0) {
        if (n->demoTimer == gRoom8DemoLineFrames[n->demoStep]) {
            if (n->demoTimer == 0x12) {
                request_sound_default_params(0xC, 0, 0);
                life = 0xCD;
            } else if (n->demoTimer == 0xE2) {
                life = 0xB3;
            } else {
                life = 0x59;
            }
            if (gRoom8DemoSpkIds[n->demoStep] >= 0) {
                TimedText_ShowMode0(gRoom8DemoSpkIds[n->demoStep], (s16)life);
            }
            Camera_ForceRoomCamera(gRoom8DemoCameraIds[n->demoStep],
                0xFFFF);
            n->demoStep++;
            if (n->demoStep > 5) {
                n->scriptStep[3] = 1;
            }
        }
        n->demoTimer++;
    }
}

/* Turns and walks the room 8 demo NPC out, sets event flag 3, and saves its record in room 11.
   File 1 only. */
void Npc_StepRoom8DemoExit(Npc *n) {
    Vec3 exitPos = gRoom8DemoExitPos;
    SavedRec *rec = &gNpcRecords[n->slot];

    switch (n->scriptStep[2]) {
    case 0:
        n->rot[1] += 0x58E4;
        DEMO_SET_WAY(n, 3);
        n->scriptStep[2]++;
        n->scriptKind = 1;
        n->walkHeading = 0x8000;
        RoomCamera_ReleaseForced();
        EvFlag_Set(3);
        /* fall through */
    case 1:
        if (!(gPlayers[gGamePlayerNo[0]].status & 0x10000)) {
            if (n->scriptKind == 0) {
                n->scriptStep[2]++;
                n->visible = 0; /* not drawn */
            }
            break;
        }
        /* fall through */
    case 2:
        *(Vec3 *)n->pos = exitPos;
        n->scriptStep[2]++;
        rec->pos = *(Vec3 *)n->pos;
        rec->yaw = n->rot[1];
        rec->room = 11;
        rec->phase = 0;
        n->demoTimer = 60;
        break;
    case 3:
        if (--n->demoTimer < 0) {
            n->scriptStep[2]++;
        }
        break;
    case 4:
        break;
    }
}

/* Walks the room 11 NPC back and forth across three patrol points, pausing 90 frames at flagged stops.
   File 1 only. */
void Npc_StepRoom11Patrol(Npc *n) {
    switch (n->scriptStep[2]) {
    case 0:
        n->demoTimer = 0;
        DEMO_SET_WAY(n, 0);
        n->scriptStep[2]++;
        /* fall through */
    case 1:
        n->scriptGoal[0] = gRoom11PatrolPoints[n->demoTimer][0];
        n->scriptGoal[1] = gRoom11PatrolPoints[n->demoTimer][1];
        n->scriptGoal[2] = gRoom11PatrolPoints[n->demoTimer][2];
        n->scriptStep[2]++;
        break;
    case 2:
        Npc_WalkTo(n, n->scriptGoal);
        DEMO_SET_WAY(n, 1);
        if (30.0f > Char_GetDistance((Character *)n, n->scriptGoal)) {
            if (gRoom11PatrolStops[n->demoTimer] != 0) {
                n->demoStep = 90;
                n->scriptStep[2]++;
                n->walkHeading = gRoom11PatrolHeadings[n->demoTimer];
                n->scriptKind = 1;
                DEMO_SET_WAY(n, 0xD);
            } else {
                if (n->demoCount == 0) {
                    n->demoTimer++;
                    if (n->demoTimer > 2) {
                        n->demoCount ^= 1;
                    }
                } else {
                    n->demoTimer--;
                    if (n->demoTimer < 0) {
                        n->demoCount ^= 1;
                    }
                }
                n->scriptStep[2] = 1;
            }
        }
        break;
    case 3:
        if (n->scriptKind == 0) {
            n->scriptStep[2]++;
            DEMO_SET_WAY(n, 0);
        }
        break;
    case 4:
        if (--n->demoStep < 0) {
            if (n->demoCount == 0) {
                n->demoTimer++;
                if (n->demoTimer > 2) {
                    n->demoTimer = 2;
                    n->demoCount ^= 1;
                }
            } else {
                n->demoTimer--;
                if (n->demoTimer < 0) {
                    n->demoTimer = 0;
                    n->demoCount ^= 1;
                }
            }
            n->scriptStep[2] = 1;
        }
        break;
    }
}

/* The update of NPC models 0x26, 0x79, 0x7C and 0x84 (the NPC pool sets it by model): runs the handler for the
   NPC's current command state, then its common updates.
   File 1 only. */
void Npc26_Update(Npc *n) {
    switch (n->state) {
    case 0:
        reset_steps_and_set_action_one(n);
        break;
    case 1:
        Npc26_Start(n);
        break;
    case 2:
        gate_actor_6c_command_adapter(n);
        break;
    case 3:
        func_00692EF0(n);
        break;
    case 5:
        func_00692ED0(n);
        break;
    case 6:
        func_00692EE0(n);
        break;
    case 7:
        Npc26_ConversationTurn(n);
        break;
    case 4:
        func_00692F10(n);
        break;
    }
    Player_StepReduced(n);
    Npc_PlayQueuedTransitionMessage(n);
    send_periodic_actions_to_others(n);
    actor_command_post_update_original_noop(n);
}

/* Sets the NPC's command state to 2, shows it and steps its conversation turn (Npc_StepConversationTurn).
   File 1 only. */
void Npc26_Start(Npc *n) {
    n->state = 2;
    n->visible = 1; /* drawn */
    Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* Calls Npc_StepRestoreSavedPose with its arguments.
   File 1 only. */
void func_00692ED0(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* Calls Npc_WalkRouteToNextRoom with its arguments.
   File 1 only. */
void func_00692EE0(Npc *n) {
    Npc_WalkRouteToNextRoom(n);
}

/* Calls Npc_WaitForLifeToSettle with its arguments.
   File 1 only. */
void func_00692EF0(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* Steps the NPC's conversation turn (Npc_StepConversationTurn).
   File 1 only. */
void Npc26_ConversationTurn(Npc *n) {
    Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty)
   File 1 only. */
void func_00692F10(Npc *n) {
}

/* For a few scenarios, starts the actor's command phase.
   File 1 only. */
void admit_actor_6c_command_sequence(Npc *n) {
    switch (*(u16 *)0x3065AA) {
    case 1:
        initialize_actor_6c_command_phase(n);
        break;
    case 2:
        initialize_actor_6c_command_phase(n);
        break;
    case 28:
        initialize_actor_6c_command_phase(n);
        break;
    case 35:
        if (n->npcModel == 0x84 || n->npcModel == 0x26) {
            initialize_actor_6c_command_phase(n);
        }
        break;
    }
}
