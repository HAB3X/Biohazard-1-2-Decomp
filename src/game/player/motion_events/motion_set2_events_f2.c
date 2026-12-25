/* FILE 2 ONLY | game > player > motion events > motion_set2_events_f2.c */
/* File 2's motion-event list of motion set 2. File 1's is in motion_events_set2.c.

   The lists follow motion_events.c's file top (an animation is a "motion"; an event fires on the game frame the
   animation passes its animation frame; the comment over each case counts what fires).

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "motionbank.h"
#include "actor_f2.h"
#include "effect.h"
#include "job.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "options.h"
#include "message.h"

/* File 2's motion events of motion set 2: footsteps, sounds, attack events and effects of the layer-1 animations, then
   the footsteps of the layer-0 animations. The empty cases are kept so the switch builds the original's jump table (a
   list of where each case starts).
   When the game runs it: once a frame for a character on motion set 2 (MotionEvents_Dispatch, motion_events.c).
   In: the character; speed, animation frames this frame. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void MotionEvents_Set2(BankMotionActor *t, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch ((u16)t->layers[1].motion) {
    /* 3 footsteps, 3 effects. */
    case 0x65:
        Actor_SoundAtFrame(0x1E, t, 0, 0, speed);
        Actor_SoundAtFrame(0x48, t, 0, 0, speed);
        Actor_SoundAtFrame(0x7C, t, 0, 0, speed);
        MotEvent_Effect(0x1E, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x48, t, 6, 0x82, 0, speed);
        MotEvent_Effect(0x7C, t, 6, 0x81, 0, speed);
        break;
    /* 4 footsteps, 4 effects. */
    case 0x66:
        Actor_SoundAtFrame(0x1A, t, 0, 0, speed);
        Actor_SoundAtFrame(0x48, t, 0, 0, speed);
        Actor_SoundAtFrame(0x76, t, 0, 0, speed);
        Actor_SoundAtFrame(0xA2, t, 0, 0, speed);
        MotEvent_Effect(0x1A, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0x48, t, 6, 0x42, 0, speed);
        MotEvent_Effect(0x76, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0xA2, t, 6, 0x42, 0, speed);
        break;
    /* 2 footsteps, 1 sound, 2 effects. */
    case 0x67:
        Actor_SoundAtFrame(0x1C, t, 1, 0, speed);
        Actor_SoundAtFrame(0x32, t, 1, 0, speed);
        MotEvent_Sound(0x3A, t, 2, 8, speed);
        MotEvent_Effect(0x1C, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x32, t, 6, 0x82, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x68:
        Actor_SoundAtFrame(8, t, 0, 0, speed);
        Actor_SoundAtFrame(0x12, t, 0, 0, speed);
        break;
    case 0x6B:
        break;
    case 0x122:
        break;
    case 0x123:
        break;
    case 0x124:
        break;
    case 0x173:
        break;
    case 0x175:
        break;
    case 0x176:
        break;
    case 0x177:
        break;
    case 0x178:
        break;
    case 0x179:
        break;
    /* 1 footstep, 1 sound, 2 attack events. */
    case 0x12D:
        Actor_SoundAtFrame(0x34, t, 0, 0, speed);
        MotEvent_Sound(0x10, t, 2, 3, speed);
        MotEvent_Attack(0xE, t, 0, 0x78, speed);
        MotEvent_Attack(0x16, t, 3, 0, speed);
        break;
    /* 1 footstep, 1 sound, 4 attack events. */
    case 0x12F:
        MotEvent_Sound(0x1E, t, 2, 3, speed);
        Actor_SoundAtFrame(0x2E, t, 0, 0, speed);
        MotEvent_Attack(0xA, t, 0, 0x83, speed);
        MotEvent_Attack(0x26, t, 3, 0, speed);
        MotEvent_Attack(0x28, t, 0, 0x84, speed);
        MotEvent_Attack(0x32, t, 3, 0, speed);
        break;
    /* 1 footstep. */
    case 0x130:
        Actor_SoundAtFrame(0x20, t, 0, 0, speed);
        break;
    /* 1 footstep. */
    case 0x172:
        Actor_SoundAtFrame(0x10, t, 0, 0, speed);
        break;
    /* Same events as motion 0x172. */
    case 0x174:
        Actor_SoundAtFrame(0x10, t, 0, 0, speed);
        break;
    }

    /* the events of the animation now on layer 0 */
    switch ((u16)t->layers[0].motion) {
    /* 2 footsteps. */
    case 0x11F:
        Actor_SoundAtMainFrame(0x1C, t, 0, 0, speed);
        Actor_SoundAtMainFrame(0x4E, t, 0, 0, speed);
        break;
    /* Same events as motion 0x11F. */
    case 0x120:
        Actor_SoundAtMainFrame(0x1C, t, 0, 0, speed);
        Actor_SoundAtMainFrame(0x4E, t, 0, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x121:
        Actor_SoundAtMainFrame(0x24, t, 0, 0, speed);
        Actor_SoundAtMainFrame(0x54, t, 0, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x122:
        Actor_SoundAtMainFrame(0x38, t, 0, 0, speed);
        Actor_SoundAtMainFrame(0x70, t, 0, 0, speed);
        break;
    /* 1 footstep. */
    case 0x17A:
        Actor_SoundAtMainFrame(0xA, t, 0, 0, speed);
        break;
    /* 1 footstep. */
    case 0x17B:
        Actor_SoundAtMainFrame(8, t, 0, 0, speed);
        break;
    }
}
