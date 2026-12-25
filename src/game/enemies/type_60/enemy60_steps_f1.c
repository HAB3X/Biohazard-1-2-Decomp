/* FILE 1 ONLY | game > enemies > type 60 > enemy60_steps_f1.c */
/* Enemy type 60. Which creature it is has not been worked out. What the code shows: it appears with an orange light, a
   burst effect and a sound, and can hurt whoever touches it while it appears.

   How to read it: act[0] is the enemy's action, act[1] the step of that action, act[2] how far through the step it is.
   The game calls the step's function once a frame.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "game_enemies_type_60_decls.h"


void Effect_Spawn54AtOffset(u8 *pos, Vec3 *v);
void Sound_StartFromBank(Thing *t, u8 sound, s32 a);

/* Action 2 (appear): runs the current step from its list of steps (gEnemy60AppearSteps; step 0 is Enemy60_AppearStep).

   When the game runs it: every frame while the enemy is in action 2. In: t, the enemy. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy60_RunAppearAction(Thing *t) {
    gEnemy60AppearSteps[t->act[1]](t);
}

/* The enemy appears.

   What the player sees: an orange light, a burst (effect 0x54) and one of two sounds where it stands. For a short while
   after, touching it hurts.
    Runs every frame while the enemy is in action 2, step 0 (from Enemy60_RunAppearAction).
   In: t, the enemy. Out: nothing; the enemy itself is changed.

   The pieces, by the number in t->act[2] (these counts are plain frames at 30 a second, with no divide by
   gFrameStep):
        0  light, effect and sound; start two countdowns (10 and 90 frames)
        1  after 10 frames (a third of a second): switch its hit on and play a second sound
        2  after 90 frames in all (3 seconds): switch its hit off and start action 1
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy60_AppearStep(Thing *t) {
    Vec3 v; /* an offset of nothing: the effect goes exactly where the enemy is */
    s8 odd; /* 1 or 0 at random: which of the two sounds */

    switch (t->act[2]) {
    case 0:
        /* Piece 0: appear. */
        t->act[2]++;
        t->timer1 = 90; /* 90 frames (3 seconds) until it is done appearing */
        t->timer0 = 10; /* 10 frames (a third of a second) until its hit switches on */
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        Effect_Spawn54AtOffset((u8 *)t->mtx, &v); /* the burst, effect 0x54, at the enemy's place */
        construct_actor_surface_tagged_orange(t, t->pos); /* the orange light */
        odd = random_number(1) & 1;
        request_bank1_sound_no_owner(t->pos, odd ? 0x19 : 0x18); /* sound 0x18 or 0x19 of sound bank 1 */
        break;
    case 1:
        /* Piece 1: count both timers down. When the short one runs out, go to piece 2. */
        if (--t->timer1 <= 0) {
            t->timer1 = 0;
        }
        if (--t->timer0 <= 0) {
            t->act[2]++;
            t->grabAnswer = 0; /* clear the answer to any grab */
            /* its attack can now hurt: mark 1 of parts[33] off (motion_events.c switches attacks the same way) */
            t->parts[33] &= 0xFE;
            Sound_StartFromBank(t, 0x6F, 1); /* sound 0x6F */
        }
        break;
    case 2:
        /* Piece 2: when the long timer runs out, mark 1 back on (the attack no longer hurts) and action 1, step 0
           begins. */
        if (--t->timer1 <= 0) {
            t->parts[33] |= 1;
            Enemy60_StartAction(t, 1, 0);
        }
        break;
    }
}

/* Does nothing. The enemy's list of actions has a place for action 3, and this empty function fills it.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy60_UnusedActionThree(void) {
}

/* Does nothing. It fills the place for action 4, as Enemy60_UnusedActionThree does for action 3.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy60_UnusedActionFour(void) {
}

/* Looks at how far through its step the enemy is, and does nothing with the answer. Left over in the original game; it
    changes nothing the player can see. Called at the end of Enemy60_SetStepTimers.

   In: t, the enemy. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
static void Enemy60_UnusedStepRead(Thing *t) {
    if (t->target != NULL) {
        /* Code note: the look is written as a "switch" with one case that only returns; written any other way, the
           rebuilt program does not come out the same as the original. The game plays the same. */
        switch (t->act[2]) {
        case 0:
            return;
        }
    }
}

/* Sets how long the enemy waits in the first step of action 1.

    Runs when the enemy starts an action (Enemy60_Init, Enemy60_StartAction).
   In: t, the enemy. Out: nothing; its timers are set.

    How long: the room's set-up gives each enemy some numbers (params). The first one times ten is the wait in frames
   (30 a second: a 3 waits one second). If it is 0, the wait is 4 seconds (240 sixtieths, divided by gFrameStep).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy60_SetStepTimers(Thing *t) {
    s32 delay; /* the number from the room's set-up */
    u8 action; /* the enemy's action */

    /* Both timers start at zero. */
    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    action = t->act[0];
    /* Only action 1, step 0 gets a wait; the other actions and steps get none. */
    switch (action) {
    case 1:
        switch (t->act[1]) {
        case 0:
            delay = t->params[0];
            if (delay != 0) {
                t->timer1 = (u8)delay * 10;
            } else {
                t->timer1 = 240 / gFrameStep;
            }
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
    Enemy60_UnusedStepRead(t); /* the leftover look that does nothing */
}
