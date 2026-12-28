// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > items > shot_update_thrown_bottle_f2.c */
/* A thrown bottle in File 2. */

#include "common.h"
#include "shot_update_thrown_bottle_f2.h"

/* Lets a thrown bottle, or one of its pieces, fly, then burn or lie where it came down for three seconds.
   File 2 only. */
void Shot_UpdateThrownBottle(ThrownBottle *b) {
    u8 floor;
    f32 p[3];
    Mat44 m;

    flmatInit(&m);
    switch (b->act[0]) {
    case 0:
        b->act[0]++;
        b->act[3] = 0;
        if (b->index != 0xFF) {
            b->vel[0] = D_006D5520[b->index % 4];
            b->vel[1] = D_006D5540[b->index % 4];
            b->vel[2] = D_006D5560[b->index % 6];
            b->accel[0] = 0.0f;
            b->accel[1] = D_006D5590[b->index % 5];
            b->accel[2] = D_006D55C0[b->index % 6];
            Sound_StartFromBank(b, 0x50, 1);
            b->rot[1] = 0;
        } else {
            u8 seed = b->owner->seed;

            b->vel[0] = D_006D5530[seed % 4];
            b->vel[1] = D_006D5550[seed % 4];
            b->vel[2] = D_006D5578[seed % 6];
            b->accel[0] = 0.0f;
            b->accel[1] = D_006D55A4[seed % 5];
            b->accel[2] = D_006D55D8[seed % 6];
            b->timer0 = 30 / gFrameStep;
            b->rot[1] = 0;
        }
        b->rot[0] = 0;
        b->rot[2] = 0;
        if (b->index == 0 || b->index == 0xFF) {
            Effect_SpawnThrownLiquid(b->owner, b, 0, NULL, 0);
        }
        Effect_SpawnThrownLiquid(b->owner, b, 1, NULL, 0);
        b->sphere.w = 50.0f;
        b->sphere.x = 0.0f;
        b->sphere.y = 0.0f;
        b->sphere.z = 0.0f;
        b->prevSphere = b->sphere;
        break;
    case 1:
        if (b->touched != 0) {
            b->act[0] = 3;
            b->act[3] = 2;
            b->contactFlags |= 1;
            break;
        }
        if (b->index == 0xFF) {
            if (--b->timer0 <= 0) {
                Sound_StartFromBank(b, 0x50, 1);
                b->index = 0;
            }
        }
        Actor_AddRotatedVelocity(b);
        b->vel[0] += b->accel[0];
        b->vel[1] += b->accel[1];
        b->vel[2] += b->accel[2];
        if (b->vel[1] <= 0.0f) {
            *(Vec3 *)p = *(Vec3 *)b->pos;
            p[1] += 200.0f;
            b->floorY = Coll_GetFloorHeight(p, &floor, 0x81);
            if (floor != 0x81) {
                b->floorY = Coll_GetFloorHeight(p, &floor, 0xFF);
            }
            if (b->pos[1] < b->floorY) {
                b->act[0]++;
                b->pos[1] = b->floorY;
                b->timer0 = 180 / gFrameStep;
                Effect_SpawnThrownLiquid(b->owner, b, 2, NULL, 0);
                if (floor == 0x81) {
                    b->act[3] = 1;
                    Effect_SpawnThrownLiquid(b->owner, b, 3, NULL, 0);
                }
            }
        }
        break;
    case 2:
        if (--b->timer0 < 0) {
            b->contactFlags |= 1;
            Shot_HideAndFree(b);
        }
        break;
    case 3:
        Shot_HideAndFree(b);
        break;
    }
}
