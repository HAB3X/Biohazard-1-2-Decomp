/* FILE 1 ONLY | game > enemies > type 58 > enemy58_f1.c */
/* Enemy type 58 (which thing in the game it is, is not known yet): an object in the room that the right weapon
   destroys.

   It comes in four variants (t->unk4): 0 comes back some time after it is destroyed; 1 is never drawn itself (two
   models of the room stand for it, one whole and one broken); 2 is drawn until it is destroyed; 3 does nothing. Its
   actions (t->act[0]): 0 setting up, 1 whole, 2 being destroyed, 3 destroyed. Each action has one function per variant.
   t->act[2] is the piece of the action it has reached.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"
#include "game_enemies_type_58_decls.h"
#include "enemy_splash.h"
#include "motionbank.h"
#include "actor_step.h"
#include "enums/act_type_58.h"


void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void spawn_scaled_effect_by_table(f32 scale, Vec3 *pos, s32 a);
void Sound_StartFromBank(Thing *t, u8 sound, s32 a);

/* Runs the object for one frame.

   What the player sees: the object stands there, breaks or lies broken, by its action.
   When the game runs it: once a frame for each such object in the room.
   In: t, the object. Out: nothing.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy58_Update(Thing *t) {
    /* Every frame: walls do not stop it (1), it stays on the floor it is on (2), and movement flag 0x10 (not known
       yet). */
    t->moveFlags = MOVE_NO_WALLS | MOVE_KEEP_FLOOR | 0x10;
    t->noFloor = 1; /* it is not put on the floor */
    D_006FE370[t->act[0]](t); /* run the current action */
    /* With no shadow or with no health left, nothing can hit it. */
    if (t->shadowDef == NULL) {
        t->moveFlags |= 4; /* for this frame: nothing can hit it */
    }
    if (t->hp <= 0) {
        t->moveFlags |= 4; /* for this frame: nothing can hit it */
    }
    Enemy_AddToHittableList(t); /* players' shots and blows can find it this frame */
}

/* Sets up variant 0: drawn, with no shadow, and back some time after it is destroyed.

   In: t, the object. Out: nothing; params[0] holds the seconds before it comes back: 60, 60, 90 or 120, by the
   difficulty (0 to 3).

   Games: File 1 only.
   Versions: Japanese. */
void Enemy58_InitRespawning(Thing *t) {
    t->visible = 1; /* drawn */
    t->shadow = 0;
    switch (gGameDifficulty[0]) {
    case 0:
        t->params[0] = 60;
        break;
    case 1:
        t->params[0] = 60;
        break;
    case 2:
        t->params[0] = 90;
        break;
    case 3:
        t->params[0] = 120;
        break;
    }
}

/* Sets up variant 1: not drawn, with no shadow. Destroying it sets event flag 0x2D (a yes/no fact the room's script can
   read). The two room models that stand for it are not looked up yet (0xFF).

   Games: File 1 only.
   Versions: Japanese. */
void Enemy58_InitHidden(Thing *t) {
    t->visible = 0; /* not drawn */
    t->shadow = 0;
    t->params[9] = 0x2D;
    t->params[4] = 0xFF;
    t->params[5] = 0xFF;
}

/* Sets up variant 2: drawn, with no shadow. Destroying it sets event flag 0x2C.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy58_InitShown(Thing *t) {
    t->visible = 1; /* drawn */
    t->shadow = 0;
    t->params[9] = 0x2C;
}

/* Action 1: the object is whole.

   What the player sees: the object stands in the room and can be shot.
   When the game runs it: once a frame while the object is in action 1.
   In: t, the object. Out: nothing; with no health left it goes to action 2 (being destroyed).

   Games: File 1 only.
   Versions: Japanese. */
void Enemy58_RunIntactAction(Thing *t) {
    t->noHitTimer = 0; /* it can be hit */
    D_006FE390[t->unk4](t); /* the variant's own part */
    if (t->hitPending != 0) {
        D_006FE3A0[t->unk4](t); /* it was hit this frame: the variant's answer */
    }
    if (t->hp <= 0) {
        t->act[0] = TYPE_58_ACT_RUN_DESTROY_ACTION;
        t->act[3] = 0;
        t->act[2] = 0;
        t->act[1] = 0;
    }
}

/* Variant 1 while whole: shows the room's "whole" model and hides the "broken" one.

   When the game runs it: once a frame while a variant 1 object is in action 1.
   In: t, the object. Out: nothing; D_00470930 holds one "show it" byte per room model.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy58_ShowIntactModel(Thing *t) {
    /* The first frame only: look up which of the room's models are numbers 0 (whole) and 1 (broken). */
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: a one-case switch; an if
       gives two instructions fewer */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->params[4] = resolve_resource_byte_id_table32(0);
        t->params[5] = resolve_resource_byte_id_table32(1);
        break;
    }
    /* Every frame: the whole model is shown and the broken one hidden. */
    if (t->params[4] != 0xFF) {
        D_00470930[t->params[4]] = 1;
    }
    if (t->params[5] != 0xFF) {
        D_00470930[t->params[5]] = 0;
    }
}

