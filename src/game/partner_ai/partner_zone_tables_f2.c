/* FILE 2 ONLY | game > partner ai > partner_zone_tables_f2.c */
/* SINGLE.BIN, File 2, the computer-controlled partners offline: their tables of walking speeds, enemy classes,
   item rules, keep-away distances, danger bands and waits, and some texts.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"

/* By motion row (15) and character (8): how far the partner gets in a frame, in game units (places_and_zones.c
   halves the time at half rate). */
f32 D_00839280[120] = {
    3.0f, 2.4000001f, 2.79999995f, 2.5999999f, 2.9000001f, 2.79999995f,
    2.5f, 2.79999995f, 2.9000001f, 2.9000001f, 2.9000001f, 2.9000001f,
    2.9000001f, 2.9000001f, 2.9000001f, 2.9000001f, 0.800000012f, 0.800000012f,
    0.800000012f, 0.800000012f, 0.800000012f, 1.0f, 1.0f, 1.0f,
    2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0999999f,
    2.0999999f, 2.0999999f, 1.5f, 1.5f, 1.5f, 1.5f,
    1.5f, 1.29999995f, 1.29999995f, 1.29999995f, 0.800000012f, 0.800000012f,
    0.800000012f, 0.800000012f, 0.800000012f, 1.0f, 1.0f, 1.0f,
    9.5f, 8.0f, 8.5f, 8.39999962f, 9.0f, 9.39999962f,
    8.10000038f, 8.80000019f, 1.79999995f, 1.79999995f, 1.79999995f, 1.79999995f,
    1.79999995f, 1.79999995f, 1.79999995f, 1.79999995f, 1.39999998f, 1.39999998f,
    1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f, 1.39999998f,
    1.5f, 1.5f, 1.5f, 1.5f, 1.5f, 1.5f,
    1.5f, 1.5f, 3.70000005f, 3.70000005f, 3.70000005f, 3.70000005f,
    3.70000005f, 3.29999995f, 3.29999995f, 3.29999995f, 0.899999976f, 0.899999976f,
    0.899999976f, 0.899999976f, 0.899999976f, 0.899999976f, 0.899999976f, 0.899999976f,
    0.800000012f, 0.800000012f, 0.800000012f, 0.800000012f, 0.800000012f, 0.899999976f,
    0.899999976f, 0.899999976f, 2.0f, 2.0f, 2.0f, 2.0f,
    2.0f, 1.89999998f, 1.89999998f, 1.89999998f, 2.20000005f, 2.20000005f,
    2.20000005f, 2.20000005f, 2.20000005f, 1.20000005f, 1.20000005f, 1.20000005f,
};

/* By thing kind: its enemy class, the row of D_00838D60. */
u8 D_00839AB0[80] = {
    2, 1, 2, 1, 1, 0, 0, 1, 1, 4, 0, 1,
    1, 1, 1, 1, 1, 1, 1, 6, 6, 1, 2, 2,
    1, 1, 4, 3, 1, 5, 0, 1, 1, 1, 1, 1,
    2, 1, 1, 1, 1, 5, 5, 5, 1, 1, 1, 1,
    1, 0, 1, 1, 1, 1, 1, 0, 6, 1, 1, 1,
    1, 1, 1, 1, 1, 2, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
};

/* By character, five a row: the rules plan_single_inventory_keep_or_replace (picking_up_items.c) keeps items by. */
u8 D_00839D20[48] = {
    2, 3, 4, 2, 5, 2, 4, 3, 5, 2, 2, 3,
    5, 4, 3, 7, 3, 2, 4, 5, 2, 2, 6, 4,
    5, 2, 3, 4, 2, 5, 3, 4, 2, 4, 5, 5,
    3, 2, 4, 3, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* By character: how near an enemy may be, in game units, before the partner will not stop to reload
   (select_item_partner_action). */
s16 gPartnerKeepRange[8] = {
    200, 200, 500, 300, 200, 400, 400, 300,
};

/* Danger bands by enemy class (D_00839AB0), four bytes a class: where the near, middle and far bands end, in
   hundreds of game units, then the fight wish's priority for that class. Read by choosing_a_goal.c,
   aiming_and_keeping_distance.c and places_and_zones.c. */
s8 D_00838D60[32] = {
    1, 2, 3, 1, 1, 2, 4, 2, 2, 3, 6, 3,
    2, 4, 6, 5, 4, 7, 10, 4, 4, 7, 10, 5,
    4, 6, 15, 5, 0, 0, 0, 0,
};

/* By character: a wait in frames for following_and_waiting.c (thinkTimer[1], counted down once a frame at 30 a
   second): 9000 is 5 minutes, 900 is 30 seconds. */
u16 D_00838D80[8] = {
    6300, 7200, 1800, 5400, 3600, 2700, 12600, 9000,
};

char D_0083B0C0[16] = "RS %d";

char D_007F26F0[24] = "%s %c  %02d:%02d:%02d";

char D_007F2710[16] = "%1d       ";

char D_007F2740[16] = "%8d pts.";

char D_007F2750[16] = " ";
