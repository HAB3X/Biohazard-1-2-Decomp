/* BOTH GAMES | game > player > commands > commands.c */
/* Starting, refusing and cancelling a character's actions. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "thing.h"
#include "options.h"
#include "room.h"
#include "talkcond.h"
#include "vu0.h"
#include "shot.h"
#include "gamedecl.h"
#include "batch_gameplay_step.h"
#include "actor_step.h"
#include "enemy_update.h"
#include "gamma_hunter_f1.h"
#include "game_player_movement_decls.h"
#include "game_player_decls.h"
#include "engine_sound_decls.h"
#include "game_player_commands_decls.h"
#include "commands_decls.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"

s32 Npc_GetLifeStatus(void *n);
void Npc_StepConversationTurn(void *n, void *b);

typedef struct {
    s16 v[4];
} Rot4;

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Runs an NPC's conversation turn while it lives; when it is dying or dead, notes that (state 3 or 4) and tells the
   others.
   File 1 only. */
void Npc_UpdateTalkAndLife(Npc *o) {
    s32 r = Npc_GetLifeStatus(o);

    if (r == 0) {
        if (!(o->status & 0x80000)) {
            if (o->way != 0) {
                o->act[0] = 0;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                o->wayStep[0] = 0;
            }
            o->way = 0;
            o->visible = 1; /* drawn */
        }
        Npc_StepConversationTurn(o, (u8 *)o + 0x10A4);
        return;
    }
    if (r == 1) {
        o->state = 3;
    } else {
        o->state = 4;
        o->hp = 0; /* no health left */
        queue_actor_message_with_zero_payload(o->slot);
    }
    Npc_SendActionToOthers(o, 0);
}

/* Waits for an NPC's life to settle: alive, it is shown again and goes to state 2 with its way dropped; dead, it goes
   to state 4. Online, the player who owns the NPC tells the others.
   Both games. */
void Npc_WaitForLifeToSettle(Npc *o) {
    s32 r;

    /* Written this way so it rebuilds the original exactly; the game plays the same. match: integer-address read of
       the step byte, so the later accesses don't share its address register */
    switch (*(s8 *)((s32)o + VER(0x1140, 0x1158))) {
    case 0:
        if (is_session_submode_1_or_2() == 1 && Room_ActorIsOurs(1, o->slot)) {
            Npc_SendActionToOthers(o, 1);
        }
        FIELD(o, s8, VER(0x1140, 0x1158)) += 1;
        break;
    case 1:
        r = Npc_GetLifeStatus(o);
        if (r == 0) {
            FIELD(o, u8, VER(0x1140, 0x1158)) = 0;
            o->state = 2;
            if (!(o->status & VER(0x80000, 0x8000000))) {
                if (o->way != 0) {
                    o->act[0] = 0;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    o->wayStep[0] = 0;
                }
                o->way = 0;
                o->visible = 1; /* drawn */
            }
            if (is_session_submode_1_or_2() == 1 && Room_ActorIsOurs(1, o->slot)) {
                Npc_SendActionToOthers(o, 1);
            }
        } else if (r == 2) {
            FIELD(o, u8, VER(0x1140, 0x1158)) = 0;
            o->state = 4;
            queue_actor_message_with_zero_payload(o->slot);
            Npc_SendActionToOthers(o, 6);
        }
        break;
    }
}

/* Starts action 1 at step sel, or at 0x71 or 0x72 for pending interaction 0xD or 0xE, and tells the others.
   Both games. */
