/* FILE 1 ONLY | game > player > hurt > hurt_dying_f1.c */
/* Falling, getting up, being shoved and dying. */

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
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "gamedecl.h"
#include "game_effects_decls.h"
#include "hurt_dying_f1_decls.h"
#include "enums/actor_type.h"

/* Takes a dead character out of the game: hidden, health 0, its status set and its movement stopped; a player also
   leaves the room.
   File 1 only. */
void Char_RemoveDeadFromGame(DrawObjFull *o) {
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
        break;
    case 1:
        break;
    }
}

/* Sets up an actor whose health is gone: flags it, stops its motion, requests its room owner and plays its death
   sound.
   File 1 only. */
void Actor_DieVisible(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0xA0;
        o->status |= 0x120;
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
            gGame.ownCharOut = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* The same as Actor_DieVisible.
   File 1 only. */
void Actor_DieVisibleB(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0xA0;
        o->status |= 0x120;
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
            gGame.ownCharOut = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}
