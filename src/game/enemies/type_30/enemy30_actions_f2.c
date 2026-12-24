/* FILE 2 ONLY | game > enemies > type 30 > enemy30_actions_f2.c */
/* Enemy type 30, not identified. */

#include "common.h"
#include "world_state.h"
#include "enemy_knock.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"
#include "item.h"
#include "options.h"
#include "rwork.h"
#include "sce.h"
#include "object.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "actor_f2.h"
#include "enemy_splash.h"
#include "actor_step.h"
#include "hit_shapes_decls.h"
#include "game_enemies_type_30_file_types.h"
#include "enums/act_type_30.h"
#include "enums/scenario.h"

/* Is event flag n set? (The word is read into a local first: that is the original's operand order.)
   File 2 only. */
static inline s32 FlagTest(u32 *flags, s32 n) {
    u32 w = flags[n >> 5];

    return w & (1 << (n & 0x1F));
}

extern EnemySet gEnemySets[];
extern u8 gFrameStep;
extern void (*D_0071CAF0[])(ActorD *a);
s16 S16_ClampAbs(s16 v, s16 limit);
s32 Enemy_PickTarget(ActorD *a, s32 range);
void Enemy_UpdateTargetRelation(ActorD *t, void *target);
void Char_RotatedDisplacement(ActorD *a);
/* Written this way so it rebuilds the original exactly; the game plays the same. match: no prototype, because the
   callers pass two or three arguments. */
void Enemy30_SetStepTimers();
s32 Enemy30_OnHit(ActorD *a);
void Enemy30_HideInFlaggedRooms(ActorD *a);
/* Written this way so it rebuilds the original exactly; the game plays the same. match: no prototype;
   Enemy_FollowPendingTargetF2 (common_update_f2.c) passes two arguments, Enemy_StepHiddenReturn one. */
void Enemy_ForgetTargets();
void set_action_and_step_keeping_previous(ActorD *a, s32 act, s32 step);
void Actor_SetTrackRestartMarks(ActorF2 *o);
void switch_motion_with_action_blend(ActorF2 *o, s32 a);
s8 Actor_AdvanceMotionTracks(ActorF2 *o, f32 speed);

extern SignedBytes4 D_249B20;

/* Per-frame update of an actor: saves its position and rotation, clears its transient flags, updates its target
   relation and timers, runs the handler of its current action, then moves it by its displacement and records the
   changes for the network.
   File 2 only. */
void Enemy30_UpdateF2(ActorD *a) {
    s32 r;

    *(Vec3 *)a->prevPos = *(Vec3 *)a->pos;
    *(Rot4 *)a->prevRot = *(Rot4 *)a->rot;
    a->moveFlags = 0x14;
    a->unkBBC.byte[1] = 0;
    a->unkC9E = 0;
    a->noHitTimer = 0;
    a->unkC54 = 0;
    a->unkCB0 &= ~0x100;
    Enemy_UpdateTargetRelation(a, a->target);
    Enemy_DecayKnockDown(a);
    if (a->hitPending != 0) {
        r = Enemy30_OnHit(a) & 0xFF;
        if (r != 0) {
            if (r == 1) {
                Enemy30_SetStepTimers(a);
            }
            Enemy_SendChangedMessage(a, 2);
        }
    }
    if (a->hp <= 0) {
        a->unkCB0 |= 0x201;
    } else {
        a->unkCB0 &= ~0x201;
    }
    a->unkC46 = a->unkBB8.byte[3];
    D_0071CAF0[a->act[0]](a);
    Enemy30_HideInFlaggedRooms(a);
    if (a->unkC9E == 0) {
        Char_RotatedDisplacement(a);
    }
    Enemy_RunKnockbacks(a, D_0071CB80, &a->unkCF0);
    Enemy_SendChangedMessage(a, (s8)a->unkC54);
}

/* Moves the actor to its saved position and heading over 20 frames, playing motion 4 (far) or 3 (near), then puts its
   saved action back.
   File 2 only. */
void Enemy30_GlideToSentPoseF2(ActorF2 *o) {
    o->moveFlags = 5;
    o->unkC9E = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->unkCD4 = 0x14;
        o->unkCC8[0] /= o->unkCD4;
        o->unkCC8[1] /= o->unkCD4;
        o->unkCC8[2] /= o->unkCD4;
        o->unkCD8 /= o->unkCD4;
        if (o->unkCE2 != 0) {
            switch_motion_with_action_blend(o, 4);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        } else {
            switch_motion_with_action_blend(o, 3);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        Vec3_Add(o->pos, o->unkCC8, o->pos);
        o->rot[1] = o->rot[1] + o->unkCD8;
        if (--o->unkCD4 <= 0) {
            *(Vec3 *)o->pos = *(Vec3 *)o->unkCBC;
            o->rot[1] = o->unkCD6;
            o->act[0] = o->unkCDA[0];
            o->act[1] = o->unkCDA[1];
            o->act[2] = o->unkCDA[2];
            o->act[3] = o->unkCDA[3];
            o->timer0 = o->unkCDE;
            o->timer1 = o->unkCE0;
        }
        break;
    }
}

