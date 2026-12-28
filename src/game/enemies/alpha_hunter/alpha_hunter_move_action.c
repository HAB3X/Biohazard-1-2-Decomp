/* BOTH GAMES | game > enemies > alpha hunter > alpha_hunter_move_action.c */
/* The alpha hunter, MA-124 (enemy type 22): the function that runs action 1, its standing step, its timers and the
   cooldowns of its attacks.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count frames, 30 a second in play. A time written as N / gFrameStep is N 60ths of a second (gFrameStep is 2
   at 30 frames a second): 0x3C / gFrameStep is 1 second. Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "alpha_hunter.h"
#include "enemy_update.h"
#include "gamma_hunter_f1.h"
#include "surface_decls.h"
#include "gamma_hunter.h"
#include "game_enemies_alpha_hunter_decls.h"
#include "enums/act_alpha_hunter.h"

extern u8 gFrameStep;               /* frames per game frame */
extern u8 *gHunterWork;              /* the hunter's work block */

s32 AlphaHunter_TryStartAttack(Thing *t);
f32 func_3400C0(s32 angle);
f32 func_340100(s32 angle);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void AlphaHunter_ChangeMotion(Thing *t, s32 motion);

/* Action 1 (moving): first updates how interested the hunter is in each player and NPC, from what it sees: how far it
   sees, how wide its view is, and how near someone must be to be sensed outside the view (its sight range, sight
   angle and a third distance from its enemy set; 24, 0x18, is passed on as well). Then it runs its moving step, so
   the player sees it idle, roam, chase or hop.
   Runs every frame it is in action 1 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_RunMoveAction(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x18);
    gAlphaHunterMoveSteps[t->act[1]](t);
}

/* Action 1, step 2. Stands (motion 0) and aims its body at the target until its timer runs out, then chooses what to
   do next. Once its short wait (unkC, frames) is over it tries to start an attack each frame
   (AlphaHunter_TryStartAttack).
   Runs every frame it is in that step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_StandAndAim(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        AlphaHunter_ChangeMotion(t, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        AlphaHunter_AimBodyAtTarget(t, 0);
        break;
    case 1:
        if (*(s16 *)t->unkC != 0) {
            if (--*(s16 *)t->unkC <= 0) {
                *(s16 *)t->unkC = 0;
            }
        } else if (AlphaHunter_TryStartAttack(t)) {
            AlphaHunter_AimBodyAtTarget(t, 0);
            break;
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        AlphaHunter_AimBodyAtTarget(t, 1);
        if (--t->timer1 <= 0) {
            AlphaHunter_ChooseNextAction(t);
        }
        break;
    }
}

/* Action 3, step 9. Goes straight back to the chase (action 1, step 3); the player sees the hunter come at them again
   after a hit. Runs in the frame it reaches that step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_ResumeChase(void *t) {
    AlphaHunter_StartChase(t);
}

/* Action 7, step 2. Does nothing: that way of coming into the room has no code, so a hunter sent here simply stays as
   it is.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_EntranceStep2(void) {
}

/* Sets the timers a step starts with (timer1: how long the step lasts; timer0: a short wait before it may attack).
   Every change of step calls it (AlphaHunter_ChangeAction, AlphaHunter_StartChase, AlphaHunter_StartIdleOrRoam and
   the choosers). For action 1:
        0 idle      a random wait from one of the game's tables (Enemy_RandomWaitFrames)
        1 roam      2 to 5 seconds, at random
        2 stand     1 to 4 seconds, at random; waits 1 second before it may attack
        3 chase     2 seconds; waits 1 second
        4 approach  6 seconds; waits 1 second
   Every other step starts with both timers 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_SetStepTimers(Thing *t) {
    t->timer1 = 0;
    t->timer0 = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->timer1 = Enemy_RandomWaitFrames();
            break;
        case 1:
            t->timer1 = ((random_number(1) & 3) * 60 + 0x78) / gFrameStep;
            break;
        case 2:
            t->timer0 = 0x3C / gFrameStep;
            t->timer1 = ((random_number(1) & 3) * 60 + 0x3C) / gFrameStep;
            break;
        case 3:
            t->timer0 = 0x3C / gFrameStep;
            t->timer1 = 0x78 / gFrameStep;
            break;
        case 4:
            t->timer0 = 0x3C / gFrameStep;
            t->timer1 = 0x168 / gFrameStep;
            break;
        }
        break;
#ifdef VERSION_F2
    /* File 2 also: hurt step 7 lasts 42 frames (1.4 seconds) when the hit landed in the special place (hitWhere not 0),
       else 36 (1.2 seconds); a new step of action 4 (down) waits a frame unless the action before was 4 too. */
    case ALPHA_HUNTER_ACT_RUN_ATTACK_ACTION_F2:
        break;
    case ALPHA_HUNTER_ACT_RUN_HURT_ACTION_F2:
        switch (t->act[1]) {
        case 7:
            if (t->hitWhere != 0) {
                t->timer1 = 0x2A;
            } else {
                t->timer1 = 0x24;
            }
            break;
        }
        break;
    case ALPHA_HUNTER_ACT_RUN_DOWN_ACTION_F2:
        switch (t->act[1]) {
        case 0:
        case 2:
        case 4:
            if (t->prevAct[0] != 4) {
                t->timer0 = 1;
            }
            break;
        case 1:
        case 3:
            if (t->prevAct[0] != 4) {
                t->timer0 = 1;
            }
            break;
        }
        break;
    case ALPHA_HUNTER_ACT_RUN_HIDDEN_ACTION_F2:
        break;
