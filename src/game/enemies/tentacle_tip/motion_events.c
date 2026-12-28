// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > enemies > tentacle tip > motion_events.c */
/* The events in the motions of the tentacle tip. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "motion_events_decls.h"


/* Plays the tentacle tip's sounds as its motion passes the frames they belong to. Three of them have one sound on land
   and one in the water (0 or 16, 2 or 15, 10 or 15); on land the first is picked at random from two. The case numbers
   are the ids of its motions; what each shows is not known.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void TentacleTip_PlayMotionEvents(DrawObjFull *o, f32 speed) {
    MotionSoundPair sound0 = D_0023AC08;
    MotionSoundPair sound2 = D_0023AC10;
    MotionSoundPair sound10 = D_0023AC18;
    s8 inWater;
    s8 choices;

    inWater = o->inWater;
    if (inWater == 1) {
        choices = 0; /* always the one sound */
    } else {
        choices = 2; /* that sound or the next one, at random */
    }
    switch (o->motionTracks[0].motion) {
    case 0x96:
        Enemy_PlaySoundAtFrame(90, o, sound0.v[inWater], choices, speed);
        Enemy_PlaySoundAtFrame(170, o, sound0.v[inWater], choices, speed);
        break;
    case 0x97:
        Enemy_PlaySoundAtFrame(20, o, sound0.v[inWater], choices, speed);
        Enemy_PlaySoundAtFrame(70, o, sound0.v[inWater], choices, speed);
        break;
    case 0x98:
    case 0x99:
        Enemy_PlaySoundAtFrame(0, o, sound0.v[inWater], choices, speed);
        break;
    case 0x9A:
        Enemy_PlaySoundAtFrame(8, o, sound0.v[inWater], choices, speed);
        Enemy_PlaySoundAtFrame(70, o, sound0.v[inWater], choices, speed);
        Enemy_PlaySoundAtFrame(130, o, 4, 0, speed);
        break;
    case 0x9C:
        Enemy_PlaySoundAtFrame(12, o, sound2.v[inWater], 0, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(12, o, sound0.v[inWater], choices, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(30, o, 11, 0, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(12, o, sound2.v[inWater], 0, speed);
        break;
    case 0xCB:
        Enemy_PlaySoundAtFrame(34, o, sound0.v[inWater], choices, speed);
        break;
    case 0xCC:
        Enemy_PlaySoundAtFrame(0, o, sound10.v[inWater], 0, speed);
        Enemy_PlaySoundAtFrame(54, o, sound2.v[inWater], 0, speed);
        break;
    case 0xFA:
    case 0xFB:
        Enemy_PlaySoundAtFrame(54, o, 7, 0, speed);
        break;
    case 0xFD:
        Enemy_PlaySoundAtFrame(16, o, sound2.v[inWater], 0, speed);
        Enemy_PlaySoundAtFrame(30, o, sound2.v[inWater], 0, speed);
        break;
    }
}
