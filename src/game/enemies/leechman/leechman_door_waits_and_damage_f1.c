/* FILE 1 ONLY | game > enemies > leechman > leechman_door_waits_and_damage_f1.c */
/* The Leech Man (enemy type 27), File 1: going through the special door, beating on something that blocks it, and
   taking a hit.

   The list of its actions and steps, and the words used, are at the top of leechman_steps_f1.c.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "zone.h"
#include "item.h"
#include "shot.h"
#include "effect.h"
#include "options.h"
#include "thing.h"
#include "leechman.h"
#include "talkcond.h"
#include "game.h"
#include "job.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "alpha_hunter_actions.h"
#include "game_enemies_leechman_types.h"
#include "enums/act_leechman.h"

/* Written this way so it rebuilds the original exactly; the game plays the same. match: the angle is handed over as
   a signed 16-bit number, so that Leechman_StrikeDoor reads the heading as a signed number, as the original does. */
s32 Coll_DoorLockAhead(u8 *o, f32 *off, s16 ang, f32 *hit, f32 *normal);


/* Action 1, step 13: the Leech Man goes to the special door and uses it.

   What the player sees: in the scenario "The Hive", room 0x20 (32), the Leech Man slides to the spot in front of the
   door in one second while the door's own movement starts, then stays there two seconds.
   When the game runs it: once a frame while the Leech Man is in action 1, step 13.
   In: o, the Leech Man. Out: nothing; afterwards it chooses its next action.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_UseSpecialDoorStep(DrawObjFull *o) {
    Thing *t = (Thing *)o; /* the same Leech Man, as an enemy record */
    Leechman *v = (Leechman *)o; /* and seen as its own part of the record */

    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0:
        /* Piece 0: still facing the door? If not, choose something else to do. */
        if (Leechman_IsFacingDoor(o) != 0) {
            t->act[2]++; /* on to the next piece */
            Leechman_PlayMotion(t, 3, 0.0f); /* motion 3, the run */
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            t->timer1 = 60 / gFrameStep; /* one second */
            /* The door's model runs its own movement; 0x29 is the number of that movement (the door action; what
               each number does is not listed yet). */
            t->doorAction = 0x29;
            Actor_StartDoorModelProgram(o, (u8)t->doorModel);
            /* One frame's share of the way to the spot in front of the door (standPos) and of the turn to the
               heading it wants there. */
            v->delta.x = (t->standPos[0] - t->pos[0]) / t->timer1;
            v->delta.y = 0.0f;
            v->delta.z = (t->standPos[2] - t->pos[2]) / t->timer1;
            t->spin[1] = (s16)((s16)t->standHeading - t->rot[1]) / t->timer1;
            v->chaseTime = 0;
        } else {
            Leechman_ChooseAction(t);
        }
        break;
    case 1:
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        /* Piece 1: slide and turn by one share a frame. When the one second is over, wait two more (120 ticks). */
        t->pos[0] += v->delta.x;
        t->pos[2] += v->delta.z;
        t->rot[1] += t->spin[1];
        if (--t->timer1 < 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = 120 / gFrameStep;
        }
        Actor_AdvanceMotionTracks(o, gEnemySpeeds[t->speedRow].speed); /* move the animation on by one frame */
        break;
    case 2:
        /* Piece 2: when the two seconds are up, choose the next action. */
        if (--t->timer1 < 0) {
            Leechman_ChooseAction(t);
        }
        Actor_AdvanceMotionTracks(o, gEnemySpeeds[t->speedRow].speed); /* move the animation on by one frame */
        break;
    }
}

