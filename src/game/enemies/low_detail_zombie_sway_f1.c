// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > low_detail_zombie_sway_f1.c */
/* The far-off zombie figures: swaying and wandering them each frame. On its own because it is built with other
   compiler settings (3.0b38, -O4,s) than low_detail_zombie_f1.c, and without one prototype (see the note below).

   Games: File 1 only.
   Versions: Japanese. */

#include "low_detail_zombie.h"
#include "low_detail_zombie_sway_f1_decls.h"


/* match: func_00340140 (SUBMAIN.BIN's get_yaw_between_points; game code calls it by address) has no declaration in
   this file. The original uses its answer without cutting it to 16 bits first, which a caller that saw the real
   prototype (a u16 answer) would have done (lead ruling of 24 Dec on this same function, Effect_Draw). */

/* Moves the far-off zombie figures of one crowd for a frame: each sways through its animation and, now and then,
   shuffles a little way toward a new spot.
   When it runs: once a frame for each crowd, from LowZombie_UpdateCrowd; the player sees distant zombies sway and
   mill about.
   In: t, the crowd enemy (crowdFirst and crowdCount say which figures are its own).
   For each figure:
     1. Its six bone curves each go on one frame (twice a call at 30 frames a second), wrapping to the start at
        the curve's end (a key time of -1).
     2. Its timer counts down. At 0 it restarts at 300 to 480 frames (10 to 16 seconds at 30 a second, in steps of
        20), picks a new behaviour 0 to 4 and a new goal: a random point within 250 game units, measured from its
        home.
     3. Otherwise, with any behaviour but 0, it turns toward the goal and walks. More than 300 units from home, and
        off course by more than 0x100 one way or by anything the other way (the test is unsigned), it turns by up
        to 0x200 a frame and does not walk; else it turns by up to 0x80 (0x10000 is a full turn) and walks 0.5
        units.
     4. Its place and heading are copied to the lists the drawing code reads.
   Code note (match): `turned` first holds the heading to the goal and is then cleared for use as a yes/no, and both
   angles are cut to 16 bits through two casts; that gives the original's code.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void LowZombie_SwayAndWander(Enemy *t) {
    s8 j;
    s32 turned;
    LowZombieRec *e;
    s8 n;
    s32 steps;
    s32 k;
    s32 diff;
    f32 d;
    CurveKey *rx;
    f32 v[3];
    f32 m[16];
    f32 out[3];

    for (j = t->crowdFirst; j < t->crowdFirst + t->crowdCount; j++) {
        e = &gLowZombies[j];
        /* 1. The six bone curves. */
        steps = gOptionsHalfRate[0] ? 2 : 1;
        for (k = 0; k < steps; k++) {
            for (n = 0; n < 6; n++) {
                rx = D_006E4930[n].rx;
                if (rx != NULL) {
                    e->frame[n]++;
                    if (rx[e->key[n] + 1].t <= (f32)e->frame[n]) {
                        e->key[n]++;
                        if (rx[e->key[n] + 1].t == -1.0f) {
                            e->frame[n] = 0;
                            e->key[n] = 0;
                        }
                    }
                }
            }
        }
        /* 2. Time for a new behaviour and goal? */
        if (--e->timer == 0) {
            e->timer = ((random_number(1) & 0xFFFF) % 10) * 20 + 300;
            e->behavior = (random_number(1) & 0xFFFF) % 5;
            Crowd_PickRandomPointAhead(random_number(1) & 0xFFFF, &e->goalPos.x, 250.0f);
            Vec3_Add(&e->goalPos.x, &e->goalPos.x, &e->homePos.x);
        } else if (e->behavior != 0) {
            /* 3. Turn toward the goal, and walk unless the turn was a big one. */
            turned = func_00340140(&e->pos.x, &e->goalPos.x);
            d = flvecCalcDistance(&e->pos, &e->homePos);
            diff = (s16)(u16)turned - (s16)(u16)e->heading;
            turned = 0;
            if (!(d <= 300.0f)) {
                if ((u32)diff > 0x100) {
                    e->heading += S16_ClampAbs(diff, 0x200);
                    turned = 1;
                } else {
                    e->heading += S16_ClampAbs(diff, 0x80);
                }
            } else {
                e->heading += S16_ClampAbs(diff, 0x80);
            }
            if (!turned) {
                v[1] = 0.0f;
                v[0] = 0.0f;
                v[2] = 0.5f;
                Mtx_SetAngles(0, e->heading, 0, (Mat44 *)m);
                flvecApplyMat33(out, v, m);
                Vec3_Add(&e->pos.x, &e->pos.x, out);
            }
        }
        /* 4. For the drawing code. */
        gLowZombiePositions[j] = e->pos;
        gLowZombieHeadings[j] = e->heading;
    }
}