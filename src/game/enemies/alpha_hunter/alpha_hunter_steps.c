/* BOTH GAMES | game > enemies > alpha hunter > alpha_hunter_steps.c */
/* The alpha hunter, MA-124 (enemy type 22), both games: steps of its move, turn, hurt and down actions (idling, the
   end of a turn, recoil, getting up, being knocked down) and the choice of the hurt and down steps.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "alpha_hunter.h"
#include "actor_step.h"
#include "enemy_update.h"
#include "gamma_hunter_f1.h"
#include "gamma_hunter.h"
#include "regis_licker.h"
#ifdef VERSION_F2
#define AlphaHunter_ChangeMotion \
    AlphaHunter_ChangeMotionF2
#endif
void AlphaHunter_ChangeMotion(Thing *t, s32 motion);
void Enemy_UpdateChaseGoal(Thing *t, s32 a);
void AlphaHunter_TurnTowardPoint(Thing *t, void *pos, s32 limit);
u8 Enemy_TurnBy(Actor *t, s16 diff, s16 step);

/* Step 10 of action 1: starts motion 0x18, then runs the actor's idle animation, its delayed reaction to a target
   and its effect timer.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_WaitAndWatch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->timer1 = Enemy_RandomWaitFrames();
        AlphaHunter_ChangeMotion(t, 0x18);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        AlphaHunter_IdleWatchForTarget(t);
        Enemy_DripBlood(t, &t->pickup);
        break;
    }
}

/* Starts motion 2 while keeping the actor's chase goal on its target, and keeps it up each frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_RunAfterTarget(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Enemy_UpdateChaseGoal(t, 0);
        AlphaHunter_ChangeMotion(t, 2);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        Enemy_UpdateChaseGoal(t, 1);
        AlphaHunter_TurnTowardPoint(t, t->goalPos, 0x200);
        Enemy_DripBlood(t, &t->pickup);
        break;
    }
}

/* Step 9 of action 1: plays motion 6, then chooses its next action when the motion ends.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_PlayMotion6ThenChoose(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        AlphaHunter_ChangeMotion(t, 6);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            AlphaHunter_ChooseNextAction(t);
        }
        Enemy_DripBlood(t, &t->pickup);
        break;
    }
}

/* Action 2, step 2: the attack the alpha hunter picks at 200 game units when it or its target is low on health. It
   swings (animation 0x14), turning to follow its target (up to 0x200, about 3 degrees, a frame) for the first 128
   frames of the animation, and chooses its next action when the swing ends. It takes part in hits and collision only
   during the swing.

   Runs every frame of that attack; you see the hunter swing while it keeps turning to you. Name: worked out from what
   it does (it turns to follow the target).

   How the games differ: File 2 has its own, AlphaHunter_TrackingAttackF2.

   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_TrackingAttack(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->parts[33] &= 0xFE;
        AlphaHunter_ChangeMotion(t, 0x14);
        break;
    case 1:
        if (t->layers[0].frame <= 128.0f) {
            Enemy_TurnBy(&t->actor, t->targetAngle, 0x200);
        }
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            AlphaHunter_ChooseNextAction(t);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/alpha_hunter/alpha_hunter_steps_f2.c. */
/* Action 3 (hurt), the step after the stagger: plays the recoil motion 0xA or 0xB that AlphaHunter_StaggerFromHit
   picked, then goes to action 4 if dead and back to chasing its target if not.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in alpha_hunter_steps_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_RecoilThenRecoverOrDie(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        AlphaHunter_ChangeMotion(
            t, t->timer2 == 1 ? 0xA : 0xB);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            if (t->hp <= 0) {
                AlphaHunter_ChangeAction(t, 4, 0);
            } else {
                AlphaHunter_StartChase(t);
            }
        }
        break;
    }
}

/* Plays motions 0xF and 0x10 (the second replaces the first at once) with the counters cleared, then returns the
   actor to action 1, step 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_GetUpPosture2(Thing *t) {
    t->enemyFlags |= 1;
    t->moveFlags = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 2;
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        AlphaHunter_ChangeMotion(t, 0xF);
        AlphaHunter_ChangeMotion(t, 0x10);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->posture = 0;
            AlphaHunter_ChangeAction(t, 1, 0);
        }
        break;
    }
}

/* The same with motions 0xE and 0x11, with posture 1 instead of 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_GetUpPosture1(Thing *t) {
    t->enemyFlags |= 1;
    t->moveFlags = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 1;
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        AlphaHunter_ChangeMotion(t, 0xE);
        AlphaHunter_ChangeMotion(t, 0x11);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->posture = 0;
            AlphaHunter_ChangeAction(t, 1, 0);
        }
        break;
    }
}

/* Starts motion 0x1D, then goes to action 4: step 4 when a flag byte of its enemy set is 1, else step 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_KnockedDown(Thing *t) {
    t->enemyFlags |= 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        AlphaHunter_ChangeMotion(t, 0x1D);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (gEnemySets[t->set].respawn == 1) {
                AlphaHunter_ChangeAction(t, 4, 4);
            } else {
                AlphaHunter_ChangeAction(t, 4, 2);
            }
        }
        break;
    }
}

/* Puts the actor in action 3: step 3 when it is in the air, else the kind of hit. A hit of kind 2 also sets
   its posture by the side it came from, and returns 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 AlphaHunter_StartHurt(Thing *t) {
    s32 r;

    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    r = 0;
    if (t->noFloor != 0) {
        t->act[1] = 3;
    } else {
        switch (t->hitStrength) {
        case 0:
            t->act[1] = 0;
            break;
        case 1:
            t->act[1] = 1;
            break;
        case 2:
            t->act[1] = 2;
            if (t->hitWhere == 0) {
                t->posture = 2;
            } else {
                t->posture = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

/* Puts the actor in action 4 and picks its substate from its health and its saved state.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_StartDown(Thing *t) {
    t->act[0] = 4;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->posture == 1) {
        if (t->hp <= 0) {
            if (gEnemySets[t->set].respawn == 1) {
                t->act[1] = 4;
            } else {
                t->act[1] = 2;
            }
        } else {
            t->act[1] = 3;
        }
    } else {
        if (t->hp <= 0) {
            if (gEnemySets[t->set].respawn == 1) {
                t->act[1] = 4;
            } else {
                t->act[1] = 0;
            }
        } else {
            t->act[1] = 1;
        }
    }
}

/* Sets a wait and starts one of two idle motions at random.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_Idle(Thing *t) {
    u16 r;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->timer1 = Enemy_RandomWaitFrames();
        r = random_number(1);
        AlphaHunter_ChangeMotion(t, (r & 1) ? 0 : 0x18);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        AlphaHunter_IdleWatchForTarget(t);
        Enemy_DripBlood(t, &t->pickup);
        break;
    }
}