#else
    case ALPHA_HUNTER_ACT_RUN_ATTACK_ACTION:
    case ALPHA_HUNTER_ACT_RUN_HURT_ACTION:
    case ALPHA_HUNTER_ACT_RUN_DOWN_ACTION:
    case ALPHA_HUNTER_ACT_RUN_HIDDEN_ACTION:
        break;
#endif
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/alpha_hunter/alpha_hunter_steps_f2.c. */
/* Looks for a wall within reach (game units) of o along a line yawOffset off its heading (angles: 65536 a full turn;
   -0x8000 looks straight behind). When there is one, gives the direction the wall faces (its normal) and the point hit,
   and returns 1; else 0. What counts as a wall is set by the collision switches 0x20FFFF (what each switch stands for
   is not known yet). AlphaHunter_StaggerFromHit calls it.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in alpha_hunter_steps_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
s32 AlphaHunter_ProbeForWall(DrawObjFull *o, f32 *normalOut, f32 *hitOut, s16 yawOffset, f32 reach) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    s16 yaw;

    yaw = o->rot[1] + yawOffset;
    to[0] = reach * func_3400C0(yaw);
    to[2] = reach * func_340100(yaw);
    to[1] = 0;
    Vec3_Add(to, to, o->pos);
    if (Grid_ShortenSegment(
            o->pos, to, hit, normal, 0x20FFFF, 0, &kind) != 0) {
        *(Vec3 *)normalOut = *(Vec3 *)normal;
        *(Vec3 *)hitOut = *(Vec3 *)hit;
        return 1;
    }
    return 0;
}

/* Counts down, by one each frame, the hunter's two attack waits: the mid-range wait (after a 150-unit
   attack) and the second wait (after the tracking attack). They sit next to each other 0x5C bytes into the hunter's
   work record (gHunterWork, part of its own record). AlphaHunter_Update calls it every frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_CountDownCooldowns(void) {
    u16 i;

    for (i = 0; i < 2; i++) {
        s16 *c = (s16 *)(gHunterWork + i * 2 + 0x5C);

        if (*c > 0) {
            *c = *c - 1;
        }
    }
}

/* Actions 6, 8 and 9. Do nothing.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_UnusedAction(void) {
}
