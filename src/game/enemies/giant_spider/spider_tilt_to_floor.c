/* BOTH GAMES | game > enemies > giant spider > spider_tilt_to_floor.c */
/* Probes floor height at two points along the spider's heading while on the floor and sets its pitch from the
   slope. */

#include "spider_tilt_to_floor_decls.h"

/* Tilts the spider to the slope of the floor under it, while it stands on the floor and is held by it (or attacks). It
   reads the floor height in front of it and behind (D_006FD1F0, D_006FD200, turned to its heading): 85 game units away
   in File 1, 60 in File 2. When either reading misses the floor (kind 0xFF) it keeps the tilt it has. It is put level
   when neither floor is a slope (floor kind 1) and the step is 5 game units or less, or 99 or more. The step is from
   the front reading to its own height in File 1, and to the reading behind in File 2.
   Runs every frame from the spider's update; you see it lie along a slope. */
void Spider_TiltToFloor(Thing *t) {
    u8 kindA;
    u8 kindB;
    Vec3 ptB;
    Vec3 ptA;
    Vec3 flat;
    Vec3 probeB;
    Vec3 probeA;
    Vec3 offA = D_006FD1F0;
    Vec3 offB = D_006FD200;

#ifdef VERSION_F2
    if (gOptionsScenario[0] == 6) {
        return;
    }
#endif
    /* On the floor, held by it (or attacking): read the floor in front and behind. */
    if ((t->noFloor != 1 || t->act[0] == GIANT_SPIDER_ACT_ATTACK) && t->posture == 0) {
        flvecRotY(&offA.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        Vec3_Add(&probeA.x, &offA.x, t->pos);
        probeA.y = Coll_GetFloorHeight(&probeA.x, &kindA, 0xFF);
        flvecRotY(&offB.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        Vec3_Add(&probeB.x, &offB.x, t->pos);
        probeB.y = Coll_GetFloorHeight(&probeB.x, &kindB, 0xFF);
        /* A reading missed the floor: leave its tilt. */
        if (kindA == 0xFF || kindB == 0xFF) {
            return;
        }
        {
            f32 diff = flAbs(probeA.y - VER(t->pos[1], probeB.y));

            /* A slope (floor kind 1), or a step of 5 to 99 game units: tilt to it; else level. */
            if (kindA == 1 || kindB == 1) {
                ptA = probeA;
                ptB = probeB;
            } else if (diff > 5.0f && diff < 99.0f) {
                ptA = probeA;
                ptB = probeB;
            } else {
                t->rot[0] = 0;
                return;
            }
            flat.x = ptA.x;
            flat.y = ptB.y;
            flat.z = ptA.z;
            {
                /* The slope's angle from the two heights, turned into the game's angle units (0x10000 a full turn). */
                f32 horiz = flvecCalcDistance(&ptB.x, &flat.x);
                f32 hyp = flvecCalcDistance(&ptB.x, &ptA.x);
                f32 angle;

                if (hyp == 0.0f) {
                    hyp = kTinyX;
                }
                angle = flArcCos(horiz / hyp);
                if (ptB.y <= ptA.y) {
                    t->rot[0] = -(s16)((s16)(0.5f + 65536.0f * angle / kTwoPi) & 0xFFFF);
                } else {
                    t->rot[0] = (s16)(0.5f + 65536.0f * angle / kTwoPi);
                }
            }
        }
    }
}
