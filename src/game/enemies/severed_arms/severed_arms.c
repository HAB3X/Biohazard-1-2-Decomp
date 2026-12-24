/* BOTH GAMES | game > enemies > severed arms > severed_arms.c */
/* Pair of severed arms (type 59). */

#include "common.h"
#include "severed_arms.h"
#include "ver.h"
#include "enemy_update.h"
#include "game_enemies_severed_arms_decls.h"
#include "enums/act_severed_arms.h"

void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, u8 b);
s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed);

typedef struct {
    u8 pad[0x10];
    s16 timer;
} SeveredTimerView;

/* Hides the actor, sets its flags and byte 0x32 to 0xFF, then runs the handler for its current phase.
   Both games. */
void SeveredArms_HiddenIdleStep(Thing *t) {
    t->noHitTimer = 0xFF; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    t->visible = 0; /* not drawn */
    D_0023B270[t->act[2]](t);
}

/* Moves to the next phase, sets a 30-frame wait and starts a random motion from 0 to 2.
   Both games. */
void SeveredArms_StartIdlePhase(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->timer2 = 0x1E;
    SeveredArms_SetMotion(t, random_number(1) % 3);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Plays a random sound on a timer and starts the actor's reaction when a target comes within 500 units.
   Both games. */
void SeveredArms_IdleUntilNear(Thing *t) {
    SeveredTimerView *v = (SeveredTimerView *)t;

    if (--v->timer <= 0) {
        v->timer = VER(0x1E, 0x96);
        request_spatial_actor_sound_bank12(t, random_number(1) % 2 + 0x32, 0);
    }
    if (Enemy_PickTarget(t, 0xFA) != 0 && t->target != NULL && t->targetDist <= 500.0f) {
        SeveredArms_StartAction(t, 2, 0);
    }
}

/* Hides the actor, sets its flags and byte 0x32 to 0xFF, then runs the handler for its current phase.
   Both games. */
void SeveredArms_HiddenWaitStep(Thing *t) {
    t->noHitTimer = 0xFF; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    t->visible = 0; /* not drawn */
    D_0023B278[t->act[2]](t);
}

/* Moves to the next phase.
   Both games. */
void SeveredArms_StartWaitPhase(Thing *t) {
    t->act[2]++; /* on to the next piece */
}

/* Counts down the actor's wait and, once it is over and a target is within 500 units, puts the actor in action 2.
   Both games. */
void SeveredArms_WaitUntilNear(Thing *t) {
    if (t->timer1 <= 0) {
        t->timer1 = 0;
        if (Enemy_PickTarget(t, 0xFA) != 0 && t->target != NULL && t->targetDist <= 500.0f) {
            SeveredArms_StartAction(t, 2, 0);
        }
    } else {
        t->timer1--;
    }
}

/* Runs the handler for the actor's current substate when it has a target.
   Both games. */
void SeveredArms_RunAttackAction(Thing *t) {
    if (t->target != NULL) {
        D_0023B248[t->act[1]](t);
    }
}

/* Runs the handler for the actor's current phase.
   Both games. */
void SeveredArms_ReachOutStep(Thing *t) {
    jtbl_006FFFB8[t->act[2]](t);
}

/* Moves to the next phase, shows the actor and starts its response.
   Both games. */
void SeveredArms_AppearPhase(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->visible = 1; /* drawn */
    t->noHitTimer = 0xFF; /* nothing can hit it */
    SeveredArms_SetMotion(t, 9);
}

/* When the animation ends, moves to the next phase, clears the actor's link and stop bit and starts a random motion
   from 0 to 2.
   Both games. */
void SeveredArms_SettlePhase(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->grabAnswer = 0;
        t->parts[33] &= 0xFE;
        t->timer1 = 0;
        SeveredArms_SetMotion(t, random_number(1) % 3);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* Moves to the next phase, sets a one-second wait and sets the actor's stop bit.
   Both games. */
void SeveredArms_StartGrabWait(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->timer2 = 0x3C / gFrameStep;
    t->parts[33] |= 1;
}

/* Plays the actor's entry motion to its end and starts the next one; an actor whose 0xB1E is 6 goes straight to step
   5.
   Both games. */
void SeveredArms_PlayHoldEntry(Thing *t) {
    if (t->grabAnswer == 6) {
        t->act[2] = 5;
        if (t->hasGoal != 0) {
            SeveredArms_SetMotion(t, 5);
        } else {
            SeveredArms_SetMotion(t, 8);
        }
        t->noHitTimer = 0xFF; /* nothing can hit it */
        return;
    }
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->timer1 = 3;
        if (t->hasGoal != 0) {
            SeveredArms_SetMotion(t, 4);
        } else {
            SeveredArms_SetMotion(t, 7);
        }
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* Starts the actor's motion by its link state and moves it on when its animation and wait end.
   Both games. */
void SeveredArms_HoldVictim(Thing *t) {
    Thing *other = t->target;
    u8 link = t->grabAnswer;

    if (link == 5) {
        t->act[2] = 5;
        if (t->hasGoal != 0) {
            SeveredArms_SetMotion(t, 5);
        } else {
            SeveredArms_SetMotion(t, 8);
        }
        t->noHitTimer = 0xFF; /* nothing can hit it */
        return;
    }
    if (link == 4 || link == 6) {
        t->act[2] = 5;
        if (t->hasGoal != 0) {
            SeveredArms_SetMotion(t, 5);
        } else {
            SeveredArms_SetMotion(t, 8);
        }
        t->noHitTimer = 0xFF; /* nothing can hit it */
        return;
    }
    if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
        if (--t->timer1 <= 0) {
            t->act[2] = 5;
            other->grabAnswer = 0x63;
        }
    }
}

/* Sets bit 4 of byte 0x45 of the actor's enemy set and runs the handler for its current substate.
   Both games. */
void SeveredArms_Hurt(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    D_0023B250[t->act[1]](t);
}

/* Starts motion 0xA and a flag, then moves the actor to action 4 or action 1 by a flag in its record when the
   animation ends.
   Both games. */
void SeveredArms_HurtStep(Thing *t) {
    t->noHitTimer = 0xFF; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        SeveredArms_SetMotion(t, 0xA);
        t->parts[33] |= 1;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (gEnemySets[t->set].dead & 1) {
                SeveredArms_StartAction(t, 4, 0);
            } else {
                SeveredArms_StartAction(t, 1, 1);
            }
        }
        break;
    }
}

