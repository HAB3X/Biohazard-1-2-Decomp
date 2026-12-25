/* FILE 2 ONLY | game > sound > severed_arms_motion_events_f2.c */
/* The severed arms' sounds and attack timing, played as their animations pass set frames (File 2).

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "uiscreen.h"
#include "motionm.h"

/* Plays the severed arms' sounds and switches their attack on and off as their animations pass set frames. In its
   motions (0x64 to 0x66) it plays sound 0 on frames 2, 62, 122 and 182 (one of four at random) and sound 0x32 on
   frame 210; its attack can hurt from frame 4 (with sound 0x5E as it starts) until frame 2 of the next pass. Motions
   0x6F and 0x72 play sound 4 on frame 14; motions 0x70 and 0x73 sound 0x30 on frame 2.

   When the game runs it: every frame, from the enemies' motion events, for the severed arms. In: t, the arms; speed,
   the animation's speed. Out: nothing.

   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 1 reads the motion from layers[0].

   Games: File 2 only.
   Versions: Japanese. */
void SeveredArms_PlayMotionEvents(Thing *t, f32 speed) {
    switch (((DrawObjFull *)t)->unk1F2) {
    case 0x64:
    case 0x65:
    case 0x66:
        Enemy_PlaySoundAtFrame(2, t, 0, 4, speed);
        Enemy_PlaySoundAtFrame(0x3E, t, 0, 4, speed);
        Enemy_PlaySoundAtFrame(0x7A, t, 0, 4, speed);
        Enemy_PlaySoundAtFrame(0xB6, t, 0, 4, speed);
        Enemy_PlaySoundAtFrame(0xD2, t, 0x32, 2, speed);
        Enemy_SetAttackAtFrame(4, t, 0, 0x5E, speed);
        Enemy_SetAttackAtFrame(2, t, 2, 0, speed);
        break;
    case 0x6F:
    case 0x72:
        Enemy_PlaySoundAtFrame(0xE, t, 4, 0, speed);
        break;
    case 0x70:
    case 0x73:
        Enemy_PlaySoundAtFrame(2, t, 0x30, 2, speed);
        break;
    }
}
