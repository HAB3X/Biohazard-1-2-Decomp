/* FILE 2 ONLY | game > other characters > command steps > command_steps_f2.c */
/* File 2: the update of a computer-run character (func_006A54C0), its states and its scene; and File 2's set-up of a
   giant bee. Words used here (state, way, request, held) are explained in command_steps.c.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "actord.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "object.h"
#include "thing.h"
#include "job.h"
#include "options.h"
#include "game_player_commands_decls.h"
#include "command_steps_f2_decls.h"
#include "enums/floor_kind.h"

void Player_StepReduced(Npc *n);
void send_periodic_actions_to_others(Npc *n);
void actor_command_post_update_original_noop(Npc *n);
void reset_steps_and_set_action_one(Npc *n);
void func_006A55F0(Npc *n);
void func_006A5660(Npc *n);
void func_006A5630(Npc *n);
void func_006A5610(Npc *n);
void Npc79_WalkRoute(Npc *n);
void func_006A5640(Npc *n);
void func_006A5650(Npc *n);

/* An NPC's conversation turn (NpcCycle), at 0x10C0. */
typedef struct NpcCycle NpcCycle;
#define NPC_CYCLE(n) ((NpcCycle *)((u8 *)(n) + 0x10C0))

void Npc_StepConversationTurn(Npc *n, NpcCycle *c);
s32 Npc_GetLifeStatus(Npc *n);
void queue_actor_message_with_zero_payload(u8 slot);
void Npc_SendActionToOthers(Npc *n, u8 kind);
void admit_actor_6c_command_sequence(Npc *n);


void Npc_HoldCommandPhaseMove(Npc *n);

/* File 2: runs every frame for a computer-run character of the same kind as File 1's Npc26_Update (NPC models 0x26,
   0x79, 0x7C, 0x84 in File 1; File 2's code that hands it out by model is still in assembly, so which models get it in
   File 2 is not shown here). Its states: 0 reset, 1 start (func_006A55F0), 2 its scene while it lives (func_006A5660),
   3 hurt, 4 dead, 5 back to its saved pose, 6 walk its route to the next room, 7 a turn in a conversation
   (func_006A5640). After the state it moves its body (Player_StepReduced), plays any message waiting for it, sends its
   actions to the other players online, and runs an empty step the original keeps.
   Games: File 2 only.
   Versions: Japanese. */
void func_006A54C0(Npc *n) {
    switch (n->state) {
    case 0:
        reset_steps_and_set_action_one(n);
        break;
    case 1:
        func_006A55F0(n);
        break;
    case 2:
        func_006A5660(n);
        break;
    case 3:
        func_006A5630(n);
        break;
    case 5:
        func_006A5610(n);
        break;
    case 6:
        Npc79_WalkRoute(n);
        break;
    case 7:
        func_006A5640(n);
        break;
    case 4:
        func_006A5650(n);
        break;
    }
    Player_StepReduced(n);
    Npc_PlayQueuedTransitionMessage(n);
    send_periodic_actions_to_others(n);
    actor_command_post_update_original_noop(n);
}

/* State 1 of func_006A54C0: goes to state 2, shows the character and steps its conversation turn.
   Games: File 2 only.
   Versions: Japanese. */
