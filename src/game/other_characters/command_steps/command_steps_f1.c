/* FILE 1 ONLY | game > other characters > command steps > command_steps_f1.c */
/* File 1: the updates of two kinds of computer-run character (NPC models 0x0C and 0x26; which people they are is not
   known yet), their states, and the scenes their scripted steps play in room 8 and room 11. Words used here (state,
   way, request, held) are explained in command_steps.c.
   Games: File 1 only.
   Versions: Japanese. */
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


/* Runs every frame for a computer-run character of NPC model 0x0C (12; which person it is is not known yet; the NPC
   code gives it this update by its model when the scenario places it): runs the step for its state, then the updates
   every such character gets. Its states: 0 reset, 1 start, 2 its room's scene while it lives, 3 hurt (wait for its
   health to settle), 4 dead (nothing), 5 back to its saved pose, 6 walk its route to the next room, 7 a turn in a
   conversation. After the state it moves its body (Player_StepReduced), plays any message waiting for it, sends its
   actions to the other players online, and runs an empty step the original keeps.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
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

/* State 0 of Npc0C_Update: clears the character's scene steps, actions and way (back to 0, standing) and moves it on to
   state 1 (start); unless it is held (status bit 0x80000) it is also shown. The second clearing inside that test does
   nothing new, since the way is already 0. Runs once, on the frame the character is placed.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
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

/* State 1 of Npc0C_Update: goes to state 2 (its scripted steps) and shows the character.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Npc_SetCommandStep2(Npc *n) {
    n->state = 2;
    n->visible = 1; /* drawn */
}

/* State 5 of Npc0C_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose).
   Games: File 1 only.
   Versions: Japanese. */
void func_00692210(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* State 6 of Npc0C_Update: walks the character's route to the next room (Npc_WalkRouteToNextRoom).
   Games: File 1 only.
   Versions: Japanese. */
void func_00692220(Npc *n) {
    Npc_WalkRouteToNextRoom(n);
}

/* State 3 of Npc0C_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle).
   Games: File 1 only.
   Versions: Japanese. */
void func_00692230(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* State 7 of Npc0C_Update: steps the character's turn in a conversation (Npc_StepConversationTurn).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc0C_ConversationTurn(Npc *n) {
    Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + CHR(0x10A4)));
}

/* State 4 of Npc0C_Update (dead): does nothing.
   Games: File 1 only.
   Versions: Japanese. */
void func_00692250(Npc *n) {
}

/* Moves a character's scripted scene on to its next phase and clears the phase's steps. The room 8 scene steps call
   it when each part ends.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void advance_demo_room_script_phase(Npc *n) {
    n->scriptStep[0] = 0;
    n->phase++;
    n->scriptStep[2] = 0;
    n->scriptStep[3] = 0;
}

/* Phase 1 of the room 8 scene: the character starts way 6 (using a zone of the room), is shown, and the room is seen
   from camera 7. It marks that a scripted move is under way (byte 0xFCC, scriptKind, set to 1; the way sets it back to
   0 when it is done). Once the move is done and the scene's sounds (sound list 0xC) have loaded, it tells the other
   players and moves on to phase 2.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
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

/* Sets the character's way w (how it moves) unless it is held (status bit 0x80000); a new way starts its actions
   again. */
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

