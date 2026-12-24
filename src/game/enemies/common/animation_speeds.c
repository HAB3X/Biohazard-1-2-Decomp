/* BOTH GAMES | game > enemies > common > animation_speeds.c */
/* How fast enemies play their animations: three speeds a row (1.0 is normal speed). An enemy's speedRow picks its row;
   a step picks the column. The names gEnemySpeedsColumn1 and gEnemySpeedsColumn2 point at the second and third number
   of the first row.

   Games: Both games.
   Versions: Japanese. */
#include "common.h"

f32 gEnemySpeeds[32][3] = {
    { 0.30f, 0.30f, 0.30f },
    { 0.50f, 0.50f, 0.50f },
    { 0.80f, 0.80f, 0.80f },
    { 1.00f, 1.00f, 1.00f },
    { 1.20f, 1.20f, 1.20f },
    { 1.40f, 1.40f, 1.40f },
    { 1.60f, 1.60f, 1.60f },
    { 1.80f, 1.80f, 1.80f },
    { 0.70f, 0.70f, 1.00f },
    { 0.75f, 0.75f, 1.00f },
    { 0.80f, 0.80f, 1.00f },
    { 0.85f, 0.85f, 1.00f },
    { 0.90f, 0.90f, 1.00f },
    { 0.95f, 0.95f, 1.00f },
    { 1.00f, 1.00f, 1.00f },
    { 1.05f, 1.05f, 1.00f },
    { 1.10f, 1.10f, 1.00f },
    { 1.15f, 1.15f, 1.00f },
    { 1.20f, 1.20f, 1.00f },
    { 1.25f, 1.25f, 1.00f },
    { 1.30f, 1.30f, 1.00f },
    { 1.35f, 1.35f, 1.00f },
    { 1.40f, 1.40f, 1.00f },
    { 1.45f, 1.45f, 1.00f },
    { 1.50f, 1.50f, 1.00f },
    { 1.55f, 1.55f, 1.00f },
    { 0.30f, 0.30f, 1.00f },
    { 0.40f, 0.40f, 1.00f },
    { 0.50f, 0.50f, 1.00f },
    { 0.60f, 0.60f, 1.00f },
    { 1.00f, 1.00f, 1.00f },
    { 1.00f, 1.00f, 1.00f },
};
