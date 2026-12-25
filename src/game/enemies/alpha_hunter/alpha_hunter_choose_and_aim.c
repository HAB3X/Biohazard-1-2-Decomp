/* BOTH GAMES | game > enemies > alpha hunter > alpha_hunter_choose_and_aim.c */
/* The alpha hunter, MA-124 (enemy type 22): choosing its next step, changing its motion, and aiming and turning at its
   target.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "alpha_hunter.h"
#include "actor_steps_f2.h"
#include "regis_licker.h"
#include "game_enemies_alpha_hunter_file_types.h"
#include "avatar_scene_f1_decls.h"
#include "enums/act_alpha_hunter.h"


extern WorkC *gHunterWork;
s32 AlphaHunter_TryStartAttack(Thing *t);
void AlphaHunter_StepAimJoints(Thing *t, s16 *v);
void Enemy_StartMotion(Thing *t, s16 motion, f32 start,
    f32 blend);

/* Starts action 1 at step 1 (roam) or, one time in four, step 0 (idle), and tells the other players. In File 2 an enemy
   that another machine runs always idles.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_StartIdleOrRoam(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
#ifdef VERSION_F2
    if (!Enemy_IsRunByThisMachine(t)) {
        t->act[0] = ALPHA_HUNTER_ACT_RUN_MOVE_ACTION_F2;
        t->act[1] = 0;
        AlphaHunter_SetStepTimers(t);
        return;
    }
#endif
    if (random_number(1) & 3) {
        t->nextStep = 1;
    } else {
        t->nextStep = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    AlphaHunter_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* NOT USED BY FILE 2: its own is in game/enemies/alpha_hunter/alpha_hunter_choose_action_f2.c. */
/* With a target: idles or roams when its interest in the target is under 250; else, unless something else starts first,
   goes for it (action 1, step 3).
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in alpha_hunter_choose_action_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_ChooseNextAction(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->interest[(u8)t->targetIsNpc][t->targetIndex] <= 249) {
        AlphaHunter_StartIdleOrRoam(t);
        return;
    }
    if (AlphaHunter_TryStartAttack(t) == 0) {
        t->act[0] = 1;
        t->act[1] = 3;
        AlphaHunter_SetStepTimers(t);
        t->tellOthers = 1; /* (online) tell the other players' machines */
    }
}

/* Starts motion: blend 10 (0 when idle, 5 for action 1) per game frame; the same motion just
   runs on.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_ChangeMotion(Thing *t, s32 motion) {
    f32 blend = 10.0f * (f32)(u32)gFrameStep;
    s16 cur = t->motion;

    if (cur != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        } else if (t->act[0] == 1) {
            blend = 5.0f * (f32)(u32)gFrameStep;
        }
        Enemy_StartMotion(t, motion, 0.0f, blend);
    } else {
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    }
}

/* Starts action act at step, keeps the old pair and tells the other players (event 0x20 for action 10, else
   1).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_ChangeAction(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    AlphaHunter_SetStepTimers(t);
    if ((u8)act == 10) {
        t->tellOthers = 0x20;
    } else {
        t->tellOthers = 1; /* (online) tell the other players' machines */
    }
}

