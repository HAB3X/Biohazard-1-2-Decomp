/* BOTH GAMES | game > enemies > zombie > zombie_fade_out.c */
/* Zombie (type 1), both games: the fade-out. Zombie_FadeOut lowers the zombie's colour by 8 a frame; at zero it
   hides the zombie and restores its colour for the next time. */

#include "common.h"
#include "thing.h"
#include "actor_steps_f2.h"

#ifdef VERSION_F2
#define Enemy_ResetColour \
    reset_four_target_bytes_to_ff
#endif
void Enemy_ResetColour(Thing *t);

/* Fades the zombie out: lowers its colour by 8 a frame while its motion stands still; at zero it hides the zombie,
   puts its colour back to opaque white and goes on to the next sub-step.
   Games: Both games.
   Versions: Japanese. */
void Zombie_FadeOut(Thing *t) {
    u8 level = t->color[0];

    if (level < 8) {
        t->color[0] = 0;
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        Enemy_ResetColour(t);
    } else {
        t->color[0] = level - 8;
    }
    level = t->color[0];
    t->color[2] = level;
    t->color[1] = level;
    t->color[3] = level;
    Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
}
