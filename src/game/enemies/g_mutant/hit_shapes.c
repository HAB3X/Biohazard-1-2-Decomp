/* BOTH GAMES | game > enemies > g mutant > hit_shapes.c */
/* The G mutant (enemy type 29): its shadow and the spheres that take hits.

   GMutant_ChooseNext puts these back on the enemy through the pointers D_0023ACCC, D_0023ACD0 and the first entry of
   D_006F4CF4.

   Games: Both games.
   Versions: Japanese. */
#include "hit_shapes.h"
#include "actor_hit_sphere.h"
#include "thing.h"

/* Its shadow: a capsule (a rod with round ends) 80 units wide, from bone 0 to bone 19. */
ShadowDef D_006DF500 = {
    HIT_SHAPE_CAPSULE, 80, { 0, NO_BONE }, { 19, NO_BONE },
};

/* The spheres that take hits: each is an offset, a size and the bone it follows; a size of -1 ends the list. */
ActorHitSphere D_006DF540[] = {
    { { 0.0f,   0.0f,  20.0f },  40.0f, 53 },
    { { 0.0f, -50.0f, -40.0f }, 110.0f, 55 },
    { { 0.0f,   0.0f,   0.0f },  40.0f, 22 },
    { { 0.0f,   0.0f,   0.0f },  90.0f, 26 },
    { { 0.0f,   0.0f,   0.0f },  50.0f, 34 },
    { { 0.0f, -30.0f,   0.0f },  80.0f,  8 },
    { { 0.0f,   0.0f,   0.0f },  -1.0f,  0 },
};

/* The sphere it uses for bumping into things: 100 units round. */
Vec4f D_006DF5D0 = { { 0.0f, 0.0f, 0.0f, 100.0f } };
