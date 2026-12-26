/* BOTH GAMES | game > enemies > zombie > zombie_fade_out.c */
/* Zombie (type 1), both games: the fade-out. Zombie_FadeOut lowers the zombie's colour by 8 a frame; at zero it
   hides the zombie and restores its colour for the next time.

   When the game runs it: every frame of the fade, as piece 2 of the zombie's fade-out-and-come-back steps.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "actor_steps_f2.h"

/* File 2's Enemy_ResetColour is the function a fan's label list named reset_four_target_bytes_to_ff
   (zombie_enemy45_f2.c): it sets the same four colour bytes. */
#ifdef VERSION_F2
#define Enemy_ResetColour \
    reset_four_target_bytes_to_ff
#endif
void Enemy_ResetColour(Thing *t);

/* Fades a dead zombie's body away: each frame its colour drops by 8 (out of 255, so about 32 frames, a second at 30
   a second) while its motion stands still; when it reaches nothing the zombie is hidden, its colour goes back to
   opaque white for when it comes back, and it goes on to the next piece. You see the body fade out.
   Runs every frame it is in piece 2 of action 4, step 10 or 11 (Zombie_Relocate, Zombie_RelocateOtherPose), in
   both games (File 2: its steps 10 and 11, Zombie_RunWaitStepA and B).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_FadeOut(Thing *t) {
    u8 level = t->color[0];

    if (level < 8) { /* this frame takes it to nothing: hidden, then the colour back to white for next time */
        t->color[0] = 0;
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        Enemy_ResetColour(t);
    } else {
        t->color[0] = level - 8;
    }
    level = t->color[0]; /* the other three colour bytes follow the first */
    t->color[2] = level;
    t->color[1] = level;
    t->color[3] = level;
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
}
