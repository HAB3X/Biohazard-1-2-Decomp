// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > enemies > zombie > zombie_hold_set_offset_f2.c */
/* The zombie, File 2: a zombie that stays at one spot and grabs whoever touches it.

   Games: File 2 only.
   Versions: Japanese. */

#include "zombie_f1.h"

/* A zombie stays at its spot, groans now and then, and grabs a character who touches it.

   What the player sees: the zombie does not walk. It groans every 6 seconds. A character who comes into its reach is
   grabbed.
   When the game runs it: once a frame while the zombie is in action 2, step 7 (func_0067B130, its hop to its set's
   place), piece 2.
   In: t, the zombie. Out: nothing; on a grab it goes to action 2, step 8.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Zombie_HoldSetOffsetF2(Thing *t) {
    Vec3 ofs;

    /* Play its animation at the speed of its speed row. */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, VER(1.0f, gEnemySpeeds[t->speedRow][0]));
    /* Every 6 seconds (360 / gFrameStep): one of 16 groans (sounds 0x48 to 0x57). */
    if (--t->timer2 <= 0) {
        t->timer2 = 360 / gFrameStep;
        request_spatial_actor_sound_bank12((DrawObjFull *)t, (random_number(1) % 16) + 0x48, 0);
    }
    /* It touched someone (grabAnswer, the answer of the one it reached: 1, they are caught) who can be its target:
       its grab sound (0xE), the grab step (action 2, step 8, Zombie_PlacedGrab) and enemy flag 0x2000, which it
       carries while it holds someone. */
    if (t->grabAnswer == 1) {
        if (Enemy_TakeCachedTarget(t) != 0) {
            request_spatial_actor_sound_bank12((DrawObjFull *)t, 0xE, 0);
            Enemy_EnterAction(t, 2, 8);
            t->enemyFlags |= 0x2000;
        }
    }
    /* Keep it at its spot: its enemy set's place, plus an offset of 30 units forward (D_006E5548) turned the way the
       zombie faces. */
    ofs = D_006E5548;
    flvecRotY(&ofs.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = ofs.x + gEnemySets[t->set].pos[0];
    t->pos[2] = ofs.z + gEnemySets[t->set].pos[2];
}
