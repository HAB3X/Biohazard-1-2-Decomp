// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_fall_and_land_f2.c */
/* How File 2's enemies fall at the end of a jump. */

#include "common.h"
#include "enemy_fall_and_land_f2.h"

/* Falls once its motion reaches the end of the jump, going on the way it moved, and stops at the floor. Returns 1 as it
   lands.
   Runs when Enemy_StepDropToFloor calls it. */
s32 Enemy_FallAndLand(ActorF2 *o) {
    Vec3 at = *(Vec3 *)o->pos;
    u8 kind;
    f32 y;

    if (o->motionFrame >= o->motionLoopFrame - (f32)(u32)gFrameStep && o->motionFrame < o->motionLoopFrame) {
        o->accel[1] = 2.0f * (f32)(u32)gFrameStep;
        o->fallVel[0] = 0.0f;
        o->fallVel[1] = o->rootMove[1] * (f32)(u32)gFrameStep;
        o->fallVel[2] = o->rootMove[2];
        flvecRotY(o->fallVel, D_0024928C * (f32)(s32)(u16)o->rot[1] / 65536.0f);
    } else if (o->motionFrame >= o->motionLoopFrame) {
        o->fallVel[1] -= o->accel[1];
    }
    at.y += 200.0f;
    y = Coll_GetFloorHeight(&at, &kind, 0xFF);
    if (kind != 0xFF) {
        o->floorY = y;
    }
    if (o->rootMove[1] > 3.0f) {
        if (o->pos[1] < o->floorY) {
            o->prevPos[1] = o->pos[1] = o->floorY;
        }
        return 0;
    }
    if (o->pos[1] + o->fallVel[1] + o->rootMove[1] <= 158.3f + o->floorY) {
        o->rootMove[1] = 0.0f;
        o->fallVel[1] = 0.0f;
        return 1;
    }
    return 0;
}