void Npc_StartAction1AtSelectedStep(DrawObjFull *o, u8 sel) {
    switch (o->reaction) {
    case 0xD:
        sel = 0x71;
        break;
    case 0xE:
        sel = 0x72;
        break;
    }
    o->act[0] = 1;
    o->act[1] = sel;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Puts the actor in action 1 with substate 0x8C when it was in one of 0x88 to 0x8B and substate 0x8D otherwise,
   and saves its start state.
   Both games. */
void set_actor_secondary8c_or8d(DrawObjFull *o) {
    switch (o->act[1]) {
    case 0x88:
    case 0x89:
    case 0x8A:
    case 0x8B:
        o->act[0] = 1;
        o->act[1] = 0x8C;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    default:
        o->act[0] = 1;
        o->act[1] = 0x8D;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}

/* Sets up an actor whose health is gone: clears its flags and counters, puts it in action 1 and starts motion
   0x2050.
   Both games. */
void initialize_actor_zero_health_flags(DrawObjFull *o) {
    o->status &= ~VER(0xA8, 0x68);
    o->status |= VER(0x18, 8);
    o->prevCondition = 3;
    o->condition = 3;
    o->hp = 0; /* no health left */
    o->motionKind = 0; /* what others see it doing: nothing special */
    o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
    /* Back to action 1 (moving about normally), standing. */
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 1;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_StartMotion(o, 0x2050, 0.0f, 0.0f); /* the standing animation, blended in over 0 frames */
    Actor_SetTrackRestartMarks((Thing *)o); /* mark every animation layer to start over */
    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
}

/* Puts the actor back at its saved position and facing, clears its tilt and its motion vector.
   Both games. */
void restore_actor_saved_transform(Actor *t) {
    *(Vec3 *)t->pos = *(Vec3 *)((u8 *)t + 0xABC);
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    t->rot[0] = 0;
    t->rot[1] = t->standHeading;
    t->rot[2] = 0;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    FIELD(t, s16, VER(0x548, 0x544)) = FIELD(t, s16, VER(0x548, 0x544)) & -2;
    FIELD(t, s32, VER(0xB90, 0xBA8)) = 0;
    /* The animation must not move it this frame. */
    t->rootMove[0] = 0.0f;
    t->rootMove[1] = 0.0f;
    t->rootMove[2] = 0.0f;
}

/* Puts the actor in action 1, substate 0, saves its start state and publishes the change.
   Both games. */
void set_actor_action_one_secondary_0(DrawObjFull *o) {
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
}

/* Puts the actor in action 1, substate 0, sets two flags and sends its state to the other players.
   File 1 only. */
void set_actor_action_one_snapshot(DrawObjFull *o) {
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
    o->status |= 0x200000;
    o->unkBD0 = 1;
    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
}

/* Returns 0.
   File 1 only. */
s32 func_005F5520(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F5530(void) {
    return 0;
}

/* Byte 0xD10 is 5, with a footstep, in a frame where a button is pressed, else 1; button 0x20 starts action 1, step
   0x6E. Returns 1 when it did.
   File 1 only. */
s32 Player_SetButtonModeOrStartStep6E(DrawObjFull *o) {
    if (o->ctrl.pressed != 0) {
        o->startingMotion = 5;
        play_footstep_sound(o, 0);
    } else {
        o->startingMotion = 1; /* 1 while a special animation is being started */
    }
    if (o->ctrl.pressed & CTRL_CONFIRM) {
        o->act[0] = 1;
        o->act[1] = 0x6E;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F55C0(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F55D0(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F55E0(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F55F0(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F5600(void) {
    return 0;
}

/* Nothing for our player while D_0048BF7E names it. Obstacles, the action button, zones; down starts step 0xDE;
   walking, turning.
   Both games. */
s32 Player_CheckIdleActions(DrawObjFull *o) {
    if (o->type != ACTOR_TYPE_PLAYER) {
        return 0;
    }
    if (is_locally_controlled_actor(o) == 1 && D_0048BF7E[0] == o->kind + 1) {
        return 0;
    }
    if (Char_CheckNothingAfterStickFlick(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->ctrl.cur & CTRL_BACK) {
        o->act[0] = 1;
        o->act[1] = 0xDE;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckWalk(o, 2)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 2)) {
        return 1;
    }
    return 0;
}

/* Obstacles, the action button, zones, walking, pressing left or right; letting go of both starts step 0x74.
   Both games. */
s32 preempt_actor_control_chain(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckWalk(o, 2)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurnPressed(o, 2)) {
        return 1;
    }
    if (!(o->ctrl.cur & 0xC)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* A player's checks (obstacle, the action button, zones, turning); then, with up let go, a turning step or action 1,
   step 0x74. Returns 1 when an action started.
   Both games. */
s32 Player_CheckUpReleasedStep74(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 2)) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_FORWARD)) {
        if (resume_turn_step_from_held_button(o, 2)) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* Obstacles, the action button, zones; letting go of up starts a turning step or step 0x74; turning; with up held
   step 0x77 goes on at sub-step 1.
   Both games. */
s32 preempt_actor_control_chain_or_select(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_FORWARD)) {
        if (resume_turn_step_from_held_button(o, 2)) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 2)) {
        return 1;
    }
    if (o->ctrl.cur & CTRL_FORWARD) {
        o->act[0] = 1;
        o->act[1] = 0x77;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* A player's checks (obstacle, zones, turning); then, with down let go, action 1, step 0x74. Returns 1 when an
   action started.
   Both games. */
s32 Player_CheckDownReleasedStep74(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 2)) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_BACK)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* A player's checks (obstacle, zones); then, with down let go, action 1, step 0x74; after the check for turning,
   with down held, step 0x7A at sub-step 1. Returns 1 when an action started.
   Both games. */
s32 Player_CheckDownStep74Or7A(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_BACK)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 2)) {
        return 1;
    }
    if (o->ctrl.cur & CTRL_BACK) {
        o->act[0] = 1;
        o->act[1] = 0x7A;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F5CF0(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F5D00(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F5D10(void) {
    return 0;
}

/* On the first step sets the actor's metric to 10 and its timer to 30 frames (15 while gOptionsHalfRate is set); 0.
   Written this way so it rebuilds the original exactly; the game plays the same. match: a one-case switch gives the
   original's branch over the return File 1 only.
   Games: File 1 only.
   Versions: Japanese. */
s32 seed_actor_cdd_and_edge_timer(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->struggle = 10;
        o->timer3 = gOptionsHalfRate[0] ? 0xF : 0x1E;
        break;
    }
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F5D60(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F5FE0(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F6040(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F60A0(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F60B0(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F60C0(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F61B0(void) {
    return 0;
}

#ifndef VERSION_F2
/* Ticks the 0xCDD struggle counter for motion set 0x304 and routes edge buttons 8 or 4 to action 0x82 or 0x83.
   File 1 only. */
s32 Char_StepCddEdgeAction(DrawObjFull *actor) {
    CddActorView *o = (CddActorView *)actor;
    u8 prev;

    if (Char_CheckNothingAfterStickFlick(actor) != 0) {
        return 1;
    }
    if (Char_LookUpMotionVariantEntry(actor, 0x304) != 0) {
        if (o->lockDir != 0) {
            o->edgeBtns &= ~0xF;
            o->heldBtns &= ~0xF;
        }
        switch (o->act[2]) {
        case 0:
            if (o->motionKind != 0x31) {
                o->cdd = 10;
                o->timer = gOptions.halfRate ? 15 : 30;
            }
            break;
        case 1:
        case 2:
            prev = o->cdd;
            if (o->timer-- <= 0) {
                o->timer = gOptions.halfRate ? 15 : 30;
                o->cdd = 10;
            }
            if (Player_ReduceMashCount(actor) <= 0) {
                o->act[0] = 1;
                o->act[1] = 0xD6;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(actor); /* remember where it stands as this begins */
            } else if (o->cdd != prev) {
                o->timer = gOptions.halfRate ? 15 : 30;
            }
            break;
        }
    }
    if (o->edgeBtns & 8) {
        o->act[0] = 1;
        o->act[1] = 0x82;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(actor); /* remember where it stands as this begins */
        return 1;
    }
    if (o->edgeBtns & 4) {
        o->act[0] = 1;
        o->act[1] = 0x83;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(actor); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}
#endif
