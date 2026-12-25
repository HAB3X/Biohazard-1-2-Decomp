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

/* A character step for a character whose health has run out: on its first frame it sets health to 0, sets two status
   marks (0x40 and 0x100, together 0x140; not named yet), shows the "dying" motion kind (0xA0) to the other players,
   tells them a player has left its room, and on the machine that runs the character marks our character out
   (gGame.ownCharOut) and plays its death sound. It then holds. File 2's dead action (action 4, Char_RunDeathAction, not
   turned into C yet) runs it every frame. It is the same code as Char_StartCollapseB.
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

/* A character step for a character whose health has run out: the same steps as Char_StartCollapseA (health to 0,
   status marks 0x140, the "dying" motion kind 0xA0 shown to the others, the player's leaving told, our character
   marked out and its death sound). File 2's dead action (action 4, Char_RunDeathAction) runs it every frame. It is the
   same code as Char_StartCollapseA. Name: worked out from what it does. Games: File 2 only. Versions: Japanese.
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

/* A room task of End of the Road (the fourth entry of its scenario task table, D_0074ECF0): in room 6 it starts the
   room's sound tasks (Sound_StartEffectTasks, given the room's list of sounds, D_0074ED10), then ends;
   the player hears the room's own sounds start. Which sounds they are has not been checked in the game.
   Name: worked out from what it does.
   Code note: kept this way to rebuild the original exactly: a choice with one case lays out the jumps the way the
   original does; a plain "if" does not.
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

/* A room task of Desperate Times (the fourth entry of its scenario task table, D_0074FDC0): in room 14 (0xE) it
   starts the room's sound tasks (Sound_StartEffectTasks, given the room's list of sounds, D_0074FF10), then ends.
   Name: worked out from what it does.
   Code note: the same one-case choice as Task_StartRoomSoundA, kept to rebuild the original exactly.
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

/* The every-frame update of two enemy types (entries 12 and 27 of the enemy update table D_006D7110, one entry per
   enemy type: type 27 is the Leech Man in the type list, and type 12 is not named yet): nothing can hit it, it is not
   put on the floor, players and partners do not aim at it (enemy flags 0x309, four yes/no marks set together), and it
   runs the function of its action from its own action table (jtbl_007502E0).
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

/* A job step (the first entry, kind 0, of the job table D_00750FA0): it turns the job into kind 3 at its first step
   and puts the other character in reaction 5 (holding still, waiting for the interaction), so the player sees that
   character stop and wait.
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

