/* FILE 2 ONLY | game > enemies > common > motion_events_unidentified_enemy_f2.c */
/* The animation events of enemy type 32 (not identified yet; a heavy enemy, by its footsteps that shake the camera),
   File 2: its sounds, footsteps and attacks, one list per animation. Enemy_RunMotionEvents reaches it through its
   type's row of the table in motion_events_f2.c.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "motionm.h"
#include "gamedecl.h"

void Actor_TriggerOnMotionFrame(s32 frame, void *t, s32 bit, f32 speed);

/* Plays the sounds, camera shakes and attacks of enemy type 32's animations.

   What the player sees and hears: the enemy's footsteps, growls and blows land on the right frames of each animation.
   When the game runs it: once a frame for each such enemy that is drawn.
   In: t, the enemy; speed, how fast its animation is playing. Out: nothing.

   How to read the list: the switch picks the animation being played (0x64, 0x65 and so on). Each line under it names a
   frame of that animation and what happens when the animation passes it:
        Enemy_PlaySoundAtFrame(frame, t, sound, n, speed)      a sound; n over 1 picks one of n sounds at random.
            Sounds 0 and 1 go with every step it takes; 0x35 to 0x37 are its voice.
        Actor_TriggerOnMotionFrame(frame, t, bit, speed)       sets one of its trigger bits (0 to 3); the same
            frames as the step sounds, so most likely the camera shake of a footstep (a guess)
        set_flag_or_sound_on_frame_crossing(frame, t, 0, n, speed)   its attack starts to hurt, with hit record n
   The variant with unk4 equal to 1 leaves out the voice in animation 0x64 and uses trigger bit 3 in animation 0xCE.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy32_PlayMotionEvents(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        if (t->unk4 != 1) {
            Enemy_PlaySoundAtFrame(0x36, t, 0x35, 3, speed);
            Enemy_PlaySoundAtFrame(0x9A, t, 0x35, 3, speed);
        }
        break;
    case 0x65:
        Enemy_PlaySoundAtFrame(0x48, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5C, t, 0, 2, speed);
        break;
    case 0x68:
        Enemy_PlaySoundAtFrame(0x12, t, 0x33, 0, speed);
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x50, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x9D, t, 0, 2, speed);
        break;
    case 0x69:
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x74, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x7A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xA8, t, 0, 2, speed);
        Actor_TriggerOnMotionFrame(0x1A, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x38, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x74, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x7A, t, 0, speed);
        Actor_TriggerOnMotionFrame(0xA8, t, 0, speed);
        break;
    case 0x6A:
        Enemy_PlaySoundAtFrame(4, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x46, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, 0, 2, speed);
        break;
    case 0x6B:
        Enemy_PlaySoundAtFrame(0x2C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x74, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xA2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xC2, t, 0, 2, speed);
        Actor_TriggerOnMotionFrame(1, t, 0, speed);
        break;
    case 0x96:
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x82, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xAC, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xBC, t, 0, 2, speed);
        Actor_TriggerOnMotionFrame(0x10, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x3E, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x4C, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x6E, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x82, t, 0, speed);
        Actor_TriggerOnMotionFrame(0xAC, t, 0, speed);
        Actor_TriggerOnMotionFrame(0xBC, t, 0, speed);
        break;
    case 0x97:
        Enemy_PlaySoundAtFrame(4, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x28, t, 0, 2, speed);
        Actor_TriggerOnMotionFrame(4, t, 1, speed);
        Actor_TriggerOnMotionFrame(0xE, t, 1, speed);
        Actor_TriggerOnMotionFrame(0x1E, t, 1, speed);
        Actor_TriggerOnMotionFrame(0x28, t, 1, speed);
        break;
    case 0x98:
        Enemy_PlaySoundAtFrame(0xE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x46, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0x35, 3, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0x35, 3, speed);
        Actor_TriggerOnMotionFrame(0xE, t, 1, speed);
        Actor_TriggerOnMotionFrame(0x18, t, 1, speed);
        Actor_TriggerOnMotionFrame(0x20, t, 1, speed);
        Actor_TriggerOnMotionFrame(0x2E, t, 1, speed);
        Actor_TriggerOnMotionFrame(0x46, t, 1, speed);
        Actor_TriggerOnMotionFrame(0x5E, t, 1, speed);
        break;
    case 0x99:
    case 0x9A:
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x60, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x8C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0x35, 3, speed);
        Enemy_PlaySoundAtFrame(0x60, t, 0x35, 3, speed);
        Actor_TriggerOnMotionFrame(0x1E, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x2A, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x3C, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x4A, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x60, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x78, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x8C, t, 0, speed);
        break;
    case 0x9B:
        Enemy_PlaySoundAtFrame(0x36, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x7C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x96, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xB4, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xEA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xF6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x126, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x13A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x168, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x178, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x192, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x19A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A8, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x28, t, 0x35, 3, speed);
        Enemy_PlaySoundAtFrame(0x60, t, 0x35, 3, speed);
        Enemy_PlaySoundAtFrame(0x9C, t, 0x35, 3, speed);
        Enemy_PlaySoundAtFrame(0xC0, t, 0x35, 3, speed);
        Enemy_PlaySoundAtFrame(0x150, t, 0x35, 3, speed);
        Enemy_PlaySoundAtFrame(0x19E, t, 0x35, 3, speed);
        Actor_TriggerOnMotionFrame(0x126, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x19E, t, 0, speed);
        break;
    case 0x9D:
    case 0x9E:
        Enemy_PlaySoundAtFrame(0x18, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x56, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x7C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x7E, t, 0, 2, speed);
        Actor_TriggerOnMotionFrame(0x18, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x26, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x3A, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x3C, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x56, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x5E, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x7C, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x7E, t, 0, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(0x26, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x5C, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xC2, t, 0, 2, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x28, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x74, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x9C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xBA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xD0, t, 0, 2, speed);
        Actor_TriggerOnMotionFrame(0x28, t, 2, speed);
        Actor_TriggerOnMotionFrame(0x34, t, 2, speed);
        Actor_TriggerOnMotionFrame(0x4A, t, 2, speed);
        Actor_TriggerOnMotionFrame(0x5A, t, 2, speed);
        Actor_TriggerOnMotionFrame(0x74, t, 2, speed);
        Actor_TriggerOnMotionFrame(0x9C, t, 2, speed);
        Actor_TriggerOnMotionFrame(0xBA, t, 2, speed);
        set_flag_or_sound_on_frame_crossing(0x1C, t, 0, 0xBC, speed);
        set_flag_or_sound_on_frame_crossing(0x26, t, 0, 0xBE, speed);
        set_flag_or_sound_on_frame_crossing(0x3A, t, 0, 0xBB, speed);
        set_flag_or_sound_on_frame_crossing(0x48, t, 0, 0xBD, speed);
        set_flag_or_sound_on_frame_crossing(0x62, t, 0, 0xBC, speed);
        set_flag_or_sound_on_frame_crossing(0x68, t, 0, 0xBE, speed);
        set_flag_or_sound_on_frame_crossing(0x88, t, 0, 0xBB, speed);
        set_flag_or_sound_on_frame_crossing(0x92, t, 0, 0xBD, speed);
        break;
    case 0xCD:
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0x33, 0, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x64, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x82, t, 0, 2, speed);
        Actor_TriggerOnMotionFrame(0x5E, t, 2, speed);
        break;
    case 0xCE:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0x33, 0, speed);
        Enemy_PlaySoundAtFrame(0x62, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x70, t, 2, 0, speed);
        if (t->unk4 == 1) {
            Actor_TriggerOnMotionFrame(0x70, t, 3, speed);
        } else {
            Actor_TriggerOnMotionFrame(0x70, t, 2, speed);
        }
        break;
    case 0xCF:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0x33, 0, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x48, t, 2, 0, speed);
        Actor_TriggerOnMotionFrame(0x48, t, 2, speed);
        break;
    case 0xDC:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x4E, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x6C, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x9A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xB2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xDC, t, 0, 2, speed);
        Actor_TriggerOnMotionFrame(0x12, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x1C, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x2A, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x34, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x9A, t, 0, speed);
        Actor_TriggerOnMotionFrame(0xB2, t, 0, speed);
        Actor_TriggerOnMotionFrame(0xDC, t, 0, speed);
        break;
    case 0xDD:
        Enemy_PlaySoundAtFrame(1, t, 0x30, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x46, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x58, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6A, t, 0, 2, speed);
        Actor_TriggerOnMotionFrame(2, t, 1, speed);
        break;
    case 0xDE:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xB2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xB8, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0xCA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xEA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x104, t, 0, 2, speed);
        Actor_TriggerOnMotionFrame(0x12, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x1C, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x2A, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x34, t, 0, speed);
        Actor_TriggerOnMotionFrame(0xB2, t, 0, speed);
        Actor_TriggerOnMotionFrame(0xCA, t, 0, speed);
        Actor_TriggerOnMotionFrame(0xEA, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x104, t, 0, speed);
        break;
    case 0xE0:
        Enemy_PlaySoundAtFrame(1, t, 0x30, 2, speed);
        Enemy_PlaySoundAtFrame(0x58, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x70, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x96, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xA6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xB4, t, 0, 2, speed);
        break;
    case 0x133:
        Enemy_PlaySoundAtFrame(0x3C, t, 0x32, 0, speed);
        Enemy_PlaySoundAtFrame(0x9E, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0xB4, t, 4, 0, speed);
        Actor_TriggerOnMotionFrame(0x9E, t, 2, speed);
        break;
    case 0x134:
        Enemy_PlaySoundAtFrame(0x32, t, 0x35, 3, speed);
        Enemy_PlaySoundAtFrame(0x8A, t, 0x35, 3, speed);
        break;
    }
}
