/* BOTH GAMES | game > player > motion events > motion_events_set2.c */
/* File 1's motion-event list of motion set 2 (File 2's own is in motion_set2_events_f2.c).

   The lists follow motion_events.c's file top (an animation is a "motion"; an event fires on the game frame the
   animation passes its animation frame; the comment over each case counts what fires).

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "shot.h"
#include "savedtarget.h"
#include "motion.h"
#include "model.h"
#include "relation.h"
#include "room.h"
#include "motion_events_set2_decls.h"

/* NOT USED BY FILE 2: its own is in game/player/motion_events/motion_set2_events_f2.c. */
/* File 1's motion events of motion set 2: footsteps, sounds, attack events and effects of the layer-1 animations, then
   of the layer-0 animations. File 2 builds its own copy (motion_set2_events_f2.c) and skips this one.
   What the animations show, judged by their events (the game's data has no names for them): 0x65 to 0x68 are walking
   and running (footsteps with a puff effect at the foot), 0x12D a blow (two attack events), the rest short steps.
   When the game runs it: once a frame for a character on motion set 2 (MotionEvents_Dispatch, motion_events.c).
   In: the character; speed, animation frames this frame. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void MotionEvents_Set2(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 3 footsteps, 3 effects. */
    case 0x65:
        MotEvent_Footstep(0x1E, o, 0, speed);
        MotEvent_Footstep(0x48, o, 0, speed);
        MotEvent_Footstep(0x7C, o, 0, speed);
        MotEvent_Effect(0x1E, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x48, o, 6, 0x82, 0, speed);
        MotEvent_Effect(0x7C, o, 6, 0x81, 0, speed);
        break;
    /* 4 footsteps, 4 effects. */
    case 0x66:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x48, o, 0, speed);
        MotEvent_Footstep(0x76, o, 0, speed);
        MotEvent_Footstep(0xA2, o, 0, speed);
        MotEvent_Effect(0x1A, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0x48, o, 6, 0x42, 0, speed);
        MotEvent_Effect(0x76, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0xA2, o, 6, 0x42, 0, speed);
        break;
    /* 2 footsteps, 1 sound, 2 effects. */
    case 0x67:
        MotEvent_Footstep(0x1C, o, 1, speed);
        MotEvent_Footstep(0x32, o, 1, speed);
        MotEvent_Sound(0x3A, o, 2, 8, speed);
        MotEvent_Effect(0x1C, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x32, o, 6, 0x82, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x68:
        MotEvent_Footstep(0x8, o, 0, speed);
        MotEvent_Footstep(0x12, o, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
    case 0x173:
    case 0x175:
    case 0x176:
    case 0x177:
    case 0x178:
    case 0x179:
        break;
    /* 1 footstep, 1 sound, 2 attack events. */
    case 0x12D:
        MotEvent_Footstep(0x34, o, 0, speed);
        MotEvent_Sound(0x10, o, 2, 3, speed);
        MotEvent_Attack(0xE, o, 0, 0x78, speed);
        MotEvent_Attack(0x16, o, 3, 0, speed);
        break;
    /* 1 footstep. */
    case 0x172:
        MotEvent_Footstep(0x10, o, 0, speed);
        break;
    /* Same events as motion 0x172. */
    case 0x174:
        MotEvent_Footstep(0x10, o, 0, speed);
        break;
    }
    /* the events of the animation now on layer 0 */
    switch (o->motionTracks[0].motion) {
    /* 1 footstep. */
    case 0x17A:
        MotEvent_Footstep(0xA, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0x17B:
        MotEvent_Footstep(0x8, o, 0, speed);
        break;
    }
}
