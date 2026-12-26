// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > tentacle tip > motion_events_f2.c */
/* The events in the motions of File 2's tentacle tip. */

#include "common.h"
#include "motion_events_f2.h"

/* Plays the sounds and effects of the motion that runs, at their frames.
   File 2 only. */
void TentacleTip_PlayMotionEvents(Thing *t, f32 speed) {
    TipSounds a = D_00249BF8;
    TipSounds b = D_00249C00;
    TipSounds c = D_00249C08;
    s8 n = ((TipMotionView *)t)->inWater;
    s8 range = n == 1 ? 0 : 2;

    switch (((TipMotionView *)t)->motion) {
    case 0x96:
        Enemy_PlaySoundAtFrame(0x5A, t, a.sound[n], range, speed);
        Enemy_PlaySoundAtFrame(0xAA, t, a.sound[n], range, speed);
        break;
    case 0x97:
        Enemy_PlaySoundAtFrame(0x14, t, a.sound[n], range, speed);
        Enemy_PlaySoundAtFrame(0x46, t, a.sound[n], range, speed);
        break;
    case 0x98:
    case 0x99:
        Enemy_PlaySoundAtFrame(0, t, a.sound[n], range, speed);
        break;
    case 0x9A:
        Enemy_PlaySoundAtFrame(8, t, a.sound[n], range, speed);
        Enemy_PlaySoundAtFrame(0x46, t, a.sound[n], range, speed);
        Enemy_PlaySoundAtFrame(0x82, t, 4, 0, speed);
        break;
    case 0x9C:
        Enemy_PlaySoundAtFrame(0xC, t, b.sound[n], 0, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(0xC, t, a.sound[n], range, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(0x1E, t, 0xB, 0, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0xC, t, b.sound[n], 0, speed);
        break;
    case 0xCB:
        Enemy_PlaySoundAtFrame(0x22, t, a.sound[n], range, speed);
        break;
    case 0xCC:
        Enemy_PlaySoundAtFrame(0, t, c.sound[n], 0, speed);
        Enemy_PlaySoundAtFrame(0x36, t, b.sound[n], 0, speed);
        break;
    case 0xFA:
    case 0xFB:
        Enemy_PlaySoundAtFrame(0x36, t, 7, 0, speed);
        break;
    case 0xFD:
        Enemy_PlaySoundAtFrame(0x10, t, b.sound[n], 0, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, b.sound[n], 0, speed);
        break;
    }
}
