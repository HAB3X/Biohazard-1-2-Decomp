/* FILE 2 ONLY | game > player > motion events > motion_events_paired_long_f2.c */
/* Three File 2 motion-event lists of other kinds of characters with the same events: a footstep and an effect in
   animations 1 and 2 (frame 0x16) and 0x33 and 0x34 (frame 0x18).

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "object.h"
#include "motion_events_paired_long_f2_decls.h"

void Actor_SoundAtFrame(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);

/* File 2's motion events of kind 0x1D (a G mutant; see Char_RunMotionEvents): a footstep and an effect (kind 0x41) in
   animations 1 and 2 at frame 0x16, and in 0x33 and 0x34 at frame 0x18.
   When the game runs it: once a frame for a character playing that kind's animations. In: the character; speed,
   animation frames this frame. Out: nothing. File 1's copy is motion1_2_paired_kind2_audio.

   Games: File 2 only.
   Versions: Japanese. */
void func_005774F0(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 1 footstep, 1 effect. */
    case 1:
    case 2:
        Actor_SoundAtFrame(0x16, o, 2, 0, speed);
        MotEvent_SpawnEffect41(0x16, o, 0, speed);
        break;
    /* 1 footstep, 1 effect. */
    case 0x33:
    case 0x34:
        Actor_SoundAtFrame(0x18, o, 2, 0, speed);
        MotEvent_SpawnEffect41(0x18, o, 0, speed);
        break;
    }
}

/* File 2's motion events of kind 0x3F (an enemy type not identified yet; see Char_RunMotionEvents): a footstep and an
   effect (kind 0x41) in animations 1 and 2 at frame 0x16, and in 0x33 and 0x34 at frame 0x18.
   When the game runs it: once a frame for a character playing that kind's animations. In: the character; speed,
   animation frames this frame. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00578840(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 1 footstep, 1 effect. */
    case 1:
    case 2:
        Actor_SoundAtFrame(0x16, o, 2, 0, speed);
        MotEvent_SpawnEffect41(0x16, o, 0, speed);
        break;
    /* 1 footstep, 1 effect. */
    case 0x33:
    case 0x34:
        Actor_SoundAtFrame(0x18, o, 2, 0, speed);
        MotEvent_SpawnEffect41(0x18, o, 0, speed);
        break;
    }
}

/* File 2's motion events of kind 0x40 (an enemy type not identified yet; see Char_RunMotionEvents): a footstep and an
   effect (kind 0x41) in animations 1 and 2 at frame 0x16, and in 0x33 and 0x34 at frame 0x18.
   When the game runs it: once a frame for a character playing that kind's animations. In: the character; speed,
   animation frames this frame. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00578900(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 1 footstep, 1 effect. */
    case 1:
    case 2:
        Actor_SoundAtFrame(0x16, o, 2, 0, speed);
        MotEvent_SpawnEffect41(0x16, o, 0, speed);
        break;
    /* 1 footstep, 1 effect. */
    case 0x33:
    case 0x34:
        Actor_SoundAtFrame(0x18, o, 2, 0, speed);
        MotEvent_SpawnEffect41(0x18, o, 0, speed);
        break;
    }
}
