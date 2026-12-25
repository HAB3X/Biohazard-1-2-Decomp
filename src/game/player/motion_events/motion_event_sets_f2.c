// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > player > motion events > motion_event_sets_f2.c */
/* File 2's motion-event lists of motion sets 3, 4, 5, 6 and 8. File 1's are in motion_event_sets_f1.c (5, 6, 8) and
   game/not_sorted_yet (3, 4).

   The lists follow motion_events.c's file top (an animation is a "motion"; an event fires on the game frame the
   animation passes its animation frame; the comment over each case counts what fires).

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "contact_basis.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "options.h"
#include "game.h"
#include "enemy.h"
#include "gamedecl.h"
#include "model.h"
#include "vu0.h"
#include "batch_gameplay_step.h"
#include "crow_actions.h"
#include "game_effects_pool_decls.h"
#include "game_player_motion_events_decls.h"
#include "game_not_sorted_yet_types.h"
#include "game_types.h"
#include "game_not_sorted_yet_f2_decls.h"
#include "alpha_hunter_actions.h"
#include "game_not_sorted_yet_decls.h"

void MotEvent_Attack(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void request_sound_on_frame_crossing(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void Actor_SoundAtFrame(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void Actor_SoundAtMainFrame(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);

/* File 2's motion events of motion set 3: sounds, footsteps, attack events and effects of the layer-1 animations 0x65
   to 0x68, 0x12C, 0x130, 0x133 to 0x135, 0x172 and 0x174, then footsteps of some layer-0 animations.
   What the animations show, judged by their events (the game's data has no names for them): 0x65 to 0x68 are walking
   and running (footsteps with a puff effect at the foot), 0x130 and 0x133 to 0x135 are blows (attack events), the rest
   short steps.
   When the game runs it: once a frame for a character on motion set 3 (MotionEvents_Dispatch, motion_events.c).
   In: the character; speed, animation frames this frame. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 2 only.
   Versions: Japanese. */
