/* FILE 1 ONLY | game > sound > sound_footstep_f1.c */
/* An enemy's footstep sounds, File 1.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "crow_actions.h"

/* Motion_PassesFrame tells whether this frame's step of the animation (at the given speed) passes the given frame of
   one layer. */
s32 Motion_PassesFrame(Thing *t, s32 layer, f32 frame, f32 speed);

void play_footstep_sound(Thing *t, s8 kind);
/* Plays an enemy's footstep when its animation passes a frame: first the floor's own footstep effect for the kind of
   step (none for an enemy of variant 9: def, which version of its type it is; which version 9 is has not been
   checked; kind 4 counts as kind 2 here), then a step sound from sound bank 12 (the set the enemies' own sounds come
   from, heard where the enemy stands): 9 for kind 4, 4 for kind 2, else 2 or 3 at random. You hear the leech man's
   steps this way.

   When the game runs it: from the leech man's motion events (Leechman_PlayMotionEvents), every frame. In: frame;
   t, the enemy; kind, the kind of step; speed, the animation's speed. Out: nothing.

   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Sound_PlayFootstep(s32 frame, Thing *t, s32 kind, f32 speed) {
    s32 sound;

    if (Motion_PassesFrame(t, 0, frame, speed)) {
        /* the floor's footstep effect */
        if (t->def != 9) {
            if (kind == 4) {
                play_footstep_sound(t, 2);
            } else {
                play_footstep_sound(t, kind);
            }
        }
        /* the step sound */
        if (kind == 4) {
            sound = 9;
        } else if (kind == 2) {
            sound = 4;
        } else {
            sound = (random_number(1) & 1) + 2;
        }
        request_spatial_actor_sound_bank12(t, sound, 0);
    }
}
