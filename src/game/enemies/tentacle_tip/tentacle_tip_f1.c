/* FILE 1 ONLY | game > enemies > tentacle tip > tentacle_tip_f1.c */
/* The tentacle tip (enemy type 55), File 1: its frame update, how it takes a hit, and the steps in which it waits for
   an item, goes for one, fades out and comes back.

   act[0] is its action, act[1] the step inside that action, act[2] the piece of that step (each step does its work over
   several frames, one piece at a time). The actions are listed in tentacle_tip.c.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "enemy.h"
#include "gamedecl.h"
#include "vu0.h"
#include "object.h"
#include "thing.h"
#include "capcom/objhead.h"
#include "actor_step.h"
#include "caterpillar.h"
#include "collection_f2.h"
#include "regis_licker.h"
#include "game_enemies_tentacle_tip_decls.h"
#include "game_enemies_tentacle_tip_file_types.h"
#include "enums/act_tentacle_tip.h"

/* Four angles copied as one value. */
typedef struct {
    s16 x, y, z, w;
} TentacleRot4;


/* Data and functions from other files. */
extern u16 gOptionsRoom[];                /* the room, its variant */

s32 get_first_room_owner(s32 room);
u8 ItemActor_FindNearestToPos(f32 *pos, f32 *out);
void Actor_SetTrackRestartMarks(Thing *t);
s32 Actor_AdvanceMotionTracks(Thing *t, f32 speed);
void Variant_KeepOrPickMotion(Thing *t, s32 motion, f32 start);
void TentacleTip_StartActionSavingOld(Thing *t, s32 act, s32 step);
void Enemy_SendChangedMessage(Thing *t, s32 n);
void request_spatial_actor_sound_bank12(Thing *t, s32 sound, s32 a);
void TentacleTip_ChooseAction(Thing *t);
s16 Enemy_GetTargetAngle(Thing *t, ActorHead *target);
s32 TentacleTip_HandleHit(Thing *t);
void TentacleTip_SetStepTimers(Thing *t);
void TentacleTip_CheckPoolFloor(Thing *t);
void TentacleTip_ApplyRootMotion(Thing *t);
f32 Enemy_GetScale(Thing *t);
SpawnRecord *Epp_LookUpRespawnPoint(u16 a, u16 b, u16 slot);
void spawn_linked_effects_72_73_74(Thing *t);