void MotionEvents_Set3(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->unk212) {
    /* 3 footsteps, 3 effects. */
    case 0x65:
        Actor_SoundAtFrame(34, o, 0, 0, speed);
        Actor_SoundAtFrame(72, o, 0, 0, speed);
        Actor_SoundAtFrame(110, o, 0, 0, speed);
        MotEvent_Effect(34, o, 6, 129, 0, speed);
        MotEvent_Effect(72, o, 6, 130, 0, speed);
        MotEvent_Effect(110, o, 6, 129, 0, speed);
        break;
    /* 4 footsteps, 4 effects. */
    case 0x66:
        Actor_SoundAtFrame(28, o, 0, 0, speed);
        Actor_SoundAtFrame(70, o, 0, 0, speed);
        Actor_SoundAtFrame(114, o, 0, 0, speed);
        Actor_SoundAtFrame(160, o, 0, 0, speed);
        MotEvent_Effect(28, o, 6, 65, 0, speed);
        MotEvent_Effect(70, o, 6, 66, 0, speed);
        MotEvent_Effect(114, o, 6, 65, 0, speed);
        MotEvent_Effect(160, o, 6, 66, 0, speed);
        break;
    /* 2 footsteps, 1 sound, 2 effects. */
    case 0x67:
        Actor_SoundAtFrame(28, o, 1, 0, speed);
        Actor_SoundAtFrame(54, o, 1, 0, speed);
        MotEvent_Sound(58, o, 2, 8, speed);
        MotEvent_Effect(28, o, 6, 129, 0, speed);
        MotEvent_Effect(54, o, 6, 130, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x68:
        Actor_SoundAtFrame(8, o, 0, 0, speed);
        Actor_SoundAtFrame(24, o, 0, 0, speed);
        break;
    /* 1 sound. */
    case 0x12C:
        MotEvent_Sound(4, o, 2, 8, speed);
        break;
    /* 2 footsteps, 1 sound, 1 attack event. */
    case 0x130:
        MotEvent_Sound(22, o, 2, 3, speed);
        MotEvent_Attack(30, o, 0, 122, speed);
        Actor_SoundAtFrame(48, o, 0, 0, speed);
        Actor_SoundAtFrame(96, o, 0, 0, speed);
        break;
    /* 2 footsteps, 2 sounds, 2 attack events. */
    case 0x133:
        Actor_SoundAtFrame(38, o, 0, 0, speed);
        Actor_SoundAtFrame(70, o, 0, 0, speed);
        request_sound_on_frame_crossing(18, o, 0, 1, speed);
        MotEvent_Sound(18, o, 2, 3, speed);
        MotEvent_Attack(12, o, 2, 0, speed);
        MotEvent_Attack(20, o, 3, 0, speed);
        break;
    /* 3 footsteps, 2 sounds, 2 attack events. */
    case 0x134:
        Actor_SoundAtFrame(24, o, 0, 0, speed);
        Actor_SoundAtFrame(74, o, 0, 0, speed);
        Actor_SoundAtFrame(102, o, 0, 0, speed);
        request_sound_on_frame_crossing(18, o, 0, 1, speed);
        MotEvent_Sound(18, o, 2, 3, speed);
        MotEvent_Attack(18, o, 2, 0, speed);
        MotEvent_Attack(38, o, 3, 0, speed);
        break;
    /* 3 footsteps, 2 sounds, 2 attack events. */
    case 0x135:
        Actor_SoundAtFrame(28, o, 0, 0, speed);
        Actor_SoundAtFrame(30, o, 0, 0, speed);
        Actor_SoundAtFrame(82, o, 0, 0, speed);
        request_sound_on_frame_crossing(30, o, 0, 1, speed);
        MotEvent_Sound(30, o, 2, 3, speed);
        MotEvent_Attack(28, o, 2, 0, speed);
        MotEvent_Attack(38, o, 3, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x172:
        Actor_SoundAtFrame(16, o, 0, 0, speed);
        Actor_SoundAtFrame(24, o, 0, 0, speed);
        break;
    /* 1 footstep. */
    case 0x174:
        Actor_SoundAtFrame(20, o, 0, 0, speed);
        break;
    }
    /* the events of the animation now on layer 0 */
    switch (o->unk1F2) {
    /* 2 footsteps. */
    case 0x11F:
        Actor_SoundAtMainFrame(28, o, 0, 0, speed);
        Actor_SoundAtMainFrame(78, o, 0, 0, speed);
        break;
    /* Same events as motion 0x11F. */
    case 0x120:
        Actor_SoundAtMainFrame(28, o, 0, 0, speed);
        Actor_SoundAtMainFrame(78, o, 0, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x17A:
        Actor_SoundAtMainFrame(18, o, 0, 0, speed);
        Actor_SoundAtMainFrame(32, o, 0, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x17B:
        Actor_SoundAtMainFrame(16, o, 0, 0, speed);
        Actor_SoundAtMainFrame(22, o, 0, 0, speed);
        break;
    }
}

/* File 2's motion events of motion set 4: the layer-1 animations 0x65 to 0x68, 0x125 and 0x12C to 0x130. Animation
   0x12C starts with sound 18 or 19 at random; animation 0x125 also runs Jim's item task
   (create_class_two_actor_callback).
   When the game runs it: once a frame for a character on motion set 4 (MotionEvents_Dispatch, motion_events.c).
   In: the character; speed, animation frames this frame. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 2 only.
   Versions: Japanese. */
void MotionEvents_Set4(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->unk212) {
    /* 2 footsteps, 2 effects. */
    case 0x65:
        Actor_SoundAtFrame(34, o, 0, 0, speed);
        Actor_SoundAtFrame(76, o, 0, 0, speed);
        MotEvent_Effect(34, o, 6, 129, 0, speed);
        MotEvent_Effect(76, o, 6, 130, 0, speed);
        break;
    /* 4 footsteps, 4 effects. */
    case 0x66:
        Actor_SoundAtFrame(28, o, 0, 0, speed);
        Actor_SoundAtFrame(70, o, 0, 0, speed);
        Actor_SoundAtFrame(114, o, 0, 0, speed);
        Actor_SoundAtFrame(160, o, 0, 0, speed);
        MotEvent_Effect(28, o, 6, 65, 0, speed);
        MotEvent_Effect(70, o, 6, 66, 0, speed);
        MotEvent_Effect(114, o, 6, 65, 0, speed);
        MotEvent_Effect(160, o, 6, 66, 0, speed);
        break;
    /* 2 footsteps, 1 sound, 2 effects. */
    case 0x67:
        Actor_SoundAtFrame(20, o, 1, 0, speed);
        Actor_SoundAtFrame(42, o, 1, 0, speed);
        MotEvent_Sound(54, o, 2, 8, speed);
        MotEvent_Effect(20, o, 6, 129, 0, speed);
        MotEvent_Effect(42, o, 6, 130, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x68:
        Actor_SoundAtFrame(8, o, 0, 0, speed);
        Actor_SoundAtFrame(24, o, 0, 0, speed);
        break;
    /* 2 sounds, 1 task start (Jim only). */
    case 0x125:
        create_class_two_actor_callback(0, o, speed);
        MotEvent_Sound(94, o, 0, 16, speed);
        MotEvent_Sound(182, o, 0, 17, speed);
        break;
    /* 1 footstep, 1 sound: one of two sounds at random. */
    case 0x12C:
        if (random_number(1) & 1) {
            MotEvent_Sound(0, o, 0, 18, speed);
        } else {
            MotEvent_Sound(0, o, 0, 19, speed);
        }
        Actor_SoundAtFrame(32, o, 2, 0, speed);
        break;
    /* 1 footstep. */
    case 0x12D:
        Actor_SoundAtFrame(40, o, 0, 0, speed);
        break;
    /* 2 sounds, 2 attack events. */
    case 0x12E:
        request_sound_on_frame_crossing(30, o, 0, 1, speed);
        MotEvent_Sound(30, o, 2, 3, speed);
        MotEvent_Attack(26, o, 2, 0, speed);
        MotEvent_Attack(32, o, 3, 0, speed);
        break;
    /* 2 sounds, 2 attack events. */
    case 0x12F:
        request_sound_on_frame_crossing(14, o, 0, 1, speed);
        MotEvent_Sound(8, o, 2, 3, speed);
        MotEvent_Attack(12, o, 2, 0, speed);
        MotEvent_Attack(20, o, 3, 0, speed);
        break;
    /* 2 sounds, 1 attack event. */
    case 0x130:
        MotEvent_Attack(0, o, 3, 0, speed);
        MotEvent_Sound(14, o, 2, 10, speed);
        MotEvent_Sound(50, o, 2, 10, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
        break;
    }
}

/* File 2's motion events of motion set 5: the layer-1 animations 0x65 to 0x68 and 0x12D. In 0x12D the first attack
   event's sound is 121 when the character's step (act[1]) is 15, else 125.
   What the animations show, judged by their events: 0x65 to 0x68 are walking and running; 0x12D is a blow struck
   while stepping.
   When the game runs it: once a frame for a character on motion set 5 (MotionEvents_Dispatch, motion_events.c).
   In: the character; speed, animation frames this frame. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 2 only.
   Versions: Japanese. */
void MotionEvents_Set5(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->unk212) {
    /* 3 footsteps, 3 effects. */
    case 0x65:
        Actor_SoundAtFrame(24, o, 0, 0, speed);
        Actor_SoundAtFrame(70, o, 0, 0, speed);
        Actor_SoundAtFrame(116, o, 0, 0, speed);
        MotEvent_Effect(24, o, 6, 129, 0, speed);
        MotEvent_Effect(70, o, 6, 130, 0, speed);
        MotEvent_Effect(116, o, 6, 129, 0, speed);
        break;
    /* 4 footsteps, 4 effects. */
    case 0x66:
        Actor_SoundAtFrame(26, o, 0, 0, speed);
        Actor_SoundAtFrame(72, o, 0, 0, speed);
        Actor_SoundAtFrame(118, o, 0, 0, speed);
        Actor_SoundAtFrame(162, o, 0, 0, speed);
        MotEvent_Effect(26, o, 6, 65, 0, speed);
        MotEvent_Effect(72, o, 6, 66, 0, speed);
        MotEvent_Effect(118, o, 6, 65, 0, speed);
        MotEvent_Effect(162, o, 6, 66, 0, speed);
        break;
    /* 2 footsteps, 1 sound, 2 effects. */
    case 0x67:
        Actor_SoundAtFrame(30, o, 1, 0, speed);
        Actor_SoundAtFrame(54, o, 1, 0, speed);
        MotEvent_Sound(42, o, 2, 8, speed);
        MotEvent_Effect(30, o, 6, 129, 0, speed);
        MotEvent_Effect(54, o, 6, 130, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x68:
        Actor_SoundAtFrame(8, o, 0, 0, speed);
        Actor_SoundAtFrame(24, o, 0, 0, speed);
        break;
    /* 2 footsteps, 1 sound, 2 attack events (the first one's sound picked by the step). */
    case 0x12D:
        Actor_SoundAtFrame(22, o, 0, 0, speed);
        Actor_SoundAtFrame(68, o, 0, 0, speed);
        MotEvent_Sound(10, o, 2, 3, speed);
        if (o->act[1] == 15) {
            MotEvent_Attack(10, o, 0, 121, speed);
        } else {
            MotEvent_Attack(10, o, 0, 125, speed);
        }
        MotEvent_Attack(22, o, 3, 0, speed);
        break;
    }
}

/* File 2's motion events of motion set 6: the layer-1 animations 0x65 to 0x68, 0x12C to 0x133, 0x172 and 0x174, then
   footsteps of some layer-0 animations.
   What the animations show, judged by their events (the game's data has no names for them): 0x65 to 0x68 are walking
   and running (footsteps with a puff effect at the foot), 0x12D to 0x133 are blows (a swing sound and attack events),
   the rest short steps.
   When the game runs it: once a frame for a character on motion set 6 (MotionEvents_Dispatch, motion_events.c).
   In: the character; speed, animation frames this frame. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 2 only.
   Versions: Japanese. */
void MotionEvents_Set6(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->unk212) {
    /* 2 footsteps, 2 effects. */
    case 0x65:
        Actor_SoundAtFrame(46, o, 0, 0, speed);
        Actor_SoundAtFrame(102, o, 0, 0, speed);
        MotEvent_Effect(46, o, 6, 129, 0, speed);
        MotEvent_Effect(102, o, 6, 130, 0, speed);
        break;
    /* 4 footsteps, 4 effects. */
    case 0x66:
        Actor_SoundAtFrame(26, o, 0, 0, speed);
        Actor_SoundAtFrame(72, o, 0, 0, speed);
        Actor_SoundAtFrame(118, o, 0, 0, speed);
        Actor_SoundAtFrame(162, o, 0, 0, speed);
        MotEvent_Effect(26, o, 6, 65, 0, speed);
        MotEvent_Effect(72, o, 6, 66, 0, speed);
        MotEvent_Effect(118, o, 6, 65, 0, speed);
        MotEvent_Effect(162, o, 6, 66, 0, speed);
        break;
    /* 2 footsteps, 1 sound, 2 effects. */
    case 0x67:
        Actor_SoundAtFrame(20, o, 1, 0, speed);
        Actor_SoundAtFrame(42, o, 1, 0, speed);
        MotEvent_Sound(46, o, 2, 8, speed);
        MotEvent_Effect(20, o, 6, 129, 0, speed);
        MotEvent_Effect(42, o, 6, 130, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x68:
        Actor_SoundAtFrame(8, o, 0, 0, speed);
        Actor_SoundAtFrame(24, o, 0, 0, speed);
        break;
    /* 1 footstep. */
    case 0x172:
        Actor_SoundAtFrame(20, o, 0, 0, speed);
        break;
    /* 1 footstep. */
    case 0x174:
        Actor_SoundAtFrame(16, o, 0, 0, speed);
        break;
    /* 1 footstep, 1 sound. */
    case 0x12C:
        Actor_SoundAtFrame(14, o, 0, 0, speed);
        MotEvent_Sound(16, o, 2, 3, speed);
        break;
    /* 2 sounds, 2 attack events. */
    case 0x12D:
        request_sound_on_frame_crossing(14, o, 0, 1, speed);
        MotEvent_Sound(14, o, 2, 3, speed);
        MotEvent_Attack(10, o, 2, 0, speed);
        MotEvent_Attack(18, o, 3, 0, speed);
        break;
    /* 2 sounds, 2 attack events. */
    case 0x12E:
        request_sound_on_frame_crossing(18, o, 0, 1, speed);
        MotEvent_Sound(18, o, 2, 3, speed);
        MotEvent_Attack(14, o, 2, 0, speed);
        MotEvent_Attack(22, o, 3, 0, speed);
        break;
    /* 2 sounds, 2 attack events. */
    case 0x12F:
        request_sound_on_frame_crossing(10, o, 0, 1, speed);
        MotEvent_Sound(10, o, 2, 3, speed);
        MotEvent_Attack(6, o, 2, 0, speed);
        MotEvent_Attack(14, o, 3, 0, speed);
        break;
    /* 3 footsteps, 2 sounds, 4 attack events. */
    case 0x130:
        request_sound_on_frame_crossing(30, o, 0, 1, speed);
        MotEvent_Sound(28, o, 2, 3, speed);
        MotEvent_Attack(32, o, 0, 129, speed);
        MotEvent_Attack(38, o, 3, 0, speed);
        MotEvent_Attack(40, o, 0, 129, speed);
        MotEvent_Attack(46, o, 3, 0, speed);
        Actor_SoundAtFrame(32, o, 0, 0, speed);
        Actor_SoundAtFrame(104, o, 0, 0, speed);
        Actor_SoundAtFrame(118, o, 0, 0, speed);
        break;
    /* 2 sounds, 2 attack events. */
    case 0x131:
        request_sound_on_frame_crossing(24, o, 0, 1, speed);
        MotEvent_Sound(22, o, 2, 3, speed);
        MotEvent_Attack(18, o, 2, 0, speed);
        MotEvent_Attack(32, o, 3, 0, speed);
        break;
    /* 1 footstep, 2 sounds, 2 attack events. */
    case 0x132:
        request_sound_on_frame_crossing(18, o, 0, 1, speed);
        MotEvent_Sound(16, o, 2, 3, speed);
        MotEvent_Attack(10, o, 2, 0, speed);
        MotEvent_Attack(28, o, 3, 0, speed);
        Actor_SoundAtFrame(64, o, 0, 0, speed);
        break;
    /* 2 sounds, 2 attack events. */
    case 0x133:
        request_sound_on_frame_crossing(34, o, 0, 1, speed);
        MotEvent_Sound(24, o, 2, 3, speed);
        MotEvent_Attack(26, o, 0, 130, speed);
        MotEvent_Attack(32, o, 3, 0, speed);
        break;
    }
    /* the events of the animation now on layer 0 */
    switch (o->unk1F2) {
    /* 2 footsteps. */
    case 0x11F:
        Actor_SoundAtMainFrame(28, o, 0, 0, speed);
        Actor_SoundAtMainFrame(78, o, 0, 0, speed);
        break;
    /* Same events as motion 0x11F. */
    case 0x120:
        Actor_SoundAtMainFrame(28, o, 0, 0, speed);
        Actor_SoundAtMainFrame(78, o, 0, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x121:
        Actor_SoundAtMainFrame(36, o, 0, 0, speed);
        Actor_SoundAtMainFrame(84, o, 0, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x122:
        Actor_SoundAtMainFrame(48, o, 0, 0, speed);
        Actor_SoundAtMainFrame(98, o, 0, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x17A:
        Actor_SoundAtMainFrame(4, o, 0, 0, speed);
        Actor_SoundAtMainFrame(26, o, 0, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x17B:
        Actor_SoundAtMainFrame(20, o, 0, 0, speed);
        Actor_SoundAtMainFrame(36, o, 0, 0, speed);
        break;
    }
}

/* File 2's motion events of motion set 8: the layer-1 animations 0x65 to 0x68, 0x12C to 0x131 and others.
   What the animations show, judged by their events (the game's data has no names for them): 0x65 to 0x68 are walking
   and running (footsteps with a puff effect at the foot), 0x12C to 0x12E and 0x131 runs of quick footsteps, 0x12F and
   0x130 blows struck while stepping (attack events).
   When the game runs it: once a frame for a character on motion set 8 (MotionEvents_Dispatch, motion_events.c).
   In: the character; speed, animation frames this frame. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 2 only.
   Versions: Japanese. */
void MotionEvents_Set8(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->unk212) {
    /* 2 footsteps, 2 effects. */
    case 0x65:
        Actor_SoundAtFrame(30, o, 0, 0, speed);
        Actor_SoundAtFrame(78, o, 0, 0, speed);
        MotEvent_Effect(30, o, 6, 129, 0, speed);
        MotEvent_Effect(78, o, 6, 130, 0, speed);
        break;
    /* 4 footsteps, 4 effects. */
    case 0x66:
        Actor_SoundAtFrame(22, o, 0, 0, speed);
        Actor_SoundAtFrame(78, o, 0, 0, speed);
        Actor_SoundAtFrame(132, o, 0, 0, speed);
        Actor_SoundAtFrame(180, o, 0, 0, speed);
        MotEvent_Effect(22, o, 6, 65, 0, speed);
        MotEvent_Effect(78, o, 6, 66, 0, speed);
        MotEvent_Effect(132, o, 6, 65, 0, speed);
        MotEvent_Effect(180, o, 6, 66, 0, speed);
        break;
    /* 3 footsteps, 1 sound, 3 effects. */
    case 0x67:
        Actor_SoundAtFrame(26, o, 1, 0, speed);
        Actor_SoundAtFrame(50, o, 1, 0, speed);
        Actor_SoundAtFrame(74, o, 1, 0, speed);
        MotEvent_Sound(52, o, 2, 8, speed);
        MotEvent_Effect(26, o, 6, 129, 0, speed);
        MotEvent_Effect(50, o, 6, 130, 0, speed);
        MotEvent_Effect(74, o, 6, 129, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x68:
        Actor_SoundAtFrame(8, o, 0, 0, speed);
        Actor_SoundAtFrame(24, o, 0, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
    case 0x125:
    case 0x173:
    case 0x177:
    case 0x179:
        break;
    /* 3 footsteps, 1 sound. */
    case 0x12C:
        MotEvent_Sound(10, o, 0, 16, speed);
        Actor_SoundAtFrame(14, o, 0, 0, speed);
        Actor_SoundAtFrame(16, o, 0, 0, speed);
        Actor_SoundAtFrame(32, o, 4, 0, speed);
        break;
    /* 6 footsteps. */
    case 0x12D:
        Actor_SoundAtFrame(4, o, 4, 0, speed);
        Actor_SoundAtFrame(8, o, 4, 0, speed);
        Actor_SoundAtFrame(22, o, 4, 0, speed);
        Actor_SoundAtFrame(36, o, 4, 0, speed);
        Actor_SoundAtFrame(48, o, 4, 0, speed);
        Actor_SoundAtFrame(62, o, 4, 0, speed);
        break;
    /* 3 footsteps. */
    case 0x12E:
        Actor_SoundAtFrame(12, o, 0, 0, speed);
        Actor_SoundAtFrame(30, o, 0, 0, speed);
        Actor_SoundAtFrame(42, o, 0, 0, speed);
        break;
    /* 2 footsteps, 1 sound, 2 attack events. */
    case 0x12F:
        MotEvent_Sound(6, o, 2, 3, speed);
        Actor_SoundAtFrame(24, o, 0, 0, speed);
        Actor_SoundAtFrame(34, o, 0, 0, speed);
        MotEvent_Attack(8, o, 0, 127, speed);
        MotEvent_Attack(16, o, 3, 0, speed);
        break;
    /* 2 footsteps, 1 sound, 2 attack events. */
    case 0x130:
        MotEvent_Sound(28, o, 2, 3, speed);
        Actor_SoundAtFrame(46, o, 0, 0, speed);
        Actor_SoundAtFrame(62, o, 0, 0, speed);
        MotEvent_Attack(28, o, 0, 128, speed);
        MotEvent_Attack(40, o, 3, 0, speed);
        break;
    /* 3 footsteps. */
    case 0x131:
        Actor_SoundAtFrame(8, o, 0, 0, speed);
        Actor_SoundAtFrame(26, o, 0, 0, speed);
        Actor_SoundAtFrame(46, o, 0, 0, speed);
        break;
    }
}
