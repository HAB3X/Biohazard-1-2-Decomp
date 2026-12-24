/* BOTH GAMES | game > enemies > type 30 > flight_offsets.c */
/* Enemy type 30's moves, as steps measured from the enemy (x across, y up, z forward), each turned the way it faces
   when used.

   Games: Both games.
   Versions: Japanese. */
#include "enemy_type30.h"

/* Its jump into the room: 10 forward a frame (Enemy30_JumpIn). */
Vec3 gEnemy30JumpInStep = { 0.0f, 0.0f, 10.0f };
/* Where it aims when chasing: 17 to the side (enemy30_chase_and_roam.c). */
Vec3 gEnemy30ChaseOffset = { 17.0f, 0.0f, 0.0f };

/* Its leap (Enemy30_LeapAtTarget): three distances and three heights, picked by act[3], and where the leap starts
   from (17 up, 13 forward). */
Vec3 gEnemy30LeapDistances = { 100.0f, 200.0f, 300.0f };
Vec3 gEnemy30LeapHeights = { 100.0f, 150.0f, 150.0f };
Vec3 gEnemy30LeapStartOffset = { 0.0f, 17.0f, 13.0f };

/* Jumping off a character (Enemy30_HoldOn): 2 forward a frame, after a step 10 back. */
Vec3 gEnemy30LetGoStep = { 0.0f, 0.0f, 2.0f };
Vec3 gEnemy30LetGoOffset = { 0.0f, 0.0f, 10.0f };
/* Its jump at a target (Enemy30_JumpAndLatch): 10 forward a frame. */
Vec3 gEnemy30JumpStep = { 0.0f, 0.0f, 10.0f };
/* Falling off a character with nobody to fall away from: 10 back a frame (Enemy30_FallOffTarget). */
Vec3 gEnemy30FallBackStep = { 0.0f, 0.0f, -10.0f };
/* Where it lies after recoiling (70 back) and after being thrown off (10 back) (Enemy30_LieDown). */
Vec3 gEnemy30LieOffsetFar = { 0.0f, 0.0f, -70.0f };
Vec3 gEnemy30LieOffsetNear = { 0.0f, 0.0f, -10.0f };
