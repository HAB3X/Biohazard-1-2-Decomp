/* BOTH GAMES | game > enemies > giant bee > wander_in_air.c */
/* Giant bee (type 6): File 1 air wander, airborne death and hit handling. */

#include "vu0.h"
#include "giant_bee.h"
#include "enums/act_giant_bee.h"
#include "enums/floor_kind.h"

/* Action 1, step 9. Flies and turns at random until it spots a target or finds a wall to cling to. File 2 looks
   for a wall only when its unk5 is 0.
   Both games. */
void GiantBee_WanderInAir(Thing *t) {
    GiantBeeWork *bee = (GiantBeeWork *)t;
    f32 zero[3] = { 0.0f, 0.0f, 0.0f };
    Vec3 off;
    u8 pick;

    t->noFloor = 1; /* it is not put on the floor */
    t->posture = 3;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 3;
        GiantBee_PlayMotion(t, 2, 48.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        off = D_006FC1F8;
        flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] += off.x;
        t->pos[2] += off.z;
        break;
    case 1:
        t->act[2]++; /* on to the next piece */
        pick = D_23B060[random_number(1) & 7];
        switch (pick) {
        case 0:
            t->spin[1] = 0;
            break;
        case 1:
            t->spin[1] = 0x200;
            break;
        case 2:
            t->spin[1] = -0x200;
            break;
        }
        t->timer1 = 20;
        /* no break: the next piece runs at once, in the same frame */
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        t->rot[1] += t->spin[1];
        if (t->floorKind != FLOOR_KIND_NONE) {
            if (!(200.0f + bee->floorY < t->pos[1])) {
                t->pos[1] += 10.0f;
            } else if (300.0f + bee->floorY <= t->pos[1]) {
                t->pos[1] -= 10.0f;
            }
        }
        if (Enemy_PickTarget(t, 250) != 0) {
            GiantBee_StartAction(t, 1, 4);
            return;
        }
        if (VER(1, t->unk5 == 0) && GiantBee_FindWallAhead(
                t, (Vec3 *)bee->normal, (Vec3 *)bee->point, 0, D_00239E60) != 0) {
            t->rot[1] = Geom_HeadingTo(bee->normal, zero);
            GiantBee_StartAction(t, 1, 6);
        } else if (--t->timer1 <= 0) {
            t->act[2] = 1;
        }
        off = D_006FC1F8;
        flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] += off.x;
        t->pos[2] += off.z;
        break;
    }
}

#ifdef VERSION_F1
/* Action 3, step 10. Falls from the air to the floor, plays death motions, and enters action 4.
   File 1 only. */
void GiantBee_DieInAir(Thing *t) {
    GiantBeeWork *bee = (GiantBeeWork *)t;

    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    t->noHitTimer = 0xFF; /* nothing can hit it */
    t->enemyFlags |= 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->noFloor = 1; /* it is not put on the floor */
        GiantBee_PlayMotion(t, 0x10, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        t->noFloor = 1; /* it is not put on the floor */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (!(t->motionTracks[0].frame < 18.0f)) {
            if (t->floorKind == FLOOR_KIND_NONE) {
                t->act[2] = 5;
                t->timer1 = 40;
            } else {
                t->act[2]++; /* on to the next piece */
            }
        }
        break;
    case 2:
        t->noFloor = 1; /* it is not put on the floor */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (!(D_00239E5C + bee->floorY < t->pos[1])) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = D_00239E5C + bee->floorY;
            t->posture = 0;
            GiantBee_PlayMotion(t, 0x13, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        if (!(bee->floorY < t->pos[1])) {
            t->pos[1] = bee->floorY;
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            GiantBee_PlayMotion(t, 0x16, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 4:
        t->noFloor = 0;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            if (gEnemySets[t->set].staysDead == 1) {
                GiantBee_StartAction(t, 4, 2);
                break;
            }
            GiantBee_StartAction(t, 4, 0);
        }
        break;
    case 5:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            t->act[2] = 3;
            GiantBee_PlayMotion(t, 0x13, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    }
}

#endif

/* Answers a hit, starts the hurt or death reaction, and marks its enemy set dead when killed.
   When it is hit in action 3, File 2 also runs the death check.
   Both games. */
s32 GiantBee_TakeHit(Thing *t) {
    GiantBeeWork *bee = (GiantBeeWork *)t;
    Thing *attacker;
    s32 res;
    s32 sub;

    attacker = Enemy_FindAttacker(t);
    t->partner = attacker;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        attacker->grabAnswer = 6;
    }
    gHitEffects[t->hitKind](t, 6);
    if (t->damage > 0) {
        Player_ClearFrameCounterD2C((DrawObjFull *)attacker);
    }
    res = (s8)Enemy_ApplyHitDamage(t, attacker, 100);
    if (res == 2) {
        res = 0;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->shadowDef = D_0023B090[0];
    if (t->act[0] == GIANT_BEE_ACT_ATTACK) {
        if (t->found != NULL) {
            ((Thing *)t->found)->grabAnswer = 6;
        }
        Net_ReportHit((DrawObjFull *)t);
        t->contactFlags |= 1;
        if (res != 0) {
            GiantBee_ChooseHitStep(t);
        } else {
            GiantBee_StartHitReaction(t, t->hitStrength);
        }
    } else if (t->act[0] == GIANT_BEE_ACT_HURT) {
        if (res != 0) {
            GiantBee_ChooseHitStep(t);
        } else {
            Knockback_StartRandomPair(D_23B058, (Knock *)bee->slots);
        }
#ifndef VERSION_F2
        return 1; /* File 2 goes on to the death check */
#endif
    } else if (t->act[0] == GIANT_BEE_ACT_DOWN) {
        t->act[0] = GIANT_BEE_ACT_HURT;
        t->act[1] = 0;
    } else {
        if (res != 0) {
            GiantBee_ChooseHitStep(t);
        } else {
            GiantBee_StartHitReaction(t, t->hitStrength);
        }
    }
    if ((s8)res == 1) {
        if (gEnemySets[t->set].staysDead == 1) {
            sub = 2;
        } else {
            sub = 0;
        }
        Enemy_StartReactionTimerAtStep((Thing *)t, sub);
        gEnemySets[t->set].dead = 1;
    }
    return 1;
}
