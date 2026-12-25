// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > effects > landing_effects_f2.c */
/* Effects (File 2): the effect a falling rusted rod sets off where it lands.
   Games: File 2 only.
   Versions: Japanese. */
/* GAME.BIN (File 2): per-frame updates of effects: the landing effect, the effects that sample child records, the
   splash that starts where an effect meets the floor, a spinning particle and the pose arc that ends in four landing
   children. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "enemy_ai.h"
#include "enemy_update.h"

/* The parts of the thing that the landing-effect update reads. */
typedef struct {
    u8 pad0[0x38];
    f32 pos[3];         /* 0x38 */
    u8 pad44[0xCFC - 0x44];
    s16 timer;          /* 0xCFC */
    u8 padCFE[2];
    u8 step;            /* 0xD00 */
} LandingFx;


/* Starts the effect a falling rusted rod sets off where it lands: in step 1 it counts its timer down (frames, 30 a
   second), then starts surface effect 6 on the floor 120 game units ahead of the rod and moves on to step 2 (done).
   The rusted rods' fall step (RustedRods_FallAndStrike) runs it every frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RustedRods_SpawnLandingEffect(LandingFx *t) {
    f32 off[3];
    f32 out[3];
    f32 at[3];
    f32 size[3];
    s16 timer;

    switch (t->step) {
    case 0:
        return;
    case 1:
        timer = t->timer - 1;
        t->timer = timer;
        if (timer <= 0) {
            *(Vec3 *)at = *(Vec3 *)t->pos;
            off[0] = 0;
            off[1] = 0;
            off[2] = 120.0f;
            Actor_RotateVector((Thing *)t, off, out);
            at[0] += out[0];
            at[2] += out[2];
            at[1] = -800.0f;
            size[0] = 1.0f;
            size[1] = 1.0f;
            size[2] = 1.0f;
            t->step++;
            Effect_SpawnSurfaceEffectOnFloor(at, size, 6);
        }
        return;
    case 2:
        break;
    }
}
