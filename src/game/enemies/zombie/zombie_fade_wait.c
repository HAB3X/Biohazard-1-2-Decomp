/* BOTH GAMES | game > enemies > zombie > zombie_fade_wait.c */
/* Zombie (type 1), both games: the wait during a fade-out. Zombie_FadeWait holds its motion still while its timer
   runs; Zombie_FadeOut (zombie_fade_out.c) does the fading.

   When the game runs it: every frame of the wait, as piece 1 of the zombie's fade-out-and-come-back steps.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"
#include "alpha_hunter_actions.h"

/* A dead zombie lies still before it fades: its motion is held on its frame (speed 0) until its timer runs out
   (timer1, 30 a second: 20 frames, two thirds of a second, set by the piece before), then it goes on to the fade
   (Zombie_FadeOut). You see the body lie still.
   Runs every frame it is in piece 1 of action 4, step 10 or 11 (Zombie_Relocate and its File 2 matches).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_FadeWait(Thing *t) {
    if (--t->timer1 <= 0) {
        t->act[2]++; /* on to the next piece */
    }
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
}
