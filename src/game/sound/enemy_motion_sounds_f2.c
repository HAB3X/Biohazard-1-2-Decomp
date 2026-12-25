/* FILE 2 ONLY | game > sound > enemy_motion_sounds_f2.c */
/* File 2's motion sounds of enemy types 13, 35 (probably the ivy) and 48 (probably the flying bug): the sound each
   motion plays as its animation passes set frames of the animation (Enemy_PlaySoundAtFrame: frame, enemy, sound,
   how many to pick from; 2 plays that sound or the next one, at random). You hear them from where the enemy is.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "motionm.h"


/* Plays the sounds of enemy type 35 (probably the ivy, the plant enemy; see the file top): motion 0x15E sound 8 on
   animation frame 16, 0x15F sound 3 or 4 (at random) on frame 36, 0x161 sound 5 on frame 4 (0x160 has none).

   When the game runs it: every frame, from the enemies' motion events. In: t, the enemy; speed, the animation's
   speed. Out: nothing.

   Name: worked out from what it does.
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

/* Plays the sounds of enemy type 13 (not identified yet; see docs/VALUES.md), by animation frame:
   - motion 0x65: sound 0 or 1 (at random) on frame 28;
   - motion 0xF0: sound 2 on frame 30, sound 4 on frame 96, sound 0 or 1 on frame 150;
   - motion 0x132: sound 2 on frames 8 and 94, sound 0 or 1 on frame 168.

   When the game runs it: every frame, from the enemies' motion events. In: t, the enemy; speed, the animation's
   speed. Out: nothing.

   Name: worked out from what it does.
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

/* Plays the sounds of enemy type 48 (probably the flying bug; see the file top): motion 0x64 sound 0 or 1 (at
   random each time) on animation frames 4, 12 and 20; motion 0x6E sound 4 on frame 2.

   When the game runs it: every frame, from the enemies' motion events. In: t, the enemy; speed, the animation's
   speed. Out: nothing.

   Name: worked out from what it does.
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
