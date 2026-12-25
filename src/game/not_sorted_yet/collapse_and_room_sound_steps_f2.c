/* FILE 2 ONLY | game > not sorted yet > collapse_and_room_sound_steps_f2.c */
/* File 2's step for a character with no health left (two identical copies), the room tasks of End of the Road and
   Desperate Times that start the room's sounds, an enemy update that nothing can hit, and a job step.
   Games: File 2 only.
   Versions: Japanese. */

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

extern void (*jtbl_007502E0[])(Thing *t);
void Actor_QueueReaction(Thing *t, s32 code);

/* A character step for a character whose health has run out: on its first frame it sets health to 0, shows the dying
   state (0xA0) to the other players, tells them a player has left its room, and on the machine that runs the
   character marks our character out (gGame.ownCharOut) and plays its death sound. It then holds. The code at
   0x0059D250 runs it every frame. It is the same code as Char_StartCollapseB.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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
    /* first frame: no health, tell the others, death sound */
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

/* A character step for a character whose health has run out: on its first frame it sets health to 0, shows the dying
   state (0xA0) to the other players, tells them a player has left its room, and on the machine that runs the
   character marks our character out (gGame.ownCharOut) and plays its death sound. It then holds. The code at
   0x0059D250 runs it every frame. It is the same code as Char_StartCollapseA.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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
    /* first frame: no health, tell the others, death sound */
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

/* A room task of End of the Road (row 3 of its scenario task table D_0074ECF0): in room 6 it starts the room's sound
   tasks (Sound_StartEffectTasks with D_0074ED10), then ends.
   Name: worked out from what it does.
   Written this way so it rebuilds the original exactly; the game plays the same. match: a one-case switch gives the
   original's branch over the call (an if compiles to other branches).
   Games: File 2 only.
   Versions: Japanese. */
void Task_StartRoomSoundA(void *task) {
    switch (gOptionsRoom[0]) {
    case 6:
        Sound_StartEffectTasks(D_0074ED10);
        break;
    }
    Task_Free(task);
}

/* A room task of Desperate Times (row 3 of its scenario task table D_0074FDC0): in room 0xE it starts the room's
   sound tasks (Sound_StartEffectTasks with D_0074FF10), then ends.
   Name: worked out from what it does.
   Written this way so it rebuilds the original exactly; the game plays the same. match: the same one-case switch.
   Games: File 2 only.
   Versions: Japanese. */
void Task_StartRoomSoundB(void *task) {
    switch (gOptionsRoom[0]) {
    case 0xE:
        Sound_StartEffectTasks(D_0074FF10);
        break;
    }
    Task_Free(task);
}

/* The every-frame update of two kinds of enemy (rows 12 and 27 of the enemy update table D_006D7110): nothing can
   hit it, it is not put on the floor, players and partners do not aim at it (enemy flags 0x309), and it runs the
   function of its action (jtbl_007502E0).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunFrameUnhittable(Thing *t) {
    t->moveFlags = 0x17;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x309;
    jtbl_007502E0[t->act[0]](t);
}

/* A job step (kind 0 of the job table D_00750FA0): it sets the job back to kind 3 at its first step and puts the
   other character in reaction 5 (waiting for the interaction).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Job_ResetAndAskOtherToWait(Thing *t, Thing *other) {
    t->unk4 = 1;
    t->unk5 = 0;
    t->index = 0;
    t->kind = 3;
    Actor_QueueReaction(other, 5);
}

