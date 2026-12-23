/* FILE 1 ONLY | game > sound > sound_footstep_f1.c */
/* GAME.BIN: changing an enemy's motion, with the blend time that suits the change. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "crow_actions.h"

/* Things done on frames of a thing's motions (Motion_PassesFrame: whether this step of speed passes
   frame of layer 0). */
s32 Motion_PassesFrame(Thing *t, s32 layer, f32 frame, f32 speed);

void play_footstep_sound(Thing *t, s8 kind);
/* A footstep on frame: its sound effect by kind (unless def 9), then step sound 9 (kind 4), 4
   (kind 2) or 2-3 at random.
   File 1 only. */
void Sound_PlayFootstep(s32 frame, Thing *t, s32 kind, f32 speed) {
    s32 sound;

    if (Motion_PassesFrame(t, 0, frame, speed)) {
        if (t->def != 9) {
            if (kind == 4) {
                play_footstep_sound(t, 2);
            } else {
                play_footstep_sound(t, kind);
            }
        }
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
