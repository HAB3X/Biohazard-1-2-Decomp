/* BOTH GAMES | game > enemies > severed arms > hit_shapes.c */
/* The pair of severed arms (enemy type 59): the ball shape a hit on them is tested against.

   Games: Both games.
   Versions: Japanese. */
#include "actor_hit_sphere.h"

/* One ball of radius 30 on bone 3 of the arms' skeleton; the row with radius -1 ends the list. SeveredArms_Init finds
   it through gSeveredArmsHitShape. */
ActorHitSphere D_006FFF00[] = {
    { { 0.0f, 30.0f, 30.0f }, 30.0f, 3 },
    { { 0.0f,  0.0f,  0.0f }, -1.0f, 0 },
};