/* Action 1, step 14: the Leech Man beats on what stands between it and its target.

   What the player sees: the Leech Man squares up to the wall or door in its way and strikes it, left arm, right arm,
   again and again, for as long as its target keeps status bit 0x20000000 behind it (what that status is in the game
   is not known yet).
   When the game runs it: once a frame while the Leech Man is in action 1, step 14. Leechman_ChooseAction starts it when
   the target has that status bit and a surface of kind 2 (a kind of wall; which kind is not known yet) is in the way.
   In: o, the Leech Man. Out: nothing.

   The pieces, by the number in t->act[2]:
        0  first swing (motion 12, sound 0x4A); work out a half-second slide up to the surface, square to it
        1  slide, swing; stop when the target is gone or no longer protected, or the surface is no longer there
        2  the other arm (motion 13, sound 0x4B), and back to piece 1

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_StrikeDoor(DrawObjFull *o) {
    f32 hit[3]; /* the point on the surface in the way */
    f32 normal[3]; /* which way that surface faces */
    Vec3 off = D_006D6FD8; /* where the test starts: 110 up and 120 ahead of it (action_offsets_f1.c) */
    DrawObjFull *target = o->target; /* who it is after */
    Thing *t = (Thing *)o; /* the same Leech Man, as an enemy record */
    Leechman *v = (Leechman *)o; /* and seen as its own part of the record */

    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Leechman_PlayMotion(t, 12, 0.0f);
        t->contactFlags &= ~1; /* contact flag 1 off: its swing can hit */
        Sound_StartFromBank((SndOwner *)o, 0x4A, 1); /* the swing's sound */
        t->act[3] = 0;
        /* Is a surface of kind 2 in the way, in the direction of the target? Then plan half a second (30 ticks) of
           sliding to the point found, and of turning to face the surface squarely. No sliding along the direction the
           surface faces. */
        if (Coll_DoorLockAhead(
                (u8 *)t, &off.x, (s16)Enemy_GetBearingToPlayer(t, target->kind), hit, normal) == 2) {
            f32 zero[3] = {0.0f, 0.0f, 0.0f};

            t->timer1 = 30 / gFrameStep;
            v->delta.x = (hit[0] - t->pos[0]) / t->timer1;
            v->delta.z = (hit[2] - t->pos[2]) / t->timer1;
            if (normal[0] != 0.0f) {
                v->delta.x = 0.0f;
            }
            if (normal[2] != 0.0f) {
                v->delta.z = 0.0f;
            }
            t->spin[1] = (Geom_HeadingTo(normal, zero) - t->rot[1]) / t->timer1;
        }
        break;
    case 1:
        /* Piece 1. The target is gone, or no longer has status bit 0x20000000: choose something else. */
        if (target == NULL || !(target->status & 0x20000000)) {
            Leechman_ChooseAction(t);
            break;
        }
        /* Slide and turn while the half second lasts. */
        if (--t->timer1 > 0) {
            t->pos[0] += v->delta.x;
            t->pos[2] += v->delta.z;
            t->rot[1] += t->spin[1];
        }
        /* When the swing ends, go to piece 2 for the other arm. */
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
        }
        /* The surface is no longer in front of it: choose something else; contact flag back on. */
        if (Coll_DoorLockAhead((u8 *)t, &off.x, t->rot[1], hit, normal) !=
            2) {
            Leechman_ChooseAction(t);
            t->contactFlags |= 1;
        }
        break;
    case 2:
        /* Piece 2: swap arms. act[3] is the arm: 0 left (motion 12, sound 0x4A), 1 right (motion 13, sound 0x4B). */
        t->act[2] = 1;
        t->act[3] ^= 1;
        Leechman_PlayMotion(t, t->act[3] + 12, 0.0f);
        t->contactFlags &= ~1;
        Sound_StartFromBank((SndOwner *)o, t->act[3] + 0x4A, 1);
        t->timer1 = 0;
        break;
    }
}

