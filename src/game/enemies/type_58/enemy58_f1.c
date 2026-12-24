/* FILE 1 ONLY | game > enemies > type 58 > enemy58_f1.c */
/* Enemy type 58, not identified: a thing in the room that a weapon can destroy.
 *
 * t->unk4 is its variant, 0 to 3 (the functions of 3 do nothing). t->act[0] is its action: 0 setting up
 * (Enemy58_Init), 1 whole, 2 being destroyed and 3 destroyed; each has a function per variant. t->act[2] is
 * where in the action it is.
 * Variant 1 is never visible itself: the room's object models 0 and 1 stand for it whole and destroyed. */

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

/* Its frame: runs the function of its current action and queues it for this frame's later work, unless it has no
   shadow or no health left.
   File 1 only. */
void Enemy58_Update(Thing *t) {
    t->moveFlags = 0x13;
    t->noFloor = 1; /* it is not put on the floor */
    D_006FE370[t->act[0]](t);
    if (t->shadowDef == NULL) {
        t->moveFlags |= 4; /* for this frame: nothing can hit it */
    }
    if (t->hp <= 0) {
        t->moveFlags |= 4; /* for this frame: nothing can hit it */
    }
    enqueue_work_pointer_with_tags2_7(t);
}

/* Sets variant 0 up: visible, without a shadow, and back 60, 60, 90 or 120 seconds after it is destroyed, by the
   difficulty.
   File 1 only. */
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

/* Sets variant 1 up: hidden, with event flag 0x2D and its two room objects not looked up yet.
   File 1 only. */
void Enemy58_InitHidden(Thing *t) {
    t->visible = 0; /* not drawn */
    t->shadow = 0;
    t->params[9] = 0x2D;
    t->params[4] = 0xFF;
    t->params[5] = 0xFF;
}

/* Sets variant 2 up: visible, without a shadow, with event flag 0x2C.
   File 1 only. */
void Enemy58_InitShown(Thing *t) {
    t->visible = 1; /* drawn */
    t->shadow = 0;
    t->params[9] = 0x2C;
}

/* Action 1, whole: runs its variant's function, and the one for a hit when it was hit; without health left it starts
   action 2.
   File 1 only. */
void Enemy58_RunIntactAction(Thing *t) {
    t->noHitTimer = 0;
    D_006FE390[t->unk4](t);
    if (t->hitPending != 0) {
        D_006FE3A0[t->unk4](t);
    }
    if (t->hp <= 0) {
        t->act[0] = TYPE_58_ACT_RUN_DESTROY_ACTION;
        t->act[3] = 0;
        t->act[2] = 0;
        t->act[1] = 0;
    }
}

/* Variant 1, whole: looks up the room's object models 0 and 1 once, then keeps the first at 1 and the second at 0 in
   D_00470930.
   File 1 only. */
void Enemy58_ShowIntactModel(Thing *t) {
    /* match: a one-case switch; an if gives two instructions fewer */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->params[4] = resolve_resource_byte_id_table32(0);
        t->params[5] = resolve_resource_byte_id_table32(1);
        break;
    }
    if (t->params[4] != 0xFF) {
        D_00470930[t->params[4]] = 1;
    }
    if (t->params[5] != 0xFF) {
        D_00470930[t->params[5]] = 0;
    }
}

/* Answers a hit: a weapon (0x142) with flag 0x10 that does any damage (0x138) destroys it, and the others are told.
   File 1 only. */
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

/* Action 2, being destroyed: runs its variant's function.
   File 1 only. */
void Enemy58_RunDestroyAction(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    jtbl_006FE3B0[t->unk4](t);
}

/* Variant 0, being destroyed: an effect and the sound of byte 0xBAD, then action 3 once the sound's time is over
   (half as many frames when gOptionsHalfRate is set).
   File 1 only. */
void Enemy58_DestroyStep(Thing *t) {
    Vec3 v;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->hp = 0; /* no health left */
        t->visible = 1; /* drawn */
        v = D_006FE4A8;
        Vec3_Add(&v.x, &v.x, (f32 *)t->pos);
        spawn_scaled_effect_by_table(1.0f, &v, 0);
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

/* Action 3, destroyed: runs its variant's function.
   File 1 only. */
void Enemy58_RunDestroyedAction(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    jtbl_006FE3C0[t->unk4](t);
}

/* Variant 0, destroyed: gets its health back after the seconds of byte 0xBAC, tells the others and goes back to
   action 1; with 0 seconds it stays destroyed.
   File 1 only. */
void Enemy58_RestoreStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        t->hp = 0; /* no health left */
        if (t->params[0] > 0) {
            t->act[2] = 1;
            t->timer1 = t->params[0] * (gOptionsHalfRate[0] ? 30 : 60);
        } else {
            t->act[2] = 2;
        }
        break;
    case 1:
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

/* Variant 1, destroyed: hidden without health; keeps the room's object model 0 at 0 and model 1 at 1 in D_00470930.
   File 1 only. */
void Enemy58_ShowBrokenModel(Thing *t) {
    /* match: a one-case switch; an if gives two instructions fewer */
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

/* Variant 2, destroyed: hidden without health.
   File 1 only. */
void Enemy58_HideDestroyed(Thing *t) {
    /* match: a one-case switch gives the original's branch over the return; an if does not. */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        t->hp = 0; /* no health left */
        break;
    }
}

/* For the variants that have nothing to do in an action.
   File 1 only. */
void actor_6d75d0_variant_callback_original(Thing *t) {
}
