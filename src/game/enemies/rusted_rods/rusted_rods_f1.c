/* FILE 1 ONLY | game > enemies > rusted rods > rusted_rods_f1.c */
/* The rusted steel rods (enemy type 56), File 1: the effect where a falling cluster lands.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "enemy_ai.h"

/* The rods as this file sees them: where they are, and the landing effect's wait and step. */
typedef struct LandingFx {
    u8 pad0[0x38];
    f32 pos[3];         /* 0x38 */
    u8 pad44[0xCE4 - 0x44];
    s16 timer;          /* 0xCE4 */ /* frames left before the effect */
    u8 padCE6[2];
    u8 step;            /* 0xCE8 */ /* 0: nothing to do; 1: waiting; 2: done */
} LandingFx;


/* Starts the effect on the floor where falling rods land.

   What the player sees: 10 frames (a third of a second at 30 a second) after the rods appear, an effect shows on the
   floor just ahead of them (floor effect
   6, probably a splash, since the rods fall into the Queen Leech's water).
   When the game runs it: once a frame from RustedRods_FallAndStrike.
   In: t, the rods. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void RustedRods_SpawnLandingEffect(LandingFx *t) {
    f32 off[3];
    f32 out[3];
    f32 at[3];
    f32 size[3];

    switch (t->step) {
    case 0:
        return; /* nothing asked for */
    case 1:
        /* Step 1: count down. At 0, take the point 120 units ahead of the rods and start the effect on the floor
           there at full size. The height -800 is where Effect_SpawnSurfaceEffectOnFloor starts looking for the
           floor; why it starts there is not known yet. */
        if (--t->timer <= 0) {
            *(Vec3 *)at = *(Vec3 *)t->pos;
            off[0] = 0;
            off[1] = 0;
            off[2] = 120.0f;
            Actor_RotateVector(t, off, out);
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
        break; /* step 2: done */
    }
}
