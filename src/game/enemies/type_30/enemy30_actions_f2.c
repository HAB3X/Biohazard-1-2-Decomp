/* FILE 2 ONLY | game > enemies > type 30 > enemy30_actions_f2.c */
/* Enemy type 30 (probably the small creatures the G mutant lets loose), File 2: its frame, its online slide, its
   return from hiding, and File 2's own copies of its step picking and swinging turn.

   Games: File 2 only.
   Versions: Japanese. */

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

/* Answers whether flag n of a block of flags is on: the flags are kept 32 to a word, so flag n is in word n / 32,
   at mark n % 32 (n >> 5 and n & 0x1F in the code). Called by Enemy30_HideInFlaggedRooms.
   Code note: the word is read into w first, in the original's order; the game plays the same.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline s32 FlagTest(u32 *flags, s32 n) {
    u32 w = flags[n >> 5];

    return w & (1 << (n & 0x1F));
}

extern EnemySet gEnemySets[];
extern u8 gFrameStep;
extern void (*gEnemy30ActionsF2[])(ActorD *a);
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
   Enemy_FollowPendingTargetF2 (common_update_f2.c) passes two arguments, Enemy30_ComeBackF2 one. */
void Enemy_ForgetTargets();
void set_action_and_step_keeping_previous(ActorD *a, s32 act, s32 step);
void Actor_SetTrackRestartMarks(ActorF2 *o);
void switch_motion_with_action_blend(ActorF2 *o, s32 a);
s8 Actor_AdvanceMotionTracks(ActorF2 *o, f32 speed);

extern SignedBytes4 D_249B20;

/* Runs one frame of enemy type 30 in File 2: what the game does for it before and after its action.
   Runs every frame for each such enemy, from File 2's enemy update table (update_slots_f2.c); everything you see it do
   starts here. In: a, the enemy. Out: nothing.
   The steps: keep last frame's place and turn; clear this frame's marks (movement marks 0x14: nothing can hit it, and
   0x10, not known yet; noFloor, skipRootMotion, noHitTimer and tellOthers to 0; the 0x100 enemy mark off); update how
   it stands to its target and let its knock-down count fade; take a hit that landed (Enemy30_OnHit), telling the
   other players; when it has no health, players' aim and partners skip it (enemy marks 0x201); keep a copy of how it
   is lined up (floor, wall or ceiling); run its current action (gEnemy30ActionsF2); hide it in rooms whose event flag
   says so; move it as its animation says; run its knock-backs; and tell the other players what changed.
   File 2's record keeps these fields under older numbered names: unkBBC.byte[1] is noFloor (0xBBD), unkC9E
   skipRootMotion, unkC54 tellOthers, unkCB0 enemyFlags, unkBB8.byte[3] how it is lined up (0xBBB) and unkC46 its
   copy.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy30_UpdateF2(ActorD *a) {
    s32 r;

    *(Vec3 *)a->prevPos = *(Vec3 *)a->pos;
    *(Rot4 *)a->prevRot = *(Rot4 *)a->rot;
    a->moveFlags = 0x14; /* this frame's move marks start afresh: nothing can hit it (4) and 0x10 (not known yet) */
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
    gEnemy30ActionsF2[a->act[0]](a);
    Enemy30_HideInFlaggedRooms(a);
    if (a->unkC9E == 0) {
        Char_RotatedDisplacement(a);
    }
    Enemy_RunKnockbacks(a, D_0071CB80, &a->unkCF0);
    Enemy_SendChangedMessage(a, (s8)a->unkC54);
}

/* Action 1, step 8 (online): the enemy slides over 20 frames (two thirds of a second) to the place and heading another
   player's machine sent, walking (animation 3) or, more than 200 game units away, running (4); then it takes up the
   action sent with it.
   Runs every frame it is in that step (File 2's step table); you see it glide into place. In: o, the enemy. Out:
   nothing.
   File 2's record keeps the slide's fields under older numbered names: unkCC8 is slideStep, unkCD4 slideTime, unkCD8
   slideTurn, unkCE2 slideRun (1 when the place is far), unkCBC slideEnd, unkCD6 slideHeading, unkCDA slideAct,
   unkCDE and unkCE0 the two timers sent.
   Name: worked out from what it does.

   How the games differ: File 1's copy is Enemy30_GlideToSentPose (enemy30_glide_shrink_and_turn.c).

   Games: File 2 only.
   Versions: Japanese. */