/* State handler for a hidden enemy that comes back for its target: step 0 hides it with no health and clears its set's
   byte 0x2A, step 1 waits for byte 0xC48 and then gives it full health, and step 2 counts down the timer at 0xE and
   goes to action 2 step 2 when it can pick a target in a usable state, else to action 1.
   File 2 only. */
void Enemy_StepHiddenReturn(ActorD *a) {
    ActorD *t = a->target;
    s16 left;
    u8 slot;

    if (t != NULL) {
        a->unkBBC.byte[1] = 1;
        a->unkC9E = 1;
        a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        a->unkCB0 |= 0x301;
        switch (a->act[1]) {
        case 0:
            a->act[1]++;
            a->visible = 0; /* not drawn */
            a->hp = 0; /* no health left */
            Enemy_ForgetTargets(a);
            a->unkC48 = 0;
            slot = a->set;
            gEnemySets[slot].hiddenStep = 0;
            Enemy_SendChangedMessage(a, 0x32, slot);
            break;
        case 1:
            if (a->unkC48 != 0) {
                a->act[1]++;
                a->hp = a->maxHp;
                Enemy_SendChangedMessage(a, 8);
            }
            break;
        case 2:
            left = a->timer1 - 1;
            a->timer1 = left;
            if (left < 0) {
                if (Enemy_PickTarget(a, 0xFA) != 0) {
                    if (t != NULL && !(t->unkBB8.word & 0x8DC8)) {
                        set_action_and_step_keeping_previous(a, 2, 2);
                        break;
                    }
                }
                set_action_and_step_keeping_previous(a, 1, 0);
            }
            break;
        }
    }
}

/* Remembers the current action and step, enters action 1 and picks the next step: 1 or 3 after step 2, otherwise one of
   four ids from a table.
   File 2 only. */
void pick_random_step(ActorD *a) {
    SignedBytes4 steps = D_249B20;

    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = 1;
    a->act[2] = 0;
    a->act[3] = 0;
    if (a->act[1] == 2) {
        if (random_number(1) & 1) {
            a->act[1] = 1;
        } else {
            a->act[1] = 3;
        }
    } else {
        a->act[1] = steps.v[random_number(1) & 3];
    }
    Enemy30_SetStepTimers(a);
    a->unkC54 = 1;
}

/* Seeds the fourth action byte for the current action: 0 or 1 at random for action 1 step 6, a distance class (0 to 2)
   for action 2 step 0, the low nibbles of bytes 0xD24 and 0xD25 for action 2 step 1, and 0 to 7 at random for action 4
   steps 3 and 7.
   File 2 only. */
void seed_actor_variant(ActorD *a) {
    if (a->act[0] == 1) {
        switch (a->act[1]) {
        case 6:
            a->act[3] = random_number(1) & 1;
            break;
        }
    } else if (a->act[0] == TYPE_30_ACT_ATTACK) {
        if (a->act[1] == 0) {
            if (a->unkBEC < 100.0f) {
                a->act[3] = 0;
            } else if (a->unkBEC < 200.0f) {
                a->act[3] = 1;
            } else {
                a->act[3] = 2;
            }
        } else if (a->act[1] == 1) {
            a->act[3] = ((a->unkD24 & 0xF) << 4) | (a->unkD25 & 0xF);
        }
    } else if (a->act[0] == TYPE_30_ACT_DIE) {
        if (a->act[1] == 3 || a->act[1] == 7) {
            a->act[3] = random_number(1) & 7;
        }
    }
}

/* Turns the actor toward `yaw` by a clamped amount, with a sideways yaw bias that swings back and forth: a countdown
   flips its direction each time it runs out.
   File 2 only. */
void update_swinging_turn(ActorD *a, s16 yaw, s16 turn) {
    s16 limit = turn / 120 * gFrameStep - 1;
    s32 bias;
    s16 left;
    s16 aim;

    left = a->timer2 - 1;
    a->timer2 = left;
    if (left < 0) {
        a->unkC55 ^= 1;
        a->timer2 = 0x78 / gFrameStep;
    }
    aim = yaw + a->rot[1];
    if (a->unkC55 & 1) {
        bias = limit;
    } else {
        bias = -limit;
    }
    a->unk9A += bias;
    a->rot[1] += S16_ClampAbs(aim + a->unk9A - a->rot[1], limit);
}

/* The same check as Licker_HideInFlaggedRooms, kept by another unit of the original program.
   File 2 only. */
void Enemy30_HideInFlaggedRooms(ActorD *a) {
    u16 room = gOptions.scenario;

    if (room < SCENARIO_SHOWDOWN_1 || room > SCENARIO_SHOWDOWN_3) {
        return;
    }
    if (FlagTest(gWorldState.flagBanks[6], gOptions.room)) {
        a->visible = 0; /* not drawn */
    }
}
