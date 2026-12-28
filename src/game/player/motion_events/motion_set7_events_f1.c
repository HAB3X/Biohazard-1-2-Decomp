/* FILE 1 ONLY | game > player > motion events > motion_set7_events_f1.c */
/* File 1's motion-event list of motion set 7. File 2's is in motion_events_set2_f2.c.

   The lists follow motion_events.c's file top (an animation is a "motion"; an event fires on the game frame the
   animation passes its animation frame; the comment over each case counts what fires).

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"
#include "item.h"
#include "object.h"
#include "room.h"
#include "job.h"
#include "message.h"

/* An actor as the motion dispatchers read it: its motion layers and the few members their conditions test. */
typedef struct {
    u8 pad0[0x8 - 0x0];
    u8 unk8;                    /* 0x8 */
    u8 unk9;                    /* 0x9 */
    u8 unkA;                    /* 0xA */
    u8 padB[0x1E4 - 0xB];
    ThingLayer layers[4];       /* 0x1E4 */
    u8 pad264[CHR(0xBCD) - CHR(0x264)];
    u8 unkBCD;                  /* 0xBCD */
    u8 padBCE[CHR(0xCE2) - CHR(0xBCE)];
    u8 unkCE2;                  /* 0xCE2 */
    u8 padCE3[0xF78 - 0xCE3];
    s32 unkF78;                 /* 0xF78 */
    u8 padF7C[0xF80 - 0xF7C];
    s32 unkF80;                 /* 0xF80 */
} MotionActor;

void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, u16 b, s32 c, f32 speed);
void MotEvent_Footstep(s32 frame, MotionActor *t, s32 se, f32 speed);
void MotEvent_Sound(s32 frame, MotionActor *t, s32 n, s32 base, f32 speed);

/* File 1's motion events of motion set 7: footsteps, sounds and effects of the layer-1 animations 0x65 to 0x68, 0x6B,
   0x122 to 0x124 and 0x12C.
   What the animations show, judged by their events (the game's data has no names for them): 0x65 to 0x68 are walking
   and running (footsteps with a puff effect at the foot), 0x12C a few quick steps; the others have no events.
   When the game runs it: once a frame for a character on motion set 7 (MotionEvents_Dispatch, motion_events.c).
   In: the character; speed, animation frames this frame. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void MotionEvents_Set7(MotionActor *t, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch ((u16)t->layers[1].motion) {
    /* 3 footsteps, 3 effects. */
    case 0x65:
        MotEvent_Footstep(0x2E, t, 0, speed);
        MotEvent_Footstep(0x56, t, 0, speed);
        MotEvent_Footstep(0x7E, t, 0, speed);
        MotEvent_Effect(0x2E, (DrawObjFull *)t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x56, (DrawObjFull *)t, 6, 0x82, 0, speed);
        MotEvent_Effect(0x7E, (DrawObjFull *)t, 6, 0x81, 0, speed);
        break;
    /* 4 footsteps, 4 effects. */
    case 0x66:
        MotEvent_Footstep(0x16, t, 0, speed);
        MotEvent_Footstep(0x4E, t, 0, speed);
        MotEvent_Footstep(0x84, t, 0, speed);
        MotEvent_Footstep(0xB4, t, 0, speed);
        MotEvent_Effect(0x16, (DrawObjFull *)t, 6, 0x41, 0, speed);
        MotEvent_Effect(0x4E, (DrawObjFull *)t, 6, 0x42, 0, speed);
        MotEvent_Effect(0x84, (DrawObjFull *)t, 6, 0x41, 0, speed);
        MotEvent_Effect(0xB4, (DrawObjFull *)t, 6, 0x42, 0, speed);
        break;
    /* 2 footsteps, 1 sound, 2 effects. */
    case 0x67:
        MotEvent_Footstep(0x1C, t, 1, speed);
        MotEvent_Footstep(0x34, t, 1, speed);
        MotEvent_Sound(0x3A, t, 2, 8, speed);
        MotEvent_Effect(0x1C, (DrawObjFull *)t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x34, (DrawObjFull *)t, 6, 0x82, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x68:
        MotEvent_Footstep(8, t, 0, speed);
        MotEvent_Footstep(0x18, t, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
        break;
    /* 3 footsteps. */
    case 0x12C:
        MotEvent_Footstep(0xE, t, 0, speed);
        MotEvent_Footstep(0x2A, t, 0, speed);
        MotEvent_Footstep(0x34, t, 0, speed);
        break;
    }
}
