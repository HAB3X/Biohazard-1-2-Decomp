/* BOTH GAMES | game > enemies > giant bee > surface_vectors.c */
/* The giant bee's fixed moves and directions. Its flying steps turn gGiantBeeForwardStep by the bee's heading to
   move it forward 20 units a frame; gGiantBeeTopSpeed is a separate name for that step's forward part (20), read by
   the glide and the sting dive.

   Games: Both games.
   Versions: Japanese. */
#include "enemy_ai.h"

Vec3 gGiantBeeForwardStep __attribute__((aligned(8))) = { 0.0f, 0.0f, 20.0f };
Vec3 gGiantBeeDartMove = { 0.0f, -25.0f, 25.0f }; /* the dart: down 25 and forward 25 a frame */

/* GiantBee_FindWall's four test lines: 1000 units left, right, ahead and behind. */
WallProbes gGiantBeeWallProbes = { {
    { 1000.0f, 0.0f, 0.0f },
    { -1000.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 1000.0f },
    { 0.0f, 0.0f, -1000.0f },
} };

Vec3 D_006FC280 = { 0.0f, 1.0f, 0.0f };  /* straight up (GiantBee_GetYawToPoint) */
Vec3 D_006FC290 = { 0.0f, -1.0f, 0.0f }; /* straight down (GiantBee_GetYawToPoint) */

/* The point the bees fly about: 4,504 across, 3,200 up (up is minus) and 3,526 along. */
f32 gGiantBeeHoverPoint[3] = { 4504.0f, -3200.0f, 3526.0f };
