/* BOTH GAMES | game > enemies > regis licker > regis_licker_actions.c */
/* The Regis Licker (enemy type 20): starting an action and an animation, the waits a step starts with, going on after a
   hit, and its three-slash attack.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "regis_licker.h"
#include "gamma_hunter.h"
#include "gamma_hunter_f1.h"
#include "enums/act_regis_licker.h"


/* Starts an action and step from their beginning.

   In: t, the licker; act, the action; step, the step. Out: nothing; the action it was in is kept in prevAct, the new
   step's wait is set, and (online) the other players are told.
   When the game runs it: whenever one of its steps hands over to the next (its idle, attack, snare and after-hit
   steps).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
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
/* Plays one of the Regis Licker's animations: starts it if it is not the one playing, otherwise moves it on by one
   frame.

   In: t, the licker; motion, the animation's number; start, the frame to start at. Out: nothing. The holding animation
   (6) starts 16 frames back; while idling (action 1) a new animation blends in over 10 frames; otherwise it starts at
   once.
   When the game runs it: each frame of its steps that play an animation. Blending mixes the old and new animation over
   a number of frames so the change looks smooth; the -16 the game passes for the holding animation starts it 16 frames
   back instead (how the game reads a negative blend is not checked yet).
   Name: worked out from what it does.

   How the games differ: File 2's copy is in regis_licker_actions_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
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
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    }
}

/* Sets what a new step starts with: a wait of one second when the licker goes from the aimed slash back to idling, and
   one of three variants at random for the first hurt step.
   When the game runs it: as a step starts (RegisLicker_SetAction, the set-up and its next-action choice).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void RegisLicker_SetStepTimers(Thing *t) {
    t->timer1 = 0;
    if (t->act[0] == REGIS_LICKER_ACT_RUN_IDLE_ACTION && t->act[1] == 0 && t->prevAct[0] == 2 && t->prevAct[1] == 0) {
        t->timer1 = 60 / gFrameStep;
    }
    if (t->act[0] == REGIS_LICKER_ACT_RUN_HURT_ACTION && t->act[1] == 0) {
        t->act[3] = random_number(1) % 3;
    }
}

/* Sends the Regis Licker on after a hit: with no health left it starts to die (action 4, step 0); otherwise it chooses
   its next action.
   When the game runs it: when one of its flinch or recoil animations ends.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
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
/* Starts the first animation of a Regis Licker that has just been set up: lying dead (0x11) if it starts dead (action
   4), else its resting animation (0).
   When the game runs it: once, when the room sets it up (RegisLicker_Init).
   Name: worked out from what it does.

   How the games differ: File 2's copy is in regis_licker_actions_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void RegisLicker_StartFirstMotion(Thing *t) {
    if (t->act[0] == 4) {
        Enemy_StartMotion(t, 0x11, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    } else {
        Enemy_StartMotion(t, 0, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* Attack, step 3: three slashes in a row.

   What the player sees: the licker winds up (animation 8, played twice), slashes (9, twice), and slashes again (10).
   When the game runs it: once a frame while it is in action 2, step 3.
   In: t, the licker. Out: nothing; after the last slash it chooses its next action. Nothing can hit it meanwhile.

   The pieces, by the number in act[2]: 0 and 1 the wind-up; 2 and 3 the first slashes, which can hurt (its slash
   sounds 0x58 and 0x84, numbers in its sound bank, play); 4 and 5 the last slash (sounds 0x59 and 0x85).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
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
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2 && --t->timer1 <= 0) {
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
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2 && --t->timer1 <= 0) {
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
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            RegisLicker_ChooseNextAction(t);
        }
        break;
    }
}
