/* FILE 2 ONLY | game > player > motion events > motion_events_9_f2.c */
/* File 2's five small motion-event lists of other kinds of characters (Char_RunMotionEvents, motion_events_3_f2.c).
   Each fires one or two events in one or two animations and their twins.

   Words: the lists here follow motion_events.c's file top (an animation is a "motion"; an event fires on the game
   frame the animation passes its animation frame; the comment over each case counts what fires). Animations 1 to 0x32
   have twins 0x32 higher (0x33 to 0x64) with the same events.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "actor_f2.h"
#include "motion_events_9_f2_decls.h"

void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c);
void MotEvent_Sound(s32 id, Thing *t, s32 a, s32 b, f32 speed);

/* File 2's motion events of kind 0 (a Licker; see Char_RunMotionEvents): an effect (kind 0x14) at frame 0x1A of
   animation 3 (and its twin 0x35).
   When the game runs it: once a frame for a character playing that kind's animations. In: the character only (the
   effect call takes no speed). Out: nothing. File 1's copy is MotEvent_Effect14AtFrame1A.

   Games: File 2 only.
   Versions: Japanese. */
void func_00576470(DrawObjFull *o) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 1 effect. */
    case 3:
    case 0x35:
        MotEvent_Effect(0x1A, o, 0, 0x14, 1);
        break;
    }
}

/* File 2's motion events of kind 0xC (an enemy type not identified yet; see Char_RunMotionEvents): sound number 25
   (0x19) at frames 0x32 and 0x5A of animation 3 (and 0x35). Which sound that is has not been checked.
   When the game runs it: once a frame for a character playing that kind's animations. In: the character; speed,
   animation frames this frame.
   Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00576B20(Thing *t, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch ((u16)t->layers[1].motion) {
    /* 2 sounds. */
    case 3:
    case 0x35:
        MotEvent_Sound(0x32, t, 0, 0x19, speed);
        MotEvent_Sound(0x5A, t, 0, 0x19, speed);
        break;
    }
}

/* File 2's motion events of kind 0x14 (a Regis Licker; see Char_RunMotionEvents): the same effect as kind 0
   (func_00576470).
   When the game runs it: once a frame for a character playing that kind's animations. In: the character only (no
   speed). Out: nothing. File 1's copy is start_effect_for_motion_3_or_0x35.

   Games: File 2 only.
   Versions: Japanese. */
void func_00576F70(DrawObjFull *o) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 1 effect. */
    case 3:
    case 0x35:
        MotEvent_Effect(0x1A, o, 0, 0x14, 1);
        break;
    }
}

/* File 2's motion events of kind 0x1A (a Neptune, the shark; see Char_RunMotionEvents): a footstep at frame 0x24 of
   animation 1 (and 0x33) and at frame 0x28 of animation 2 (and 0x34).
   When the game runs it: once a frame for a character playing that kind's animations. In: the character; speed,
   animation frames this frame.
   Out: nothing. File 1's copy is motion1_2_kind2_audio_at_variant_frame.

   Games: File 2 only.
   Versions: Japanese. */
void func_005772D0(Thing *t, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch ((u16)t->layers[1].motion) {
    /* 1 footstep. */
    case 1:
    case 0x33:
        Actor_SoundAtFrame(0x24, t, 2, 0, speed);
        break;
    /* 1 footstep. */
    case 2:
    case 0x34:
        Actor_SoundAtFrame(0x28, t, 2, 0, speed);
        break;
    }
}

/* File 2's motion events of kind 0x23 (an enemy type not identified yet; see Char_RunMotionEvents): a sound at frame
   0x3C of animation 2 (and 0x34).
   When the game runs it: once a frame for a character playing that kind's animations. In: the character; speed,
   animation frames this frame.
   Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00577AE0(Thing *t, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch ((u16)t->layers[1].motion) {
    case 1:
    case 0x33:
        break;
    /* 1 sound. */
    case 2:
    case 0x34:
        MotEvent_Sound(0x3C, t, 2, 3, speed);
        break;
    }
}