/* The Leech Man has been hit: works out the damage and what it does about it.

   What the player sees: your hit lands on the Leech Man with its effect and sometimes a sound. A light hit only shakes
   it. A harder one makes it flinch or knocks it down. The Leech Man does not die: a hit that would kill it knocks it
   down instead, and it gets up again later.
   When the game runs it: from Leechman_Update, in any frame in which the Leech Man has a hit to answer.
   In: t, the Leech Man.
   Out: 0 nothing more to do; 1 a new action was started (Leechman_Update then sets that step's timers); 2 only a
   knock-back or a light hit.

   What it starts, by what the Leech Man was doing:
      grabbing someone (action 2, steps 2 and 3)   early in the grab: the victim is let go, nothing else;
                                                   later: a knock-back
      any other attack, or moving about           a flinch (hurt step 0) for a hit of strength 1, a knock-down
                                                   (hurt step 1) for strength 2
      already hurt or down                         a knock-back

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Leechman_TakeHit(Thing *t) {
    Leechman *grab = (Leechman *)t; /* the same Leech Man, seen as its own part of the record */
    u16 angle; /* the direction the hit came from, counted from the way it faces */
    DrawObjFull *attacker; /* whoever hit it */
    s8 death; /* what the damage did: 0 it lives, 1 or 2 it would have died */

    attacker = Enemy_FindAttacker(t); /* find who did it, and note them as the last to do something to it */
    t->partner = attacker;
    /* The Leech Man was holding on to someone: let go, and tell them the hold is over (grabAnswer 6 is "let go"). */
    if (grab->grabAnswer == 1) {
        grab->grabAnswer = 0;
        ((Leechman *)attacker)->grabAnswer = 6;
    }
    angle = Enemy_GetPlayerAngleFromFacing(t, attacker->kind);
    gHitEffects[t->hitKind](t, 0x1B); /* the effect for this kind of hit on enemy type 0x1B (27), the Leech Man */
    /* One time in three, a sound. */
    if (random_number(1) % 3 == 0) {
        request_spatial_actor_sound_bank12((DrawObjFull *)t, 6, 0);
    }
    /* Damage was done: clear one of the attacker's counters (Player_ClearFrameCounterD2C; what it counts is not known
       yet). */
    if (t->damage > 0) {
        Player_ClearFrameCounterD2C(attacker);
    }
    /* Take the damage off. Enemy_ApplyHitDamage answers 1 when the hit kills it and 2 when its count of hits towards
       a knock-down reaches 1000; the answer goes into its record in the room's list (dead) and counts as the hardest
       hit. If neither, the hardest hit counts as one step lighter. */
    death = Enemy_ApplyHitDamage(t, attacker, 1000);
    if (death == 1) {
        gEnemySets[t->set].dead = 1;
    } else if (death == 2) {
        gEnemySets[t->set].dead = 2;
    }
    if (death != 0) {
        t->hitStrength = 2;
    } else if (t->hitStrength == 2) {
        t->hitStrength = 1;
    }
    /* A hit of strength 0 only shakes it. */
    if (t->hitStrength == 0) {
        return 2;
    }
    /* Offline, its weight (how hard others find it to push it aside) goes back to the usual one for its kind. */
    if (is_session_offline() == 1) {
        t->weight = Actor_GetPushWeight((DrawObjFull *)t);
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    /* It was attacking: its attack can no longer land. */
    if (t->act[0] == LEECHMAN_ACT_ATTACK) {
        t->contactFlags |= 1;
        /* In a grab's first pieces: the victim is told the hold is over and the hit is reported to the other machines.
           Later in the grab: a knock-back. */
        if (t->act[1] == 2 || t->act[1] == 3) {
            if (t->act[2] < 3) {
                if (t->found != NULL) {
                    ((Leechman *)t->found)->grabAnswer = 6;
                }
                Net_ReportHit((DrawObjFull *)t);
                return 0;
            }
            Knockback_StartRandomPair(D_0023A898, (Knock *)grab->hitSlots);
            return 2;
        }
        /* Strength 1: a flinch. Which side, from the hit's direction: 0 or 1. */
        switch (t->hitStrength) {
        case 1:
            grab->hitWhere = ((angle + 0x4000) & 0xFFFFU) >> 15;
            t->act[0] = LEECHMAN_ACT_HURT;
            t->act[1] = 0;
            break;
        /* Strength 2: a knock-down. Which of four ways, from the hit's direction: 0 to 3. */
        case 2:
            grab->hitWhere = ((angle + 0x2000) & 0xFFFFU) >> 14;
            t->act[0] = LEECHMAN_ACT_HURT;
            t->act[1] = 1;
            break;
        default:
            return 0;
        }
    } else if (t->act[0] == LEECHMAN_ACT_HURT) {
        Knockback_StartRandomPair(D_0023A898, (Knock *)grab->hitSlots);
        return 2;
    } else if (t->act[0] == LEECHMAN_ACT_DOWN) {
        Knockback_StartRandomPair(D_0023A898, (Knock *)grab->hitSlots);
        return 2;
    } else {
        /* Moving about or hidden: the same two reactions. */
        switch (t->hitStrength) {
        case 1:
            grab->hitWhere = ((angle + 0x4000) & 0xFFFFU) >> 15;
            t->act[0] = LEECHMAN_ACT_HURT;
            t->act[1] = 0;
            break;
        case 2:
            grab->hitWhere = ((angle + 0x2000) & 0xFFFFU) >> 14;
            t->act[0] = LEECHMAN_ACT_HURT;
            t->act[1] = 1;
            break;
        default:
            return 0;
        }
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
