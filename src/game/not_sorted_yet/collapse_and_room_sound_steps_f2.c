/* FILE 2 ONLY | game > not sorted yet > collapse_and_room_sound_steps_f2.c */
/* File 2's start of a character with no health left (two identical copies), two room task steps that play a sound,
   and two small enemy and job steps. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "thing.h"
#include "effect.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_type30.h"
#include "enemy_update.h"
#include "gamedecl.h"
#include "hurt_terminal_step.h"
#include "vu0.h"
#include "game_effects_pool_decls.h"
#include "game_types.h"
#include "tentacle_tip.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "collapse_and_room_sound_steps_f2_decls.h"
#include "enums/actor_type.h"

void request_class0_actor_sound(DrawObjFull *o, s32 a);

/* The action, position and heading the actor saved, as thing.h names them for File 1 (0x18 lower there). */

extern void (*jtbl_007502E0[])(Thing *t);
void Actor_QueueReaction(Thing *t, s32 code);

/* Starts a character that has no health left: sets its flags, stops its motion, announces that it left the room and
   plays its death sound for the machine that runs it. Identical to Char_StartCollapseB.
   File 2 only. */
void Char_StartCollapseA(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->status |= 0x140;
        o->startingMotion = 1; /* 1 while a special animation is being started */
        o->hp = 0; /* no health left */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (o->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(o->kind); /* tell the other players' machines it has left its room */
        }
        if (is_locally_controlled_actor(o) == 1) {
            gGame.ownCharOut = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* Starts a character that has no health left: sets its flags, stops its motion, announces that it left the room and
   plays its death sound for the machine that runs it. Identical to Char_StartCollapseA.
   File 2 only. */
void Char_StartCollapseB(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->status |= 0x140;
        o->startingMotion = 1; /* 1 while a special animation is being started */
        o->hp = 0; /* no health left */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (o->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(o->kind); /* tell the other players' machines it has left its room */
        }
        if (is_locally_controlled_actor(o) == 1) {
            gGame.ownCharOut = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* A task step that plays a scenario sound when the room's variant is 6, then ends the task.
   File 2 only. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: a one-case switch gives the
   original's branch over the call (an if compiles to other branches).
   Games: File 2 only.
   Versions: Japanese. */
void Task_StartRoomSoundA(void *task) {
    switch (gOptionsRoom[0]) {
    case 6:
        func_005AAE20(D_0074ED10);
        break;
    }
    Task_Free(task);
}

/* A task step that plays a scenario sound when the room's variant is 0xE, then ends the task.
   File 2 only. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the same one-case switch.
   Games: File 2 only.
   Versions: Japanese. */
void Task_StartRoomSoundB(void *task) {
    switch (gOptionsRoom[0]) {
    case 0xE:
        func_005AAE20(D_0074FF10);
        break;
    }
    Task_Free(task);
}

/* Runs one frame of this enemy: sets its movement and enemy flags, makes it unhittable and runs the handler for its
   action.
   File 2 only. */
void Enemy_RunFrameUnhittable(Thing *t) {
    t->moveFlags = 0x17;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x309;
    jtbl_007502E0[t->act[0]](t);
}

/* A job step: resets the actor to type 3 and asks the other actor to wait for an interaction (reaction 5).
   File 2 only. */
void Job_ResetAndAskOtherToWait(Thing *t, Thing *other) {
    t->unk4 = 1;
    t->unk5 = 0;
    t->index = 0;
    t->kind = 3;
    Actor_QueueReaction(other, 5);
}