void Enemy30_GlideToSentPoseF2(ActorF2 *o) {
    o->moveFlags = 5; /* for this frame: walls do not stop it (1) and nothing can hit it (4) */
    o->unkC9E = 1; /* skipRootMotion: its animation does not move it this frame */
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->unkCD4 = 0x14; /* 20 frames */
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

/* Action 5: the enemy waits hidden, without health, to come back, then goes for someone or stands. Nothing happens
   at all while it has no target.
   Runs every frame in action 5 (File 2's action table). In: a, the enemy. Out: nothing.
   Every frame (with a target): it is not put on the floor (unkBBC.byte[1], noFloor), its animation does not move it
   (unkC9E, skipRootMotion), nothing can hit it, and the players' aim and partners skip it (enemy marks 0x301 in
   unkCB0, enemyFlags; what the 0x100 mark does is not known yet).
        step 0  hide it with no health, clear "entered" (unkC48) and its set's hidden step, and tell the others
                (message 0x32)
        step 1  wait for "entered" (0xC48, see Type30Flight in flight.c), then give it full health
        step 2  when timer1 runs out: with a target it can go for, jump at it and latch on (action 2, step 2); else
                stand (action 1). "Can go for": none of the marks 0x8DC8 of the target's status (unkBB8.word) is on
                (which states those marks are has not been checked)
   Name: worked out from what it does.

   How the games differ: File 1's copy is Enemy30_ComeBack (enemy30_glide_shrink_and_turn.c).

   Games: File 2 only.
   Versions: Japanese. */
void Enemy30_ComeBackF2(ActorD *a) {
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

/* Picks the enemy's next step of action 1 (moving about) and starts it, keeping the old action and step (in
   unkBFC and unkBFD, prevAct): after step 2, step 1 or 3 at random; after any other, one of four from the table
   D_249B20.
   Runs when a step of action 1 ends (Enemy30_Idle, Enemy30_IdleTwoPart, Enemy30_Roam and
   choose_approach_or_contact_step). In: a, the enemy. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 1's copy is in enemy30_glide_shrink_and_turn.c.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy30_PickRandomStep(ActorD *a) {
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

/* Sets the spare number of the enemy's new step (act[3]): 0 or 1 at random in action 1, step 6; for the leap (action
   2, step 0), how far the target is (unkBEC, targetDist: 0 under 100 game units, 1 under 200, 2 further); for holding
   on (action 2, step 1), where it clings, as two numbers from 0 to 15 packed in one (the target's kind plus one, the
   byte at 0xD24, times 16, plus its place, the byte at 0xD25); 0 to 7 at random when it dies (action 4, steps 3 and
   7).

   Runs as each new step starts, from Enemy30_SetStepTimers. In: a, the enemy. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy30_PickActionDetail(ActorD *a) {
    if (a->act[0] == 1) {
        switch (a->act[1]) {
        case 6:
            a->act[3] = random_number(1) & 1;
            break;
        }
    } else if (a->act[0] == TYPE_30_ACT_ATTACK) {
        if (a->act[1] == 0) {
            if (a->targetDist < 100.0f) {
                a->act[3] = 0;
            } else if (a->targetDist < 200.0f) {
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

/* Turns the enemy towards a direction, swinging from side to side as it goes; a count flips the swing's side each time
   it runs out.

    In: a, the enemy; yaw, the direction to turn to, from its heading; turn, how fast it may turn. Out: nothing.
   It turns by at most limit a frame: turn / 120 times gFrameStep, less 1. The side flips each time timer2 runs out
   (every 2 seconds: 0x78, 120 sixtieths); the swing builds up in unk9A, the field others call turnStep, and the side
   is the lowest mark of unkC55 (unkC37 in File 1).
   Called by Enemy30_ChaseTurn and Enemy30_Roam; you see it weave as it runs.
   Name: worked out from what it does.

   How the games differ: File 1's copy is in enemy30_glide_shrink_and_turn.c.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy30_SwingTurn(ActorD *a, s16 yaw, s16 turn) {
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

/* Hides the enemy in rooms whose event flag says so, only in the three Showdown scenarios (21 to 23): there, when the
   event flag numbered as the room (in gWorldState.flagBanks[6], the event flags) is on, it is not drawn. The same check
   as Licker_HideInFlaggedRooms, in a second copy the original program keeps for type 30. The local named room holds
   the scenario.

   Runs every frame, from Enemy30_UpdateF2. In: a, the enemy. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy30_HideInFlaggedRooms(ActorD *a) {
    u16 room = gOptions.scenario;

    if (room < SCENARIO_SHOWDOWN_1 || room > SCENARIO_SHOWDOWN_3) {
        return;
    }
    if (FlagTest(gWorldState.flagBanks[6], gOptions.room)) {
        a->visible = 0; /* not drawn */
    }
}