/* Action 5, step 4: the tentacle tip sits in plain view (animation 0) until its enemy set is let loose. Then, if this
   machine runs it and an item lies near, it goes for the item (action 5, step 5) and tells the other players' machines.

   When the game runs it: once a frame in that step. In: t, the tentacle tip. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_WaitForItem(Thing *t) {
    u8 pick;
    u8 owner;

    t->moveFlags |= 1; /* for this frame: walls do not stop it */
    t->noHitTimer = 0; /* it can be hit */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    /* Piece 0: show it and start the standing animation. */
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Variant_KeepOrPickMotion(t, 0, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    /* Piece 1: the first player in the room runs it (the others only copy it). Is its set let loose, and is an item
       near? */
    case 1:
        owner = gGamePlayerNo[0];
        if (owner == get_first_room_owner(t->room) && gEnemySets[t->set].released != 0) {
            /* the item's number, 0 for none; its spot goes in goalPos */
            pick = ItemActor_FindNearestToPos(t->pos, t->goalPos);
            if (pick != 0) {
                /* Note the new hidden step for this enemy and its set (step 5, written plus one as 6), send the change
                   (message 0x32: its hidden step), start step 5 and keep the item's number in act[3]. */
                t->unkC2B = 6;
                gEnemySets[t->set].hiddenStep = 6;
                Enemy_SendChangedMessage(t, 0x32);
                TentacleTip_StartActionSavingOld(t, 5, 5);
                t->act[3] = pick;
            }
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 1, step 8: the tentacle tip aims for the item in act[3], plays its standing animation (sound 9 at frame 14)
   and watches which item is nearest. When that changes, it waits, then goes for the new item (action 1, step 7), or
   chooses another action if no item is left.

   When the game runs it: once a frame in that step. In: t, the tentacle tip. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_HeadForItem(Thing *t) {
    u8 pick;

    switch (t->act[2]) {
    case 0:
        /* Piece 0: start the standing animation and aim at the item. */
        t->act[2]++; /* on to the next piece */
        Variant_KeepOrPickMotion(t, 0, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->pickup = t->act[3];
        t->goalPosVec = *(Vec3 *)D_3967D8[t->pickup]; /* where the item lies (D_3967D8 holds each item's position) */
        break;
    /* Piece 1: has another item become the nearest? */
    case 1:
        pick = ItemActor_FindNearestToPos(t->pos, t->goalPos);
        if (t->pickup != pick) {
            t->act[2]++; /* on to the next piece */
            t->pickup = pick;
        }
        if (t->layers[0].frame == 14.0f) {
            request_spatial_actor_sound_bank12(t, 9, 0); /* sound 9 of its sound bank, from where it is */
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    /* Piece 2: wait, then go for the item, or choose again when there is none. */
    case 2:
        if (--t->timer1 < 0) {
            if (t->pickup == 0) {
                TentacleTip_ChooseAction(t);
            } else {
                TentacleTip_StartActionSavingOld(t, 1, 7);
                t->act[3] = t->pickup;
            }
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* The tentacle tip's whole frame. It runs once a frame for each tentacle tip in the room.

   In order: remember where it was, reset this frame's flags, measure the distance and angle to its target, take any
   hit, check the floor and the scenario, run its current action, let the animation move it, and tell the other players'
   machines what changed. In: t, the tentacle tip. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_Update(Thing *t) {
    s32 r;
    void *target;

    /* Remember last frame's position and angles (all four angle numbers copied at once). */
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(TentacleRot4 *)t->prevRot = *(TentacleRot4 *)t->rot;
    /* This frame's flags start afresh: 0x14 is "nothing can hit it" (4) and flag 0x10 (not known yet). */
    t->moveFlags = 0x14;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0; /* nothing to tell the others yet */
    t->enemyFlags &= ~0x100; /* enemy flag 0x100 off (not known yet) */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    target = t->target;
    if (target != NULL) {
        t->targetDist = Enemy_MeasureTargetDistance(t, target);
        t->targetAngle = Enemy_GetTargetAngle(t, target);
    }
    /* A hit landed: take it. The answer is 1 when it died and its timers must be set again, 2 or more for other
       changes. */
    if (t->hitPending != 0) {
        r = TentacleTip_HandleHit(t) & 0xFF;
        if (r != 0) {
            if (r == 1) {
                TentacleTip_SetStepTimers(t);
            }
            Enemy_SendChangedMessage(t, 2);
        }
    }
    /* Its floor in a pool, and whether scenario 0x1C hides it. */
    TentacleTip_CheckPoolFloor(t);
    TentacleTip_HideInScenario1C(t);
    D_006D80E0[t->act[0]](t); /* run its current action (the table is in step_tables_f1.c) */
    if (t->skipRootMotion == 0) {
        TentacleTip_ApplyRootMotion(t);
    } else {
        memset(t->pad0C0, 0, 0xC); /* no animation movement this frame */
    }
    Enemy_SendChangedMessage(t, t->tellOthers); /* tell the other players' machines what changed (0 sends nothing) */
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the answer goes unused, but
       the test stays. */
    if (is_session_submode_1_or_2() == 1) {
        return;
    }
}

/* Action 5, step 8: the tentacle tip comes back. It is hidden with full health; after its wait it is put on its respawn
   spot (the room's record for it, or 400 game units above the floor when the room has none) and starts step 9, dropping
   into
   the room.

   When the game runs it: once a frame in that step. In: t, the tentacle tip. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_Respawn(Thing *t) {
    SpawnRecord *record;
    f32 f;

    t->moveFlags |= 1; /* for this frame: walls do not stop it */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        /* Piece 0: hidden, back to full health, normal colour and size, standing, and its set no longer dead. */
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        t->color[0] = t->color[1] = t->color[2] = 0xFF;
        t->hp = t->maxHp;
        f = Enemy_GetScale(t);
        t->scale[2] = f;
        t->scale[1] = f;
        t->scale[0] = f;
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        /* Piece 1: when the wait runs out, look up its spot by the room and its variant, and its own number
           (params[9]). */
        if (--t->timer1 < 0) {
            record = Epp_LookUpRespawnPoint(gOptionsRoom[0], gOptionsRoom[1], t->params[9]);
            if (record != NULL) {
                t->pos[0] = record->pos[0];
                t->pos[1] = record->pos[1];
                t->pos[2] = record->pos[2];
                t->rot[1] = record->yaw; /* rot[1] is the way it faces */
            } else {
                t->pos[1] = 400.0f + t->floorY;
            }
            /* Note the new hidden step (step 9, written plus one as 0xA), send the change (message 0x32: its hidden
               step) and start step 9. */
            t->unkC2B = 0xA;
            gEnemySets[t->set].hiddenStep = 0xA;
            Enemy_SendChangedMessage(t, 0x32);
            TentacleTip_StartActionSavingOld(t, 5, 9);
        }
        break;
    }
}

/* Action 4, step 3: the tentacle tip fades to black and flattens over one second, then hides and waits to come back
   (action 5, step 8). When it died during an attack, three effects (0x72 to 0x74) and sound 0xC start first.

   When the game runs it: once a frame in that step. In: t, the tentacle tip. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_FadeOut(Thing *t) {
    f32 f;
    s32 n;

    switch (t->act[2]) {
    case 0:
        /* Piece 0: normal colour and size; the fade lasts one second (timer1 counts down, timer3 keeps the start). */
        t->act[2]++; /* on to the next piece */
        t->color[0] = t->color[1] = t->color[2] = 0xFF;
        f = Enemy_GetScale(t);
        t->scale[2] = f;
        t->scale[1] = f;
        t->scale[0] = f;
        t->timer1 = t->timer3 = 60 / gFrameStep;
        t->hp = 0; /* no health left */
        if (t->prevAct[0] == 2) {
            spawn_linked_effects_72_73_74(t);
            request_spatial_actor_sound_bank12(t, 0xC, 0);
        }
        break;
    case 1:
        /* Piece 1: when the second is up, hide and wait (step 8, written plus one as 9). Until then, the colour and the
           height shrink with the time left. */
        if (--t->timer1 <= 0) {
            t->unkC2B = 9;
            gEnemySets[t->set].hiddenStep = 9;
            Enemy_SendChangedMessage(t, 0x32);
            TentacleTip_StartActionSavingOld(t, 5, 8);
        } else {
            n = t->timer1 * 0xFF / t->timer3;
            t->color[0] = t->color[1] = t->color[2] = n;
            t->scale[1] = (f32)t->timer1 / (f32)t->timer3;
        }
        break;
    }
    Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
}

/* The tentacle tip takes a hit. It takes the damage; when that kills it, its set is marked dead and it starts the dying
   step that fits: step 2 if it was attacking, step 4 if it was waiting for an item, else step 0 for the strongest hit
   and step 1 for the others.

   When the game runs it: from TentacleTip_Update, on a frame when a hit landed. In: t, the tentacle tip.
   Out: 1 when the hit killed it; 0 when it lives on, the hit did no damage, or it was dying already.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 TentacleTip_HandleHit(Thing *t) {
    void *held = Enemy_FindAttacker(t);

    t->attacker = held; /* who hit it */
    /* No damage (the s32 at 0x138 is this frame's damage, as in actor_fields.h): nothing happens. */
    if (*(s32 *)&t->pad120[0x138 - 0x120] <= 0) {
        return 0;
    }
    gHitEffects[t->hitKind](t, 0x37); /* the hit's own effect (0x37 is this enemy type, 55) */
    request_spatial_actor_sound_bank12(t, 6, 0); /* sound 6: being hit */
    if (*(s32 *)&t->pad120[0x138 - 0x120] > 0) {
        Player_ClearFrameCounterD2C(held);
    }
    if ((s8)Enemy_ApplyHitDamage(t, held, 1000) == 1) { /* 1000: the most damage one hit can do */
        gEnemySets[t->set].dead = 1;
    } else {
        return 0;
    }
    /* Dead: remember the old action, then choose the dying step. */
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->act[0] == TENTACLE_TIP_ACT_RUN_ATTACK_ACTION) {
        t->parts[33] |= 1; /* a body part's flag (not known yet) */
        t->act[0] = 4;
        t->act[1] = 2;
    } else if (t->act[0] == 4) {
        return 0; /* already dying: no new step */
    } else if (t->act[0] == 5 && t->act[1] == 4) {
        t->act[0] = 4;
        t->act[1] = 4;
    } else {
        t->act[0] = 4;
        if (t->hitStrength == 2) {
            t->act[1] = 0;
        } else {
            t->act[1] = 1;
        }
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