/* Phase 2 of the room 8 scene, every frame: the character plays scripted motions while six lines of speech show. It
   plays motion 0x64A once, then motion 0x64C twice, turned to 0x271C (55 degrees; 0x10000 is a full turn) before each,
   then motion 0x64B, waiting for each to end (what each looks like is not known yet); then it tells the other players
   and moves on. Meanwhile a frame count steps through the six lines: at each line's frame (gRoom8DemoLineFrames) it
   shows the line's text (gRoom8DemoSpkIds) and shows the room from the line's camera (gRoom8DemoCameraIds). The first
   line (frame 18) also plays the scene's sounds (sound list 0xC) and shows for 205 frames (about 7 seconds), the one at
   frame 226 for 179 (6 seconds), the others for 89 (3 seconds).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc_StepRoom8DemoTalk(Npc *n) {
    s32 life;

    switch (n->scriptStep[2]) {
    /* Step 0: start motion 0x64A and the line count. */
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
    /* Step 1: each time a motion ends, play the next: motion 0x64C, until it has played three motions in all. */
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
    /* Step 2: motion 0x64B. */
    case 2:
        n->scriptStep[2]++;
        n->scriptRequest = 0x64B;
        n->demoQueued = 1;
        n->scriptKind = 1;
        n->way = 0xFF;
        DEMO_SET_WAY(n, 8);
        break;
    /* Step 3: when it ends, tell the others and go to the next phase. */
    case 3:
        if (n->scriptKind == 0) {
            Npc_SendActionToOthers(n, 1);
            advance_demo_room_script_phase(n);
            return;
        }
        break;
    }
    /* Meanwhile, every frame: at each line's frame, its text and its camera (six lines). */
    if (n->scriptStep[3] == 0) {
        if (n->demoTimer == gRoom8DemoLineFrames[n->demoStep]) {
#ifdef VERSION_F1_US
            /* The US discs show no timed text for the spoken lines here. */
            if (n->demoTimer == 0x12) {
                request_sound_default_params(0xC, 0, 0);
            }
#else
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
#endif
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

/* Phase 3 of the room 8 scene: the character turns 0x58E4 (125 degrees; 0x10000 is a full turn) and turns to face
   0x8000, half a turn (way 3), event flag 3 is set and the room camera is let go. Once the turn ends it is hidden; when
   our player is at a door (status bit 0x10000) it goes straight on, not waiting. It is then put at the room's exit
   place, and its saved record moves it to room 11, phase 0 (the patrol). It waits 60 frames (2 seconds) and stays in
   the last step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc_StepRoom8DemoExit(Npc *n) {
    Vec3 exitPos = gRoom8DemoExitPos;
    SavedRec *rec = &gNpcRecords[n->slot];

    switch (n->scriptStep[2]) {
    /* Step 0: turn, set event flag 3, let the camera go. */
    case 0:
        n->rot[1] += 0x58E4;
        DEMO_SET_WAY(n, 3);
        n->scriptStep[2]++;
        n->scriptKind = 1;
        n->walkHeading = 0x8000;
        RoomCamera_ReleaseForced();
        EvFlag_Set(3);
        /* fall through */
    /* Step 1: when the turn ends, hide the character; when our player is at a door (status bit 0x10000), go straight
       on. */
    case 1:
        if (!(gPlayers[gGamePlayerNo[0]].status & 0x10000)) {
            if (n->scriptKind == 0) {
                n->scriptStep[2]++;
                n->visible = 0; /* not drawn */
            }
            break;
        }
        /* fall through */
    /* Step 2: move it to the exit point; its saved record now places it in room 11. */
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

/* The room 11 scene, every frame: the character walks back and forth along three points (gRoom11PatrolPoints). Within
   30 game units of a point it aims for the next. At a point marked as a stop (gRoom11PatrolStops) it turns to that
   point's facing (way 0xD), waits for the turn to end and then 90 frames (3 seconds) before it walks on. At the end of
   the line it turns back; on a point that is not a stop the count may run one past either end before it turns back.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc_StepRoom11Patrol(Npc *n) {
    switch (n->scriptStep[2]) {
    case 0:
        n->demoTimer = 0;
        DEMO_SET_WAY(n, 0);
        n->scriptStep[2]++;
        /* fall through */
    /* Step 1: aim for the next point. */
    case 1:
        n->scriptGoal[0] = gRoom11PatrolPoints[n->demoTimer][0];
        n->scriptGoal[1] = gRoom11PatrolPoints[n->demoTimer][1];
        n->scriptGoal[2] = gRoom11PatrolPoints[n->demoTimer][2];
        n->scriptStep[2]++;
        break;
    /* Step 2: walk; near the point, stop there (a stop) or pick the next point, turning back at either end. */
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
    /* Step 3: wait for the stop's motion to end. */
    case 3:
        if (n->scriptKind == 0) {
            n->scriptStep[2]++;
            DEMO_SET_WAY(n, 0);
        }
        break;
    /* Step 4: wait 90 frames, then on to the next point. */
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

/* Runs every frame for a computer-run character of NPC model 0x26, 0x79, 0x7C or 0x84 (38, 121, 124 or 132; which
   people they are is not known yet; the NPC code gives it this update by its model): the same states and updates as
   Npc0C_Update (0 reset, 1 start, 2 its scene while it lives, 3 hurt, 4 dead, 5 back to its saved pose, 6 walk its
   route to the next room, 7 a turn in a conversation), with its own scene in state 2. After the state it moves its body
   (Player_StepReduced), plays any message waiting for it, sends its actions to the other players online, and runs an
   empty step the original keeps.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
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

/* State 1 of Npc26_Update: goes to state 2, shows the character and steps its conversation turn.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc26_Start(Npc *n) {
    n->state = 2;
    n->visible = 1; /* drawn */
    Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + CHR(0x10A4)));
}

/* State 5 of Npc26_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose).
   Games: File 1 only.
   Versions: Japanese. */
void func_00692ED0(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* State 6 of Npc26_Update: walks the character's route to the next room (Npc_WalkRouteToNextRoom).
   Games: File 1 only.
   Versions: Japanese. */
void func_00692EE0(Npc *n) {
    Npc_WalkRouteToNextRoom(n);
}

/* State 3 of Npc26_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle).
   Games: File 1 only.
   Versions: Japanese. */
void func_00692EF0(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* State 7 of Npc26_Update: steps the character's turn in a conversation (Npc_StepConversationTurn).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc26_ConversationTurn(Npc *n) {
    Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + CHR(0x10A4)));
}

/* State 4 of Npc26_Update (dead): does nothing.
   Games: File 1 only.
   Versions: Japanese. */
void func_00692F10(Npc *n) {
}

/* Starts the scene of a model-0x26 kind of character (initialize_actor_6c_command_phase) in the scenarios that have it:
   Outbreak (1), Hellfire (2) and The Hive (28), and in Below Freezing Point (35) only for NPC models 0x84 and 0x26. It
   reads the scenario's number straight from its memory place 0x3065AA (gOptionsScenario). Every frame from
   gate_actor_6c_command_adapter while the character lives.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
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
