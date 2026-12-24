/* FILE 2 ONLY | game > sound > enemy_motion_sounds_f2.c */
/* File 2's motion sounds of enemy types 13, 35 (probably the ivy) and 48 (probably the flying bug): the sound each
   motion plays as its animation passes set frames (Enemy_PlaySoundAtFrame: frame, enemy, sound, how many to pick
   from).

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "motionm.h"


/* Plays enemy type 35's sounds: motion 0x15E sound 8 on frame 16, 0x15F sound 3 on frame 36, 0x161 sound 5 on frame
   4 (0x160 has none).

   When the game runs it: every frame, from the enemies' motion events. In: t, the enemy; speed, the animation's
   speed. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy35_PlayMotionEvents(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x15E:
        Enemy_PlaySoundAtFrame(0x10, t, 8, 0, speed);
        break;
    case 0x15F:
        Enemy_PlaySoundAtFrame(0x24, t, 3, 2, speed);
        break;
    case 0x160:
        break;
    case 0x161:
        Enemy_PlaySoundAtFrame(4, t, 5, 0, speed);
        break;
    }
}

/* Plays enemy type 13's sounds for motions 0x65, 0xF0 and 0x132, each on its own frames.

   When the game runs it: every frame, from the enemies' motion events. In: t, the enemy; speed, the animation's
   speed. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy13_PlayMotionEvents(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x65:
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        break;
    case 0xF0:
        Enemy_PlaySoundAtFrame(0x1E, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x60, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x96, t, 0, 2, speed);
        break;
    case 0x132:
        Enemy_PlaySoundAtFrame(8, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0xA8, t, 0, 2, speed);
        break;
    }
}

/* Plays enemy type 48's sounds: motion 0x64 sound 0 on frames 4, 12 and 20; motion 0x6E sound 4 on frame 2.

   When the game runs it: every frame, from the enemies' motion events. In: t, the enemy; speed, the animation's
   speed. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy48_PlayMotionEvents(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        Enemy_PlaySoundAtFrame(4, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xC, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        break;
    case 0x6E:
        Enemy_PlaySoundAtFrame(2, t, 4, 0, speed);
        break;
    }
}
