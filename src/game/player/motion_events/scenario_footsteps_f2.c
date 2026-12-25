// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | game > player > motion events > scenario_footsteps_f2.c */
/* File 2's copy of scenario 28's (The Hive) motion events, footsteps of animations 0x64A and 0x64B (File 1's is in
   motion_events.c). It is a file of its own because File 2 builds it with another compiler (its cc line).

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
void Actor_SoundAtFrame(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);

/* The scenario motion events of scenario 28 (The Hive) in File 2: footsteps during animations 0x64A and 0x64B, two
   walking animations only that scenario uses (which scenes play them has not been checked). You hear the steps as the
   feet land.
   When the game runs it: once a frame for a character on motion set 10 in that scenario (MotionEvents_00570310).
   In: o, the character; speed. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 2 only.
   Versions: Japanese. */
void Char_PlayMotion64A64BFootsteps(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    case 0:
        break;
    /* 3 footsteps. */
    case 0x64A:
        Actor_SoundAtFrame(0x16, o, 0, 0, speed);
        Actor_SoundAtFrame(0x27, o, 0, 0, speed);
        Actor_SoundAtFrame(0x46, o, 0, 0, speed);
        break;
    /* 5 footsteps. */
    case 0x64B:
        Actor_SoundAtFrame(0x5D, o, 0, 0, speed);
        Actor_SoundAtFrame(0x7F, o, 0, 0, speed);
        Actor_SoundAtFrame(0xAC, o, 0, 0, speed);
        Actor_SoundAtFrame(0xC5, o, 0, 0, speed);
        Actor_SoundAtFrame(0xDC, o, 0, 0, speed);
        break;
    }
}
