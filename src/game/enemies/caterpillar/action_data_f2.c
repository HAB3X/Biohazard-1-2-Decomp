/* FILE 2 ONLY | game > enemies > caterpillar > action_data_f2.c */
/* The giant caterpillar's data tables, File 2.

   Games: File 2 only.
   Versions: Japanese. */

/* Knock-back by hit: the push across and along (x and z) and how many frames it lasts. Rows 12 and 16 push the other
   way. */
#include "enemy_knock.h"

KnockDef D_0073C680[34] = {
    /* 0 to 11 */
    { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 },
    { 1500, 937, 6 }, { 2000, 2000, 5 }, { 1500, 937, 6 }, { 1500, 937, 6 },
    { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 },
    /* 12 to 19 */
    { -2000, -937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 },
    { -2000, -937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 },
    /* 20 to 33 */
    { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 },
    { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 },
    { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 },
    { 1500, 937, 6 }, { 1500, 937, 6 },
};

/* Two route points for each room, copied into params[0] and params[1] when it comes in; the first is also its next
   route point. 0xFF is none; rooms 28 and above have none. */
u8 D_0073C750[28][2] = {
    /* Rooms 0 to 7 */
    { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0xFF, 0xFF },
    { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0xFF, 0xFF },
    /* Rooms 8 to 15 */
    { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0xFF, 0xFF },
    { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0xFF, 0xFF },
    /* Rooms 16 to 23 */
    { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 2, 9 },
    { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0, 8 },
    /* Rooms 24 to 27 */
    { 15, 10 }, { 0, 10 }, { 8, 3 }, { 3, 8 },
};

/* A list of motion rows (of D_0073C520), ended by 0xFFFF. */
u16 D_0073C910[] = { 7, 8, 9, 27, 23, 24, 25, 26, 15, 0xFFFF };

/* The layer marks Caterpillar_SetMotion copies: one row of five (one byte per animation layer) for each "set". */
u8 D_0073C928[] = {
    0, 0, 0, 0, 0,
    1, 0, 0, 0, 0,
    0, 1, 1, 1, 1,
};

/* How far ahead Caterpillar_TiltToFloor looks for the floor (turned the way it faces by Actor_RotateVector). */
f32 D_0073C938 = 100.0f;
f32 D_0073C93C = 100.0f;
f32 D_0073C940 = 100.0f;
