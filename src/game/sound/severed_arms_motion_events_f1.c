/* FILE 1 ONLY | game > sound > severed_arms_motion_events_f1.c */
/* GAME.BIN (File 1 only): actor ticks, light and effect constructors, the menu's player cycle and its backdrop pass. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "uiscreen.h"
#include "motionm.h"

/* For motions 0x64-0x66, 0x6F/0x72 and 0x70/0x73 requests the frame-crossing sounds and collision events with the
   given playback speed.
   File 1 only. */
void SeveredArms_PlayMotionEvents(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
    case 0x65:
    case 0x66:
        Enemy_PlaySoundAtFrame(2, t, 0, 4, speed);
        Enemy_PlaySoundAtFrame(0x3E, t, 0, 4, speed);
        Enemy_PlaySoundAtFrame(0x7A, t, 0, 4, speed);
        Enemy_PlaySoundAtFrame(0xB6, t, 0, 4, speed);
        Enemy_PlaySoundAtFrame(0xD2, t, 0x32, 2, speed);
        set_flag_or_sound_on_frame_crossing(4, t, 0, 0x5E, speed);
        set_flag_or_sound_on_frame_crossing(2, t, 2, 0, speed);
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
