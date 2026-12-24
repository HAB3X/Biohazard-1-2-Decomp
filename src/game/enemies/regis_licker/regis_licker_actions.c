/* BOTH GAMES | game > enemies > regis licker > regis_licker_actions.c */
/* Regis Licker (type 20): starting an action (RegisLicker_SetAction) and a motion (RegisLicker_StartMotion), the
   timers a step
   starts with, and what happens after a hit. */

#include "common.h"
#include "thing.h"
#include "regis_licker.h"
#include "gamma_hunter.h"
#include "gamma_hunter_f1.h"
#include "enums/act_regis_licker.h"


/* Starts an action at a step: remembers the old action, sets the step's timers and tells the others.
   Both games. */
void RegisLicker_SetAction(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    RegisLicker_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* NOT USED BY FILE 2: its own is in game/enemies/regis_licker/regis_licker_actions_f2.c. */
/* Starts a motion from a frame, blending -16 into motion 6 and 10 frames in action 1; a motion that is playing
   already plays on.
   File 1 only. */
void RegisLicker_StartMotion(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (motion == 6) {
            blend = -16.0f;
        } else if (t->act[0] == REGIS_LICKER_ACT_RUN_IDLE_ACTION) {
            blend = 10.0f;
        }
        Enemy_StartMotion(t, motion, start, blend);
    } else {
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    }
}

/* Sets what a step starts with: a wait of one second (60 frames) when it goes from attacking back to idling, and a
   random variant (0 to 2) for the reaction step.
   Both games. */
void RegisLicker_SetStepTimers(Thing *t) {
    t->timer1 = 0;
    if (t->act[0] == REGIS_LICKER_ACT_RUN_IDLE_ACTION && t->act[1] == 0 && t->prevAct[0] == 2 && t->prevAct[1] == 0) {
        t->timer1 = 60 / gFrameStep;
    }
    if (t->act[0] == REGIS_LICKER_ACT_RUN_HURT_ACTION && t->act[1] == 0) {
        t->act[3] = random_number(1) % 3;
    }
}

/* Goes on after a hit: with no health left it starts dying (action 4, step 0), otherwise it picks what to do next.
   Both games. */
void RegisLicker_AfterHitStep(Thing *t) {
    if (t->hp <= 0) {
        if (t->hp < 0) {
            t->hp = 0; /* no health left */
        }
        RegisLicker_SetAction(t, 4, 0);
    } else {
        RegisLicker_ChooseNextAction(t);
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/regis_licker/regis_licker_actions_f2.c. */
/* Starts the motion of a Regis Licker that has just been set up: lying dead (motion 0x11) in action 4, else motion
   0.
   File 1 only. */
void RegisLicker_StartFirstMotion(Thing *t) {
    if (t->act[0] == 4) {
        Enemy_StartMotion(t, 0x11, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    } else {
        Enemy_StartMotion(t, 0, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* Action 2, step 3: chains motions 8, 9 and 10 with paired hit descriptors (0x58/0x84, then 0x59/0x85).
   Both games. */
void RegisLicker_TripleSlash(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        RegisLicker_StartMotion(t, 8, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->timer1 = 2;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 2 && --t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        RegisLicker_StartMotion(t, 9, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->contactFlags &= ~1;
        Sound_StartFromBank(t, 0x58, 1);
        Sound_StartFromBank(t, 0x84, 1);
        t->timer0 = 0;
        t->timer1 = 2;
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 2 && --t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->contactFlags |= 1;
        }
        break;
    case 4:
        t->act[2]++; /* on to the next piece */
        RegisLicker_StartMotion(t, 10, 0.0f);
        t->contactFlags &= ~1;
        Sound_StartFromBank(t, 0x59, 1);
        Sound_StartFromBank(t, 0x85, 1);
        return;
    case 5:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            RegisLicker_ChooseNextAction(t);
        }
        break;
    }
}