void func_006A55F0(Npc *n) {
    n->state = 2;
    n->visible = 1; /* drawn */
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* State 7 of func_006A54C0: steps the character's turn in a conversation (Npc_StepConversationTurn).
   Games: File 2 only.
   Versions: Japanese. */
void func_006A5640(Npc *n) {
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* State 2 of func_006A54C0, every frame: while the character lives it runs its scene
   (admit_actor_6c_command_sequence) and its conversation turn. Hurt, it goes to state 3; dead, to state 4 with no
   health, and the other players are told.
   Games: File 2 only.
   Versions: Japanese. */
void func_006A5660(Npc *n) {
    s32 life = Npc_GetLifeStatus(n);

    if (life == 0) {
        admit_actor_6c_command_sequence(n);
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

/* File 2: every frame while the character lives, runs its scene (Npc_HoldCommandPhaseMove: a scripted motion played
   over and over) in the scenarios that have it: Outbreak (1), Hellfire (2) and The Hive (28), and in Below Freezing
   Point (35) only for NPC models 0x84 and 0x26. It reads the scenario's number straight from its memory place 0x3137BA
   (gOptionsScenario). func_006A5660 calls it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void admit_actor_6c_command_sequence(Npc *n) {
    switch (*(u16 *)0x3137BA) {
    case 1:
        Npc_HoldCommandPhaseMove(n);
        break;
    case 2:
        Npc_HoldCommandPhaseMove(n);
        break;
    case 28:
        Npc_HoldCommandPhaseMove(n);
        break;
    case 35:
        if (n->npcModel == 0x84 || n->npcModel == 0x26) {
            Npc_HoldCommandPhaseMove(n);
        }
        break;
    }
}

/* File 2: starts scripted motion 0x64D (what it looks like is not known yet): the character takes way 8 (play a
   scripted motion; its actions start again when it was on another way) unless it is held (status bit 0x08000000), and
   the motion is marked as waiting to start and under way. It also clears the two bytes after the motion number (their
   use is not known yet).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline void request_command_phase_move(Npc *n) {
    n->scriptRequest = 0x64D;
    *(s16 *)&n->unkFD6 = 0;
    n->unk114F = 1;
    n->scriptKind = 1;
    n->way = 0xFF;
    if (!(n->status & 0x8000000)) {
        if (n->way != 8) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->wayStep[0] = 0;
        }
        n->way = 8;
        n->visible = 1; /* drawn */
    }
}

/* File 2: the scene of admit_actor_6c_command_sequence, every frame while the character lives: plays scripted motion
   0x64D, starting it again each time it ends. Outside Outbreak, an NPC model 0x79 (121) character stops once event flag
   0x28 is set: it moves on to a step that does nothing, so it stands still after its last motion.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc_HoldCommandPhaseMove(Npc *n) {
    u8 phase = n->scriptStep[2];

    switch (phase) {
    case 0:
        request_command_phase_move(n);
        n->scriptStep[2]++;
        break;
    case 1:
        if (gOptionsScenario[0] != 1 && n->npcModel == 0x79 && (D_0048FFF4[0] & 0x100)) {
            n->scriptStep[2] = phase + 1;
        }
        if (n->scriptKind == 0) {
            request_command_phase_move(n);
        }
        break;
    case 2:
        break;
    }
}

/* File 2: sets up a giant bee when the room places it (the first entry of the giant bee's list of steps). It sets the
   ball the game tests the bee's hits against, which surfaces stop it (0x20FFFF), two marks so the players' and the
   partners' aim skip it, further enemy marks 0x44 (not named yet), its floor height, its first action and its timers. A
   bee marked in its data (byte unk_4 set to 1) starts in the air (action 1 step 0xD, posture 3), 400 game units above
   gGiantBeeHoverHeight, with full health. A dead one lies on the floor (or out of sight 4000 game units down when there
   is no floor). One with a sub-kind (byte 0xC2B, set when it is placed) starts hidden in that sub-kind's motion (action
   5). One placed on a wall or ceiling (posture 1 or 2) is turned to it; else it starts on the floor (posture 0) or in
   the air (posture 3). The lines marked for File 1 (#ifndef VERSION_F2) are never built here: this file is built for
   File 2 only. File 1's own copy is in enemies/giant_bee/update_f1.c.
   Name: worked out from what it does.

   How the games differ: File 1's copy also sets the highest the bee may fly: 400 game units in scenario 0 and in
   Decisions, Decisions room 0x46, 600 in its room 0x3F, else the room's own height. File 2 sets none here, and starts a
   bee whose byte unk5 is set in posture 3 (in the air).

   Games: File 2 only.
   Versions: Japanese. */
void GiantBee_Init(Thing *t) {
    BeeTail *bee = (BeeTail *)t;
    Vec3 drop;
    Vec3 zero = { 0.0f };
    u8 floorKind;
    s32 sub;

    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1; /* drawn */
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->knockDown = 0;
    t->noFloor = 0;
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->shadowDef = NULL;
    t->hitShape = D_0023B090[1];
    t->postureQuat = *D_006F4C98[0]->src;
    *(ThingVec4 *)t->sphere = t->postureQuat;
    t->enemyFlags |= 0x44;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    bee->unkCE8 = 0;
    bee->unkCFC = 0;
#ifndef VERSION_F2
    /* File 2 sets no ceiling here */
    if (gOptionsScenario[0] == 0) {
        bee->upperHeight = 400.0f;
    } else if (gOptionsScenario[0] == 0x29 && gOptionsScenario[1] == 0x46) {
        bee->upperHeight = 400.0f;
    } else if (gOptionsScenario[0] == 0x29 && gOptionsScenario[1] == 0x3F) {
        bee->upperHeight = 600.0f;
    } else {
        bee->upperHeight = D_0047092C[0];
    }
#endif
    Char_FindFloor(&t->actor, t->pos, 0xFF);
    if (t->floorKind == 1) {
        t->floorY = Coll_GetFloorHeight(t->pos, &floorKind, 1);
    }
    bee->lowerHeight = t->floorY;
    t->lookBone = 0x18;
    t->unk551 = 0x1D;
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
    bee->unkD5A = 1;
    t->posture = gEnemySets[t->set].posture;
#ifdef VERSION_F2
    if (t->unk5 != 0) { /* File 2 starts a bee of this sub-type in posture 3 */
        t->posture = 3;
    }
#endif
    if (t->unk_4 == 1) {
        t->act[0] = 1;
        t->act[1] = 0xD;
        t->act[2] = 0;
        t->act[3] = 0;
        t->posture = 3;
        t->hp = gEnemySets[t->set].hp = t->maxHp;
        t->pos[1] = 400.0f + gGiantBeeHoverHeight[0];
    } else if (t->hp <= 0) {
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 5;
        t->act[3] = 0;
        drop.x = 0.0f;
        drop.y = -1000.0f;
        drop.z = 0.0f;
        Vec3_Add(&drop.x, &drop.x, t->pos);
        if (t->floorKind != FLOOR_KIND_NONE) {
            t->pos[1] = t->floorY;
        } else {
            t->pos[1] = -4000.0f;
        }
    } else if ((sub = t->unkC2B) != 0) {
        /* match: (kept this way to rebuild the original exactly) testing the sub-kind first and then using it as one
           byte gives the original's order of instructions. */
        GiantBee_PlayMotion(t, D_0023BFA0[(u8)sub], 0.0f);
        t->act[0] = 5;
        t->act[1] = t->unkC2B;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0; /* not drawn */
        return;
    } else {
        if (t->posture == 1 || t->posture == 2) {
            if (GiantBee_FindWall(&t->actor, &bee->refVec.x, &bee->contact.x) != 0) {
                Quat_AlignToAxis(bee->alignQuat, &bee->refVec.x, (s8)t->posture);
                if (t->posture == 1) {
                    Vec3_Add(t->pos, &bee->contact.x, &bee->refVec.x);
                    t->rot[1] = Geom_HeadingTo(&bee->refVec.x, &zero.x);
                }
                t->act[0] = 1;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                t->noFloor = 1; /* it is not put on the floor */
                GiantBee_PlayMotion(t, 0, 0.0f);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            } else {
                t->posture = 0;
            }
        } else {
            bee->refVec.x = 0.0f;
            bee->refVec.y = 1.0f;
            bee->refVec.z = 0.0f;
        }
        if (t->posture == 0) {
            t->act[0] = 1;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            GiantBee_PlayMotion(t, 0, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        } else if (t->posture == 3) {
            t->act[0] = 1;
            t->act[1] = 0xB;
            t->act[2] = 0;
            t->act[3] = 0;
            t->noFloor = 1; /* it is not put on the floor */
            GiantBee_PlayMotion(t, 2, 48.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
    }
    GiantBee_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}
