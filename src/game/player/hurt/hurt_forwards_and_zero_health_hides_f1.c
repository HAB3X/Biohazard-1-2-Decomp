/* FILE 1 ONLY | game > player > hurt > hurt_forwards_and_zero_health_hides_f1.c */
/* GAME.BIN: the starts of single action steps, status and zone helpers, the button-mash control of action 5 and
   functions that only pass their arguments on. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "gamedecl.h"
#include "game_player_hurt_decls.h"
#include "game_effects_decls.h"
#include "hurt_3_f1_decls.h"
#include "enums/actor_type.h"

/* Only passes on to Char_StepStruck.
   File 1 only. */
void hurt_three_forwards_to_ballistic(void *o) {
    Char_StepStruck(o);
}

/* Only passes on to Char_StepStruck.
   File 1 only. */
void hurt_three_second_forwards_to_ballistic(void *o) {
    Char_StepStruck(o);
}

/* Takes a dead character out of the game: hidden, health 0, its status set and its movement stopped. A player leaves
   the room; ours also sets gGameOwnCharOut and makes sound 0.
   File 1 only. */
void Actor_DieHiddenLoud(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        o->motionKind = 0xA0;
        o->status |= 0x1120;
        o->unk_D10 = 1;
        o->hp = 0;
        Char_SaveStart(o);
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        if (o->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(o->kind);
        }
        if (is_locally_controlled_actor(o) == 1) {
            gGameOwnCharOut[0] = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* The same again.
   File 1 only. */
void Actor_DieHiddenLoudB(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        o->motionKind = 0xA0;
        o->status |= 0x1120;
        o->unk_D10 = 1;
        o->hp = 0;
        Char_SaveStart(o);
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        if (o->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(o->kind);
        }
        if (is_locally_controlled_actor(o) == 1) {
            gGameOwnCharOut[0] = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* The same again.
   File 1 only. */
void Actor_DieHiddenLoudC(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        o->motionKind = 0xA0;
        o->status |= 0x1120;
        o->unk_D10 = 1;
        o->hp = 0;
        Char_SaveStart(o);
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        if (o->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(o->kind);
        }
        if (is_locally_controlled_actor(o) == 1) {
            gGameOwnCharOut[0] = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}
