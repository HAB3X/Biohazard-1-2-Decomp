/* FILE 1 ONLY | game > enemies > leechman > leechman_door_waits_and_damage_f1.c */
/* Leechman (type 27). */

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

/* An actor at a room point (from 0xD0C; File 2: 0xD24). */
typedef struct {
    u8 pad0[VER(0xD0C, 0xD24)];
    f32 point[3];
    Vec3 delta;
    u8 padD24[0xD2E - 0xD24];
    s16 unkD2E;
} RoomPointView;
/* match: s16 ang keeps rot[1] signed (lh, not lhu) in Leechman_StrikeDoor. */
s32 probe_rotated_offset_against_grid(u8 *o, f32 *off, s16 ang, f32 *hit, f32 *normal);


/* Action 1, step 13. Slides into standPos with doorAction 0x29 over a second in room 0x20, then waits two seconds.
   File 1 only. */
void Leechman_UseDoorAction29(DrawObjFull *o) {
    Thing *t = (Thing *)o;
    RoomPointView *v = (RoomPointView *)o;

    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* partners ignore it (0x200); flag 1 is not known yet */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0:
        if (Leechman_IsFacingDoor(o) != 0) {
            t->act[2]++; /* on to the next piece */
            Leechman_PlayMotion(t, 3, 0.0f);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            t->timer1 = 60 / gFrameStep;
            t->doorAction = 0x29;
            Actor_StartDoorModelProgram(o, (u8)t->doorModel);
            v->delta.x = (t->standPos[0] - t->pos[0]) / t->timer1;
            v->delta.y = 0.0f;
            v->delta.z = (t->standPos[2] - t->pos[2]) / t->timer1;
            t->spin[1] = (s16)((s16)t->standHeading - t->rot[1]) / t->timer1;
            v->unkD2E = 0;
        } else {
            Leechman_ChooseAction(t);
        }
        break;
    case 1:
        t->skipRootMotion = 1; /* its animation does not move it this frame */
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
        if (--t->timer1 < 0) {
            Leechman_ChooseAction(t);
        }
        Actor_AdvanceMotionTracks(o, gEnemySpeeds[t->speedRow].speed); /* move the animation on by one frame */
        break;
    }
}

/* Action 1, step 14. Aligns facing a door in lock state 2 and alternates motions 12 and 13 against it.
   File 1 only. */
void Leechman_StrikeDoor(DrawObjFull *o) {
    f32 hit[3];
    f32 normal[3];
    Vec3 off = D_006D6FD8;
    DrawObjFull *target = o->target;
    Thing *t = (Thing *)o;
    RoomPointView *v = (RoomPointView *)o;

    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Leechman_PlayMotion(t, 12, 0.0f);
        t->contactFlags &= ~1;
        Sound_StartFromBank((SndOwner *)o, 0x4A, 1);
        t->act[3] = 0;
        if (probe_rotated_offset_against_grid(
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
        if (target == NULL || !(target->status & 0x20000000)) {
            Leechman_ChooseAction(t);
            break;
        }
        if (--t->timer1 > 0) {
            t->pos[0] += v->delta.x;
            t->pos[2] += v->delta.z;
            t->rot[1] += t->spin[1];
        }
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
        }
        if (probe_rotated_offset_against_grid((u8 *)t, &off.x, t->rot[1], hit, normal) !=
            2) {
            Leechman_ChooseAction(t);
            t->contactFlags |= 1;
        }
        break;
    case 2:
        t->act[2] = 1;
        t->act[3] ^= 1;
        Leechman_PlayMotion(t, t->act[3] + 12, 0.0f);
        t->contactFlags &= ~1;
        Sound_StartFromBank((SndOwner *)o, t->act[3] + 0x4A, 1);
        t->timer1 = 0;
        break;
    }
}

/* Applies hit damage to a leechman, releases or interrupts a grab, and starts its stagger or knockdown reaction.
   File 1 only. */
s32 Leechman_TakeHit(Thing *t) {
    LeechmanGrab *grab = (LeechmanGrab *)t;
    u16 angle;
    DrawObjFull *attacker;
    s8 death;

    attacker = Enemy_FindAttacker(t);
    t->partner = attacker;
    if (grab->grabAnswer == 1) {
        grab->grabAnswer = 0;
        ((LeechmanGrab *)attacker)->grabAnswer = 6;
    }
    angle = Enemy_GetPlayerAngleFromFacing(t, attacker->kind);
    gHitEffects[t->hitKind](t, 0x1B);
    if (random_number(1) % 3 == 0) {
        request_spatial_actor_sound_bank12((DrawObjFull *)t, 6, 0);
    }
    if (t->damage > 0) {
        Player_ClearFrameCounterD2C(attacker);
    }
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
    if (t->hitStrength == 0) {
        return 2;
    }
    if (is_session_offline() == 1) {
        t->weight = Actor_GetPushWeight((DrawObjFull *)t);
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->act[0] == LEECHMAN_ACT_ATTACK) {
        t->contactFlags |= 1;
        if (t->act[1] == 2 || t->act[1] == 3) {
            if (t->act[2] < 3) {
                if (t->found != NULL) {
                    ((LeechmanGrab *)t->found)->grabAnswer = 6;
                }
                Net_ReportHit((DrawObjFull *)t);
                return 0;
            }
            Knockback_StartRandomPair(D_0023A898, (Knock *)grab->hitSlots);
            return 2;
        }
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
    } else if (t->act[0] == LEECHMAN_ACT_HURT) {
        Knockback_StartRandomPair(D_0023A898, (Knock *)grab->hitSlots);
        return 2;
    } else if (t->act[0] == LEECHMAN_ACT_DOWN) {
        Knockback_StartRandomPair(D_0023A898, (Knock *)grab->hitSlots);
        return 2;
    } else {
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