/* Starts motion with no blend (straight into the new pose); the same motion just runs on.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_ChangeMotionNoBlend(Thing *t, s32 motion) {
    if (t->motion != motion) {
        Enemy_StartMotion(t, motion, 0.0f, 0.0f);
    } else {
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    }
}

/* Clears the work block: not running, and all its angles 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_ClearAim(void) {
    gHunterWork->unk4C[0] = gHunterWork->unk4C[1] = gHunterWork->unk4C[2] = gHunterWork->unk4C[3] =
        gHunterWork->unk4C[4] = gHunterWork->unk4C[5] = gHunterWork->unk46[0] = gHunterWork->unk46[1] =
            gHunterWork->unk46[2] = gHunterWork->unk40 = 0;
}

/* Aims t's work block at its target when it has one near (under 2000) and ahead (within
   0x6000), else straight; starts the aiming (state 8) when it is not running.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_AimBodyAtTarget(Thing *t, s32 aim) {
    s16 v[4];
    void *p = t->target;
    s32 ok;

    if (aim != 0) {
        if (p == NULL || !(t->targetDist < 2000.0f) || t->targetAngle > 0x5FFF || t->targetAngle < -0x5FFF) {
            gHunterWork->unk40 = 0;
            ok = 0;
        } else {
            ok = 1;
        }
    } else {
        ok = 0;
    }
    if (ok) {
        gHunterWork->unk4C[3] = 0x1200;
        gHunterWork->unk4C[0] = 0x1200;
        gHunterWork->unk4C[4] = t->targetAngle;
        gHunterWork->unk4C[5] = 0;
    } else {
        gHunterWork->unk4C[3] = 0x1200;
        gHunterWork->unk4C[0] = 0x1200;
        gHunterWork->unk4C[4] = 0;
        gHunterWork->unk4C[5] = 0;
        gHunterWork->unk40 = 0;
    }
    if (gHunterWork->unk40 == 0) {
        gHunterWork->unk44 = 8;
        gHunterWork->unk40 = 1;
    }
    v[0] = gHunterWork->unk4C[3];
    v[1] = gHunterWork->unk4C[4];
    v[2] = gHunterWork->unk4C[5];
    AlphaHunter_StepAimJoints(t, v);
}

/* Turns t toward the point `to` by at most step.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_TurnTowardPoint(Thing *t, f32 *to, s16 step) {
    s16 d = Geom_HeadingTo(t->pos, to) - t->rot[1];

    if (d <= step && d >= -step) {
        t->rot[1] += d;
    } else if (d > 0) {
        t->rot[1] += step;
    } else {
        t->rot[1] -= step;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/alpha_hunter/alpha_hunter_steps_f2.c. */
/* Goes for its target: action 1, step 3.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in alpha_hunter_steps_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_StartChase(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    t->act[0] = 1;
    t->act[1] = 3;
    AlphaHunter_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Starts action 3 for a strong hit: step 7 in the air, else step 5, 6 or 2 by the kind of hit. Its posture
   becomes 1, or 2 for steps 6 and 2 when the flag that makes it fall is clear.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_StartStrongHurt(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->noFloor != 0) {
        t->act[1] = 7;
        t->posture = 1;
    } else {
        switch (t->hitStrength) {
        case 0:
            t->act[1] = 5;
            t->posture = 1;
            break;
        case 1:
            t->act[1] = 6;
            if (t->hitWhere == 0) {
                t->posture = 2;
            } else {
                t->posture = 1;
            }
            break;
        case 2:
            t->act[1] = 2;
            if (t->hitWhere == 0) {
                t->posture = 2;
            } else {
                t->posture = 1;
            }
            break;
        }
    }
}

/* Whether t is in action 3 at step 2, 4, 5, 6 or 7.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 AlphaHunter_IsInStrongHurt(Thing *t) {
    if (t->act[0] != 3) {
        return 0;
    }
    if (t->act[1] == 2) {
        return 1;
    }
    if (t->act[1] == 4) {
        return 1;
    }
    if (t->act[1] == 5) {
        return 1;
    }
    if (t->act[1] == 6) {
        return 1;
    }
    return t->act[1] == 7;
}

/* Whether t is in action 4 at step 0 or 2, the steps it takes when it has no health left.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 AlphaHunter_IsDead(Thing *t) {
    if (t->act[0] != 4) {
        return 0;
    }
    if (t->act[1] == 0) {
        return 1;
    }
    return t->act[1] == 2;
}

/* Whether t, in action 4, is past frame 56 of motion 0x10 (step 1) or frame 50 of motion 0x11
   (step 3).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 AlphaHunter_IsGettingUpLate(Thing *t) {
    if (t->act[0] != 4) {
        return 0;
    }
    if (t->act[1] == 1) {
        if (t->motion == 0x10 && !(t->layers[0].frame < 56.0f)) {
            return 1;
        }
    } else if (t->act[1] == 3) {
        if (t->motion == 0x11 && !(t->layers[0].frame < 50.0f)) {
            return 1;
        }
    }
    return 0;
}
