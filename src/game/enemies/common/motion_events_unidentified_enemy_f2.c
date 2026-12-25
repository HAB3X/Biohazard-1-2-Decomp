/* FILE 2 ONLY | game > enemies > common > motion_events_unidentified_enemy_f2.c */
/* The animation events of enemy type 32 (a fan's notes call type 32 the elephant; File 2 has a model for it; not
   checked further; a heavy enemy, by its footsteps that shake the camera),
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
            Sounds 0 and 1 go with every step it takes; 0x35 to 0x37 are its voice. What sounds 2, 4, 5, 0x30, 0x32
            and 0x33 are is not known yet.
        Actor_TriggerOnMotionFrame(frame, t, bit, speed)       sets one of its four on/off marks (numbered 0 to 3)
            for other code to see. Mark 0 falls on the same frames as the step sounds, so most likely it shakes the
            camera for a footstep (a guess); what marks 1 to 3 start is not known yet.
        Enemy_SetAttackAtFrame(frame, t, 0, n, speed)          its attack starts to hurt, and sound n plays
   What each animation shows (a walk, an attack) is not known yet; the comment on each animation says what its list
   holds. A variant is a version of the enemy type with its own looks or moves; the one whose set of step functions
   (picked by a value of its own, unk4) is set 1 leaves out the voice in animation 0x64 and uses mark 3 in animation
   0xCE. File 2's Enemy_RunMotionEvents calls it every frame through its table of event lists.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy32_PlayMotionEvents(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64: /* its voice */
        if (t->unk4 != 1) {
            Enemy_PlaySoundAtFrame(0x36, t, 0x35, 3, speed);
            Enemy_PlaySoundAtFrame(0x9A, t, 0x35, 3, speed);
        }
        break;
    case 0x65: /* 2 step sounds */
        Enemy_PlaySoundAtFrame(0x48, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5C, t, 0, 2, speed);
        break;
    case 0x68: /* 3 step sounds, sound 0x33 */
        Enemy_PlaySoundAtFrame(0x12, t, 0x33, 0, speed);
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x50, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x9D, t, 0, 2, speed);
        break;
    case 0x69: /* 5 step sounds, mark 0 5 times */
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
    case 0x6A: /* 5 step sounds */
        Enemy_PlaySoundAtFrame(4, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x46, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, 0, 2, speed);
        break;
    case 0x6B: /* 5 step sounds, mark 0 */
        Enemy_PlaySoundAtFrame(0x2C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x74, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xA2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xC2, t, 0, 2, speed);
        Actor_TriggerOnMotionFrame(1, t, 0, speed);
        break;
    case 0x96: /* 7 step sounds, mark 0 7 times */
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
    case 0x97: /* 4 step sounds, mark 1 4 times */
        Enemy_PlaySoundAtFrame(4, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x28, t, 0, 2, speed);
        Actor_TriggerOnMotionFrame(4, t, 1, speed);
        Actor_TriggerOnMotionFrame(0xE, t, 1, speed);
        Actor_TriggerOnMotionFrame(0x1E, t, 1, speed);
        Actor_TriggerOnMotionFrame(0x28, t, 1, speed);
        break;
    case 0x98: /* 6 step sounds, its voice, mark 1 6 times */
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
    case 0x99: /* the same list as the next animation */
    case 0x9A: /* 7 step sounds, its voice, mark 0 7 times */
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
    case 0x9B: /* 14 step sounds, its voice, mark 0 twice */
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
    case 0x9D: /* the same list as the next animation */
    case 0x9E: /* 8 step sounds, mark 0 8 times */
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
    case 0xC9: /* 3 step sounds, sound 5 */
        Enemy_PlaySoundAtFrame(0x26, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x5C, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xC2, t, 0, 2, speed);
        break;
    case 0xCA: /* 8 step sounds, mark 2 7 times, 8 attack starts */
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
        Enemy_SetAttackAtFrame(0x1C, t, 0, 0xBC, speed);
        Enemy_SetAttackAtFrame(0x26, t, 0, 0xBE, speed);
        Enemy_SetAttackAtFrame(0x3A, t, 0, 0xBB, speed);
        Enemy_SetAttackAtFrame(0x48, t, 0, 0xBD, speed);
        Enemy_SetAttackAtFrame(0x62, t, 0, 0xBC, speed);
        Enemy_SetAttackAtFrame(0x68, t, 0, 0xBE, speed);
        Enemy_SetAttackAtFrame(0x88, t, 0, 0xBB, speed);
        Enemy_SetAttackAtFrame(0x92, t, 0, 0xBD, speed);
        break;
    case 0xCD: /* 5 step sounds, sound 0x33, mark 2 */
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0x33, 0, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x64, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x82, t, 0, 2, speed);
        Actor_TriggerOnMotionFrame(0x5E, t, 2, speed);
        break;
    case 0xCE: /* 2 step sounds, sounds 0x33 and 2, mark 2, mark 3 */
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
    case 0xCF: /* 2 step sounds, sounds 0x33 and 2, mark 2 */
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0x33, 0, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x48, t, 2, 0, speed);
        Actor_TriggerOnMotionFrame(0x48, t, 2, speed);
        break;
    case 0xDC: /* 7 step sounds, sound 5, mark 0 7 times */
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
    case 0xDD: /* 6 step sounds, sound 0x30, mark 1 */
        Enemy_PlaySoundAtFrame(1, t, 0x30, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x46, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x58, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6A, t, 0, 2, speed);
        Actor_TriggerOnMotionFrame(2, t, 1, speed);
        break;
    case 0xDE: /* 8 step sounds, sound 5, mark 0 8 times */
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
    case 0xE0: /* 5 step sounds, sound 0x30 */
        Enemy_PlaySoundAtFrame(1, t, 0x30, 2, speed);
        Enemy_PlaySoundAtFrame(0x58, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x70, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x96, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xA6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xB4, t, 0, 2, speed);
        break;
    case 0x133: /* sounds 0x32 and 4, mark 2 */
        Enemy_PlaySoundAtFrame(0x3C, t, 0x32, 0, speed);
        Enemy_PlaySoundAtFrame(0x9E, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0xB4, t, 4, 0, speed);
        Actor_TriggerOnMotionFrame(0x9E, t, 2, speed);
        break;
    case 0x134: /* its voice */
        Enemy_PlaySoundAtFrame(0x32, t, 0x35, 3, speed);
        Enemy_PlaySoundAtFrame(0x8A, t, 0x35, 3, speed);
        break;
    }
}
