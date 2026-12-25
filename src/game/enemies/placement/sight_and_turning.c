/* BOTH GAMES | game > enemies > placement > sight_and_turning.c */
/* Putting enemies into a room: the tables from which an enemy gets how wide and far it sees and how fast it turns. The
   room's record of the enemy picks the row.

   Games: Both games.
   Versions: Japanese. */
#include "common.h"

/* How wide an enemy sees (16-bit angles: 16380 is a quarter turn, 32768 half a turn), and a second, narrower set. */
s32 gEnemySightAngles[7] = { 16380, 21840, 24570, 27300, 29120, 32768, 40950 };
s32 gEnemySecondaryAngles[7] = { 5460, 8190, 10920, 16380, 29120, 32768, 40950 };

/* How far it sees, in units; the last entry is "any distance". */
f32 gEnemySightRanges[21] = {
    0.0f, 100.0f, 200.0f, 300.0f, 400.0f, 500.0f, 600.0f, 700.0f, 800.0f, 900.0f,
    1000.0f, 1100.0f, 1200.0f, 1300.0f, 1400.0f, 1500.0f, 1600.0f, 1700.0f, 1800.0f, 1900.0f,
    99999904.0f,
};

/* How fast it turns each frame (728 is 4 degrees, 91 half a degree). Each row has eight columns for a random pick; here
   all eight are the same. */
#define TURN_ROW(n) { n, n, n, n, n, n, n, n }

s16 gEnemyTurnSpeeds[8][8] = {
    TURN_ROW(728), TURN_ROW(637), TURN_ROW(546), TURN_ROW(455),
    TURN_ROW(364), TURN_ROW(273), TURN_ROW(182), TURN_ROW(91),
};

s16 gEnemyRouteTurnSpeeds[8][8] = { /* the same speeds, used while it follows its route */
    TURN_ROW(728), TURN_ROW(637), TURN_ROW(546), TURN_ROW(455),
    TURN_ROW(364), TURN_ROW(273), TURN_ROW(182), TURN_ROW(91),
};
