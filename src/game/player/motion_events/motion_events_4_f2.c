// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > player > motion events > motion_events_4_f2.c */
/* File 2's footstep event and an effect event, used by its motion-event lists. */

#include "common.h"
#include "thing.h"
#include "item.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "enemy.h"
#include "crow_actions.h"
#include "game_not_sorted_yet_f2_decls.h"
#include "game_player_f2_decls.h"
#include "motion_events_4_f2_decls.h"

s32 Motion_PassesFrame(Thing *t, s32 layer, f32 frame, f32 speed);

/* File 2's footstep event: when the layer-1 animation passes frame, the character's step sound plays
   (Actor_PlayKindSound picks it from the kind of step, id, and a second number, arg), then sound 12 or 13 of the
   character's own sound set at random (the rustle of its clothes and kit). File 1's copy is MotEvent_Footstep.
   What the player hears: a footstep as the foot lands in the animation.
   When the game runs it: from File 2's motion-event lists. In: frame, the animation frame; t, the character; id; arg;
   speed, how many animation frames the animation moves this frame. Out: nothing. */
void Actor_SoundAtFrame(s32 frame, Thing *t, s32 id, s32 arg, f32 speed) {
    if (Motion_PassesFrame(t, 1, (f32)frame, speed) != 0) {
        Actor_PlayKindSound(t, (s8)id, arg);
        request_class0_actor_sound(t, (u16)random_number(1) % 2 + 0xC);
    }
}

/* As Actor_SoundAtFrame, on the layer-0 animation (the main one): you hear a footstep as the foot lands. File 1's copy
   is MotEvent_Footstep0.
   When it runs: from File 2's motion events of the animation sets (motion_set_events_f2.c, motion_event_sets_f2.c). */
void Actor_SoundAtMainFrame(s32 frame, Thing *t, s32 id, s32 arg, f32 speed) {
    if (Motion_PassesFrame(t, 0, (f32)frame, speed) != 0) {
        Actor_PlayKindSound(t, (s8)id, arg);
        request_class0_actor_sound(t, (u16)random_number(1) % 2 + 0xC);
    }
}

/* A motion event: when the layer-1 animation passes frame, effect number id starts at the place pos, at the given
   size, delay frames late (Effect_SpawnScaled). The place is copied first, so the
   effect stays where pos was even if pos changes later. The player sees that effect appear at that moment of the
   animation. When the game runs it: from MotionEvents_Kind20, the list of enemy type 0x20 (not identified yet).
   In: frame; t; id; pos; delay; scale; speed. Out: nothing. */
void MotEvent_SpawnScaledEffect(s32 frame, Thing *t, s32 id, f32 *pos, s32 delay, f32 scale, f32 speed) {
    Vec3 p;

    p = *(Vec3 *)pos;
    if (Motion_PassesFrame(t, 1, (f32)frame, speed) != 0) {
        Effect_SpawnScaled(id, 0, &p.x, delay, scale);
    }
}
