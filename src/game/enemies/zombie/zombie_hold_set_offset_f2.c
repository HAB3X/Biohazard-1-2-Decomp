// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > enemies > zombie > zombie_hold_set_offset_f2.c */
/* Holds the zombie at its enemy set's rotated D_006E5548 offset with periodic groans, and enters action 2, step 8
   when grabAnswer 1 claims a candidate target. */

#include "zombie_f1.h"

/* Holds the zombie at its enemy set's rotated D_006E5548 offset with periodic groans, and enters action 2, step 8 when
   grabAnswer 1 claims a candidate target.
   File 2 plays it at the speed of its speed row, and also sets status bit 0x2000 when it takes the target.
   File 2 only. */
void Zombie_HoldSetOffsetF2(Thing *t) {
    Vec3 ofs;

    /* File 2 plays it at the speed of its speed row */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, VER(1.0f, gEnemySpeeds[t->speedRow][0]));
    if (--t->timer2 <= 0) {
        t->timer2 = 360 / gFrameStep;
        request_spatial_actor_sound_bank12((DrawObjFull *)t, (random_number(1) % 16) + 0x48, 0);
    }
    if (t->grabAnswer == 1) {
        if (Enemy_TakeCachedTarget(t) != 0) {
            request_spatial_actor_sound_bank12((DrawObjFull *)t, 0xE, 0);
            Enemy_EnterAction(t, 2, 8);
            t->enemyFlags |= 0x2000;
        }
    }
    ofs = D_006E5548;
    flvecRotY(&ofs.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = ofs.x + gEnemySets[t->set].pos[0];
    t->pos[2] = ofs.z + gEnemySets[t->set].pos[2];
}
