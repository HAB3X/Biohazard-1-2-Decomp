/* BOTH GAMES | game > enemies > alpha hunter > alpha_hunter_move_action.c */
/* The alpha hunter, MA-124 (enemy type 22): the function that runs action 1, its standing step, its timers and the
   cooldowns of its attacks.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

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

/* Action 1: looks for its target and runs the step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_RunMoveAction(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x18);
    gAlphaHunterMoveSteps[t->act[1]](t);
}

/* Action 1, step 2. Stands and aims its body at the target until its timer runs out, then chooses what to do next. Once
   its wait is over, another move can start first.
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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        AlphaHunter_AimBodyAtTarget(t, 1);
        if (--t->timer1 <= 0) {
            AlphaHunter_ChooseNextAction(t);
        }
        break;
    }
}

/* Action 3, step 9. Goes straight back to action 1, step 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_ResumeChase(void *t) {
    AlphaHunter_StartChase(t);
}

/* Action 7, step 2. Does nothing.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_EntranceStep2(void) {
}

/* Sets the timers a step starts with: steps 0 to 4 of action 1 last a while, and the last three also wait a
   second.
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
    /* File 2: a hit (action 3, step 7) lasts 0x2A frames when it landed somewhere, else 0x24; a new step of action 4
       waits a frame unless the action before was 4 too. */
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
/* Looks for a wall within reach of o, yawOffset to the side of its heading. When there is one, gives its normal and the
   point hit and returns 1.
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

/* Counts down the alpha hunter's two cooldowns.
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