/* Answers a hit: only a weapon with flag 0x10 in the weapon table destroys the object.

   What the player sees: other weapons do nothing to it; the right one breaks it at once.
   When the game runs it: on a frame in which the object was hit while whole.
   In: t, the object. Out: nothing; its health may go to 0, and (online) the other players are told.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy58_TakeHit(Thing *t) {
    u8 k;

    if (t->damage > 0) {
        k = t->hitWeapon;
        if (k < 0x3F && (gWeapons[k][0] & 0x10)) {
            t->hp = 0; /* no health left */
            Enemy_SendChangedMessage(t, 8);
        }
    }
}

/* Action 2: the object is being destroyed. Nothing can hit it; the variant's own function does the rest.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy58_RunDestroyAction(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    jtbl_006FE3B0[t->unk4](t);
}

/* Variant 0 being destroyed: an effect and a sound, then on to action 3 (destroyed).

   What the player sees: a burst at the object and the sound of it breaking.
   When the game runs it: once a frame while a variant 0 object is in action 2.
   In: t, the object. params[1] is the sound's number (0 for none). Out: nothing.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy58_DestroyStep(Thing *t) {
    Vec3 v;

    switch (t->act[2]) {
    case 0:
        /* Piece 0: start the effect 35 units below the object's centre. */
        t->act[2]++; /* on to the next piece */
        t->hp = 0; /* no health left */
        t->visible = 1; /* drawn */
        v = D_006FE4A8;
        Vec3_Add(&v.x, &v.x, (f32 *)t->pos);
        spawn_scaled_effect_by_table(1.0f, &v, 0);
        /* With a sound: start it and wait as many frames as the sound table gives for it (half as many when the game
           runs at 30 frames a second). parts[33] bit 0 is cleared for that time and set again after (not known yet what
           it does). */
        if (t->params[1] > 0) {
            t->parts[33] &= 0xFE;
            Sound_StartFromBank(t, t->params[1], 1);
            t->timer1 = D_006E0751[t->params[1] << 5];
            if (gOptionsHalfRate[0] != 0) {
                t->timer1 /= 2;
            }
        } else {
            t->timer1 = 0;
        }
        break;
    case 1:
        /* Piece 1: when the wait is over, go to action 3. */
        if (--t->timer1 < 0) {
            t->act[0] = TYPE_58_ACT_RUN_DESTROYED_ACTION;
            t->act[3] = 0;
            t->act[2] = 0;
            t->act[1] = 0;
            t->parts[33] |= 1;
        }
        break;
    }
}

/* Action 3: the object is destroyed. Nothing can hit it; the variant's own function does the rest.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy58_RunDestroyedAction(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    jtbl_006FE3C0[t->unk4](t);
}

/* Variant 0 once destroyed: waits, then comes back whole.

   What the player sees: after 60 to 120 seconds (by the difficulty) the object is there again and can be destroyed
   again.
   When the game runs it: once a frame while a variant 0 object is in action 3.
   In: t, the object. params[0] is the wait in seconds; 0 keeps it destroyed for good. Out: nothing.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy58_RestoreStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        t->hp = 0; /* no health left */
        /* Piece 0: start the wait, in frames (30 or 60 a second), or go to piece 2, which never ends. */
        if (t->params[0] > 0) {
            t->act[2] = 1;
            t->timer1 = t->params[0] * (gOptionsHalfRate[0] ? 30 : 60);
        } else {
            t->act[2] = 2;
        }
        break;
    case 1:
        /* Piece 1: when the wait is over, give it its full health back and (online) tell the other players. With health
           (its own or sent by another player's machine), back to action 1. */
        if (--t->timer1 < 0) {
            t->hp = t->maxHp;
            Enemy_SendChangedMessage(t, 8);
        }
        if (t->hp > 0) {
            t->act[0] = TYPE_58_ACT_RUN_INTACT_ACTION;
            t->act[3] = 0;
            t->act[2] = 0;
            t->act[1] = 0;
        }
        break;
    }
}

/* Variant 1 once destroyed: shows the room's "broken" model and hides the "whole" one.

   When the game runs it: once a frame while a variant 1 object is in action 3.
   In: t, the object. Out: nothing.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy58_ShowBrokenModel(Thing *t) {
    /* The first frame only: not drawn, no health, and look the two room models up. */
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: a one-case switch; an if
       gives two instructions fewer */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        t->hp = 0; /* no health left */
        t->params[4] = resolve_resource_byte_id_table32(0);
        t->params[5] = resolve_resource_byte_id_table32(1);
        break;
    }
    if (t->params[4] != 0xFF) {
        D_00470930[t->params[4]] = 0;
    }
    if (t->params[5] != 0xFF) {
        D_00470930[t->params[5]] = 1;
    }
}

/* Variant 2 once destroyed: not drawn, with no health. Only the first frame does anything.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy58_HideDestroyed(Thing *t) {
    /* Only the first frame (piece 0) does anything. Written this way, as a choice with one case, so it rebuilds the
       original exactly; the game plays the same. */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        t->hp = 0; /* no health left */
        break;
    }
}

/* Does nothing: for the variants that have nothing to do in an action.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy58_DoNothing(Thing *t) {
}