/* Runs the handler for the actor's current substate.
   Both games. */
void SeveredArms_RunStep(Thing *t) {
    D_0023B254[t->act[1]](t);
}

/* Hides the actor and puts 0xFF in its byte 0x32.
   Both games. */
void SeveredArms_HideStep(Thing *t) {
    t->visible = 0; /* not drawn */
    t->noHitTimer = 0xFF; /* nothing can hit it */
}

/* Runs the handler for the actor's current substate.
   Both games. */
void SeveredArms_Reset(Thing *t) {
    D_0023B258[t->act[1]](t);
}

/* Hides the actor and starts motion 0, then puts it in action 1.
   Both games. */
void SeveredArms_ResetStep(Thing *t) {
    t->noHitTimer = 0xFF; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        SeveredArms_SetMotion(t, 0);
        t->act[0] = SEVERED_ARMS_ACT_RUN_WAIT_ACTION;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    }
}

/* Action 1: keeps track of its target and runs the function of its current step. File 2 does not
   pick a target here.
   Both games. */
void SeveredArms_RunWaitAction(Thing *t) {
    if (t->scripted != 1) {
        Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, t->unkD55);
    }
#ifndef VERSION_F2
    Enemy_PickTarget(t, 0xFA0);
#endif
    D_0023B240[t->act[1]](t);
}

#ifdef VERSION_F2
/* File 2 takes the target with its own routine. */
s32 Enemy_TakeCachedTarget(Thing *t);
#define Enemy_TakeCandidateTarget Enemy_TakeCachedTarget
#endif

/* Plays its motion until it touches someone, whom it then grabs (action 2, step 1). When its target stays 500 or more
   away for 300 frames it gives up (action 3). File 2 also sets enemy flag 0x2000 when it grabs, and takes the target
   with its own routine.
   Both games. */
void SeveredArms_ReachUntilTouch(Thing *t) {
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    if (t->grabAnswer == 1) {
        if (Enemy_TakeCandidateTarget(t) != 0) {
            if (t->hitWhere == 0) {
                t->hasGoal = 0;
            } else {
                t->hasGoal = 1;
            }
            SeveredArms_StartAction(t, 2, 1);
#ifdef VERSION_F2
            t->enemyFlags |= 0x2000;
#endif
        }
    } else if (!(t->targetDist < 500.0f)) {
        if (t->timer1 != 0) {
            if (--t->timer1 <= 0) {
                t->parts[33] |= 1;
                SeveredArms_StartAction(t, 3, 0);
            }
        } else {
            t->timer1 = 300 / gFrameStep;
        }
    }
}
#ifdef VERSION_F2
#undef Enemy_TakeCandidateTarget
#endif
