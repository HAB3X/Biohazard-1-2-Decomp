// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > player > motion events > motion_events_set2_f2.c */
/* File 2's motion-event list of motion set 7 (the file's name is old). File 1's is in motion_set7_events_f1.c.

   The lists follow motion_events.c's file top (an animation is a "motion"; an event fires on the game frame the
   animation passes its animation frame; the comment over each case counts what fires).

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "vu0.h"
#include "gamedecl.h"
#include "motion_events_set2_f2_decls.h"

void Actor_SoundAtFrame(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);

/* File 2's motion events of motion set 7: footsteps, sounds and effects of the layer-1 animations 0x65 to 0x68, 0x6B,
   0x122 to 0x124 and 0x12C.
   What the animations show, judged by their events (the game's data has no names for them): 0x65 to 0x68 are walking
   and running (footsteps with a puff effect at the foot), 0x12C a few quick steps; the others have no events.
   When the game runs it: once a frame for a character on motion set 7 (MotionEvents_Dispatch, motion_events.c).
   In: the character; speed, animation frames this frame. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void MotionEvents_Set7(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 3 footsteps, 3 effects. */
    case 0x65:
        Actor_SoundAtFrame(46, o, 0, 0, speed);
        Actor_SoundAtFrame(86, o, 0, 0, speed);
        Actor_SoundAtFrame(126, o, 0, 0, speed);
        MotEvent_Effect(46, o, 6, 129, 0, speed);
        MotEvent_Effect(86, o, 6, 130, 0, speed);
        MotEvent_Effect(126, o, 6, 129, 0, speed);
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
    /* 2 footsteps, 1 sound, 2 effects. */
    case 0x67:
        Actor_SoundAtFrame(28, o, 1, 0, speed);
        Actor_SoundAtFrame(52, o, 1, 0, speed);
        MotEvent_Sound(58, o, 2, 8, speed);
        MotEvent_Effect(28, o, 6, 129, 0, speed);
        MotEvent_Effect(52, o, 6, 130, 0, speed);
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
        break;
    /* 3 footsteps, 1 sound. */
    case 0x12C:
        MotEvent_Sound(14, o, 0, 16, speed);
        Actor_SoundAtFrame(12, o, 0, 0, speed);
        Actor_SoundAtFrame(38, o, 0, 0, speed);
        Actor_SoundAtFrame(48, o, 0, 0, speed);
        break;
    }
}
