// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > choosing_a_goal.c */
/* SINGLE.BIN, the computer-controlled partners offline: how a partner decides what to do. This is where to start
   reading the partner folder.

   Every frame, for each partner (Partner_StepFrame):
     1. look (func_00822520): is it stuck, did the player call an ad-lib, how near is the most dangerous enemy; from
        that it adds up its eight "wishes" (weights[0] to [7], 0 to 255 each);
     2. think (Partner_RunGoal): when its goal has ended, Partner_ChooseGoal picks a new one; then the goal's thinking
        step runs (table D_00839240, by goal);
     3. move (table D_00839460 by aiStep, or D_008394D0 while the partner is in a room off screen): the moving step
        the thinking step picked presses the partner's buttons and stick, as a player's pad would.

   The goals (D_00839240, both games):
      0 none: pick a new goal now          1 wander and wait in its room   2 walk to a place in its room
      3 stay beside the player             4 go to the player's place, also from another room
      5 fight (fighting_plans.c)           6 end the goal
      7, 8, 9 pick up, use or combine items (moving steps 4, 5, 6)
     10 help the player (File 2: a different step that walks beside the player)
     11 take the item the player holds out
     12 bring the player an item (File 2: the item choose_partner_item_to_load picks)
     13 the partner itself is dying: go to the player and call for help (situation 4 every 90 frames, 3 seconds)
     14 down and held up by a helper (motion kind 0x3B): calls out every 180 frames (6 seconds)
     15 Cindy: take the player a healing item          16 File 2 only: play an item motion (run_partner_step_0b)

   The wishes and the goal each one starts: wish 0 goal 3, wish 1 goal 4, wish 2 goal 2, wish 3 goal 5 (goal 2 while
   the partner is busy), wish 4 goal 1. Wishes 5 to 7 start nothing. A wish is the sum of three parts:
     - its mode's part (PartnerMode below; a script or the save sets the mode);
     - a part for "now": copied from the mode when the partner obeys the player's ad-lib 2, 4, 5 or 8, and kept for
       D_00838CC0's frames (by character);
     - a danger part: the mode's values for "the player is in danger" or "the partner is in danger", whichever is
       higher; wish 0 (stay beside the player) becomes 50 while the player is dying.
   Wish 3 (fight) also gets 60, 50 or 40 when a dangerous enemy is in the near, middle or far band (D_0023B900).

   Times are in frames. These counters drop by one each frame, and normal play runs 30 frames a second, so 90 frames
   is 3 seconds. Distances are in game units.

   Words used below: a "flag" or "status bit" is one yes-or-no mark kept in a number; a "motion kind" is the short
   number a character shows others for its current move (docs/VALUES.md, "Motion kinds"). The marks this file tests:
     status bit 8: dying (no health left, crawling, can still be helped up); bit 0x10 to 0x100: other hurt states;
     status bit 0x200 (File 2 0x400): being hurt or held (the hurt and held actions put it on every frame);
     flag 0x10000: put on while it uses a door; flag 0x20000: put on by a zone's event; flag 0x4000000: put on while
     a scene places it;
     motion kind 0x3B: carried on another's shoulder while it is helped up; 0x15 at step 10: holding an item out.

   Games: Both games.
   Versions: Japanese. */
#include "partner_ai.h"
#include "game_partner_ai_decls.h"
#include "choosing_a_goal_decls.h"
#include "enums/condition.h"
#include "enums/character.h"

#ifdef VERSION_F2   /* File 2 names the partner's per-frame look func_007E9AD0 */
#define func_00822520 func_007E9AD0
#endif

/* A partner mode: how strongly each of its eight wishes counts (see the file top), 56 bytes. The code reads it in
   eight-byte rows by offset: 0x00 the mode's own part (copied to weightsMode), 0x08 the "now" part after the player's
   ad-lib 2, 0x10 after ad-lib 5, 0x18 after ad-lib 4, 0x20 after ad-lib 8, 0x28 while the player is in danger, 0x30
   while the partner is. */
typedef struct {
    u8 unk0[8];         /* 0x00: the mode's own part of each wish (copied to weightsMode) */
    u8 unk8[0x38 - 8];  /* 0x08 to 0x37: the six other rows (above) */
} PartnerMode;          /* 0x38 */

/* The 20 partner modes (Partner_SetProfile picks one by number; the last is all zero). */
#ifdef VERSION_F2
extern PartnerMode D_00838860[20];
#else
/* File 1 only. */
PartnerMode D_00838860[20] = {
    { { 0x14, 0x19, 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x0B, 0x02, 0x00, 0x00, 0x00, 0x00, 0x0B, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00,
        0x15, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x14, 0x19, 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x0B, 0x02, 0x00, 0x00, 0x00, 0x00, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x15, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x14, 0x19, 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x0B, 0x02, 0x00, 0x00, 0x00, 0x00, 0x15, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00,
        0x15, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0A, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x14, 0x19, 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x0A, 0x10, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0B, 0x0B, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x14, 0x19, 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x0B, 0x0B, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0B, 0x0B, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x22, 0x27, 0x1D, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00,
        0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x07, 0x07, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x24, 0x29, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x00,
        0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x24, 0x29, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x00,
        0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x19, 0x1E, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x24, 0x29, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x14, 0x1E, 0x19, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x06, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x29, 0x24, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x1E, 0x19, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x29, 0x24, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x1E, 0x19, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x15, 0x15, 0x15, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x29, 0x24, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00,
        0x0A, 0x0A, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x14, 0x19, 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x17, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x27, 0x22, 0x1D, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x07, 0x07, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x14, 0x19, 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x0B, 0x02, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00,
        0x1C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x0B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
};
#endif
void Partner_SendRoomMessage(DrawObjFull *obj, s8 v);
void Partner_SetProfile(DrawObjFull *obj, s32 mode);

#ifdef VERSION_F2
#else
/* Eight entries of two rows of nine yes (1) or no (0) bytes. No code we have, in C or in assembly, reads it.
   File 1 only. */
u8 D_00838CD0[8][2][9] = {
    { { 0x00, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x01, 0x01 },
    { 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00 },
    { 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00 } },
    { { 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x01, 0x01 } },
    { { 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x01, 0x01, 0x01 },
    { 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x01, 0x01, 0x01 } },
    { { 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00 } },
    { { 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00 },
    { 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x01 } },
    { { 0x00, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x01, 0x01 },
    { 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x01, 0x01 } },
};
#endif

void func_00822520(DrawObjFull *obj);
/* The goal table (D_00839240): the goals' thinking steps, by goal (listed at the file top). Each answers 1 to have
   the partner choose again and run the next one in the same frame, 0 to stop for this frame. */
extern s32 (*D_00839240[])(DrawObjFull *obj);
/* The off-screen moving-step table (D_008394D0), by moving step, while the partner is in a room off screen: 2 walk
   the route, 4 take an item, 5 take one in hand, 6 load a weapon; the others just stop it. */
extern void (*D_008394D0[])(DrawObjFull *obj);
/* The moving-step table (D_00839460), by moving step: 0 nothing, 1 turn from the player, 2 walk the route, 3 the
   fight's moves (Partner_RunMoveReason), 4 pick up an item, 5 use an item, 6 combine two items, 7 stay with the
   player and help, 8 fetch an item for the player, 9 hold an item out to the player, 10 use an item on the player;
   File 2 adds 11 (func_007DB970, an item action File 2 added: action 1, step 0xB8, motion kind 0x3F). */
extern void (*D_00839460[])(DrawObjFull *obj);
s32 Partner_IsNotIdle(DrawObjFull *obj);
/* How long, in frames, an obeyed ad-lib keeps changing a partner's wishes, by character (0 to 7): 5400, 2700, 600,
   3600, 1800, 1200, 9000, 3600 (the count drops by one a frame at 30 a second: 600 is 20 seconds, 9000 five
   minutes). */
u16 D_00838CC0[8] = { 5400, 2700, 600, 3600, 1800, 1200, 9000, 3600 };

#ifdef VERSION_F2
typedef enum {
    HELP_ROW_OTHER,
    HELP_ROW_DYING
} HelpRow;

/* Which row of the help-chance table (D_007F1EB0, percent chances to go and help) to use: row 1 when the player is
   dying (how 1), row 0 when the player is in danger. Only Partner_ChooseGoal uses it, when it rolls whether the
   partner runs to help you. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline u8 HelpChanceRow(u8 how) {
    /* Written this way so it rebuilds the original exactly; the game plays the same. Code note: the two named
       answers make the game's own form of this test; plain 1 and 0 would build a different one. */
    return how == 1 ? HELP_ROW_DYING : HELP_ROW_OTHER;
}

/* The partner picks its next goal (the goal list is at the file top). Runs each frame through Partner_RunGoal, but
   does something only once the old goal has ended. You see the partner stop what it was doing and start something
   new: go to you, fight, pick something up.
   Order: its own trouble first (dying: goal 13; down: goal 14), then helping the player (goal 10), then items the
   player offers or wants (11, 12), then Cindy's healing (15), and last the strongest wish.
   Step map:
     1. may it choose now? (goal ended, a free move, not held, the room has places)
     2. Alyssa at a lock zone: use the item for it
     3. its own trouble: goals 13 and 14
     4. the player in trouble in this room: goal 10 (by chance)
     5. the player's items: goals 11 and 12, sorting its own items, a weapon to load
     6. Cindy: a healing item for the player (goal 15)
     7. otherwise the strongest wish's goal
   Name: worked out from what it does.
   How the games differ: File 2 adds step 2 and step 5's item sorting and weapon roll, helps a player in danger as
   well as a dying one, and goes to help only by the help-chance table's roll; File 1 always goes to a dying player.
   File 1 also lets motion kind 4 choose.
   Games: File 2 only.
   Versions: Japanese. */
void Partner_ChooseGoal(DrawObjFull *obj) {
    DrawObjFull *me;
    u8 how;
    DrawObjFull *other;
    s32 i;
    Zone *z;
    u8 item;
    u8 row;
    u8 best;
    u8 sel;

    how = 0;
    me = &gPlayers[0];
    /* Step 1. The other partner is player 2 for partner 1, else player 1. */
    if (obj->kind == 1) {
        other = &gPlayers[2];
    } else {
        other = &gPlayers[1];
    }
    /* Only once the old goal has ended: unk1074 is the "may choose" mark, which Partner_SetGoal puts on with goal 0. */
    if (obj->unk1074 == 0) {
        return;
    }
    /* Only in the free moves listed (motion kinds): 0 no special move, 1 walking, 3 running, 5 turning round, 0x3B
       carried while helped up, and the door and turning moves 0x1A, 0x21 to 0x24, 0x27, 0x2D to 0x2F, 0x31. */
    switch (obj->motionKind) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 5:
    case 0x1A:
    case 0x27:
    case 0x31:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x3B:
        break;
    default:
        return;
    }
    /* Not while it goes through a door (flag 0x10000) or a scene places it (flag 0x4000000), and not in a room with
       no places to walk to. */
    if (obj->flags & 0x4010000) {
        return;
    }
    if (get_single_room_node_count(obj->room) == 0) {
        return;
    }
    /* Step 2. Alyssa standing in a lock zone (zone kind 0xD, in the zone list the look step made) uses the
       lockpick func_007EE0E0 picks for that lock (using_items_f2.c; 0: none), through func_006370E0 (assembly, not
       in C yet), then ends her goal. You see her pick the lock. */
    if (obj->character == CHARACTER_ALYSSA && obj->motionKind != 0x33) {
        for (i = 0; i < D_0023C264; i++) {
            z = D_0084E0A0[i];
            if (z != NULL && z->kind == 0xD) {
                item = func_007EE0E0(obj, (u8 *)z);
                if (item == 0) {
                    break;
                }
                obj->usedSlot = item;
                obj->useItem = item;
                func_006370E0(obj, 1, 2);
                Partner_SetGoal(obj, 0);
                return;
            }
        }
    }
    obj->unk1083 = 0;
    /* Step 3. The partner is dying (status bit 8) and not marked 0x200 at 0x10BA: goal 13, go to the player and call
       for help. Carried while helped up (motion kind 0x3B): goal 14. */
    if (!(obj->f2_unk10BA & 0x200) && (obj->status & 8)) {
        Partner_SetGoal(obj, 13);
        return;
    }
    if (obj->motionKind == 0x3B) {
        Partner_SetGoal(obj, 14);
        return;
    }
    /* Step 4. Help the player (goal 10) when in the same room, when this partner is the one to answer (unk1081, the
       "who answers" mark, is 0) and when the other partner is not helping already. thinkStep[3] tells goal 10 why: 0
       dying, 1 motion kind 0x30 (sinking, with flag 0x1000000), 2 motion kind 0x25, 3 in danger. */
    if (me->room == obj->room && obj->unk1081 == 0 && other->goal != 10) {
        /* how: 1 the player is dying, 4 in danger, 0 while the player is in another hurt state (status bits 0x10 to
           0x100). */
        if (me->status & 8) {
            how = 1;
        }
        if (me->condition == CONDITION_DANGER) {
            how = 4;
        }
        if (me->status & 0x1F0) {
            how = 0;
        }
        if (how) {
            /* The player's last ad-lib (unk1075) was 5 and its "now" wishes still hold (unk1084, frames left):
               always go. */
            if (me->unk1075 == 5 && obj->unk1084 != 0) {
                Partner_SetGoal(obj, 10);
                obj->thinkStep[3] = how - 1;
                return;
            }
            /* Else, unless the no-roll timer at 0x10D4 runs, go by chance: the help-chance table's percent by
               inDanger (0 to 2; in File 2 a level Partner_Restart takes from the pair-of-characters table
               D_007F1E70): 0, 30, 70 for a player in danger; 10, 80, 100 for a dying one. */
            if (obj->f2_unk10D4 == 0) {
                row = HelpChanceRow(how);
                if ((f32)(random_number(1) % 100) < (f32)*(D_007F1EB0[0] + obj->inDanger + row * 3)) {
                    Partner_SetGoal(obj, 10);
                    obj->thinkStep[3] = how - 1;
                    return;
                }
            }
        }
        if (me->motionKind == 0x30 && (me->flags & 0x1000000)) {
            Partner_SetGoal(obj, 10);
            obj->thinkStep[3] = 1;
            return;
        }
        if (me->motionKind == 0x25) {
            Partner_SetGoal(obj, 10);
            obj->thinkStep[3] = 2;
            return;
        }
    }
    /* Step 5. The player holds an item out to this partner (the look step puts on the "offered" mark unk1080): goal
       11, take it. */
    if (obj->unk1080 == 1) {
        obj->wantItem = me->useItem;
        Partner_SetGoal(obj, 11);
        return;
    }
    /* The bring-an-item timer (unk108A; what sets it is not in our C yet) runs: goal 12, bring the player an item,
       unless the partner is marked 0x40 at 0x10BA. */
    if (obj->unk108A != 0 && obj->room == me->room) {
        obj->unk108A = 0;
        if (!(obj->f2_unk10BA & 0x40)) {
            Partner_SetGoal(obj, 12);
            return;
        }
    }
    /* The partner has been asked to sort its items (the count at 0x10B4 is not 0): it queues inventory event 0x20,
       "sort its items", and stops here if that started something. */
    if (obj->unk10B4 != 0 && obj->room == me->room) {
        obj->unk10B4 = 0;
        obj->inventoryEvents = 0x20;
        if (Partner_ServiceInventoryEvents(obj) != 0) {
            return;
        }
    }
    /* Unless the no-roll timer at 0x10B2 runs, by chance: goal 12 with the item choose_partner_item_to_load picks. The
       percent (0, 30, 70 by inDanger, as above) is in the three bytes after the help-chance table's six: row 2 reaches
       the next table. */
    if (obj->f2_unk_10B2 == 0 && obj->room == me->room &&
        (f32)(random_number(1) % 100) < (f32)D_007F1EB0[2][obj->inDanger]) {
        obj->unk108A = 0;
        obj->f2_unk10AC[0] = choose_partner_item_to_load(obj);
        Partner_SetGoal(obj, 12);
        return;
    }
    /* Step 6. Cindy with a healing item that suits the player: goal 15, take it to the player. */
    if (obj->character == CHARACTER_CINDY && me->room == obj->room &&
        Partner_PickHealingItem(obj, me, &obj->wantItem) != 0) {
        Partner_SetGoal(obj, 15);
        return;
    }
    /* Step 7. The strongest wish (the first of equals) picks the goal. With every wish at 0, or wish 5, 6 or 7 the
       strongest, nothing starts. */
    sel = 0xFF;
    best = 0;
    for (i = 0; i < 8; i++) {
        if (best < obj->weights[i]) {
            best = obj->weights[i];
            sel = i;
        }
    }
    switch (sel) {
    case 0:
        Partner_SetGoal(obj, 3);
        break;
    case 1:
        Partner_SetGoal(obj, 4);
        break;
    case 2:
        Partner_SetGoal(obj, 2);
        break;
    case 3: /* fight, or walk to a place while busy */
        if (Partner_IsNotIdle(obj) == 0) {
            Partner_SetGoal(obj, 5);
        } else {
            Partner_SetGoal(obj, 2);
        }
        break;
    case 4:
        Partner_SetGoal(obj, 1);
        break;
    }
}
#else
/* The partner picks its next goal (the goal list is at the file top). Runs each frame through Partner_RunGoal, but
   does something only once the old goal has ended. You see the partner stop what it was doing and start something
   new: go to you, fight, pick something up.
   Step map:
     1. may it choose now? (goal ended, a free move, not held, the room has places)
     2. its own trouble: dying, goal 13; down, goal 14
     3. the player in trouble in this room: goal 10
     4. the player's items: goals 11 and 12
     5. Cindy: a healing item for the player (goal 15)
     6. otherwise the strongest wish's goal
   Name: worked out from what it does.
   How the games differ: File 2's copy (above) also has Alyssa's zone item, helps a player in danger too and only
   by chance, opens the item menu on request and may load a weapon.
   Games: File 1 only.
   Versions: Japanese. */
void Partner_ChooseGoal(DrawObjFull *obj) {
    DrawObjFull *me = &gPlayers[0];
    DrawObjFull *other;
    s32 i;
    u8 best;
    u8 sel;

    /* Step 1. The other partner is player 2 for partner 1, else player 1. */
    if (obj->kind == 1) {
        other = &gPlayers[2];
    } else {
        other = &gPlayers[1];
    }
    /* Only once the old goal has ended: unk1074 is the "may choose" mark, which Partner_SetGoal puts on with goal 0. */
    if (obj->unk1074 == 0) {
        return;
    }
    /* Only in the free moves listed (motion kinds): 0 no special move, 1 walking, 3 running, 5 turning round, 0x3B
       carried while helped up, and the door and turning moves 0x1A, 0x21 to 0x24, 0x27, 0x2D to 0x2F, 0x31. */
    switch (obj->motionKind) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 0x1A:
    case 0x27:
    case 0x31:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x3B:
        break;
    default:
        return;
    }
    /* Not while it goes through a door (flag 0x10000) or a scene places it (flag 0x4000000), and not in a room with
       no places to walk to. */
    if (obj->flags & 0x4010000) {
        return;
    }
    if (get_single_room_node_count(obj->room) == 0) {
        return;
    }
    obj->unk1083 = 0;
    /* Step 2. The partner is dying (status bit 8): goal 13. Carried while helped up (motion kind 0x3B): goal 14. */
    if (obj->status & 8) {
        Partner_SetGoal(obj, 13);
        return;
    }
    if (obj->motionKind == 0x3B) {
        Partner_SetGoal(obj, 14);
        return;
    }
    /* Step 3. Help the player (goal 10) when in the same room, when this partner is the one to answer (unk1081, the
       "who answers" mark, is 0) and when the other partner is not helping already. thinkStep[3] tells goal 10 why: 0
       the player is dying, 1 in motion kind 0x30 (sinking) with flag 0x1000000, 2 in motion kind 0x25. */
    if (me->room == obj->room && obj->unk1081 == 0 && other->goal != 10) {
        if (me->status & 8) {
            Partner_SetGoal(obj, 10);
            obj->thinkStep[3] = 0;
            return;
        }
        if (me->motionKind == 0x30 && (me->flags & 0x1000000)) {
            Partner_SetGoal(obj, 10);
            obj->thinkStep[3] = 1;
            return;
        }
        if (me->motionKind == 0x25) {
            Partner_SetGoal(obj, 10);
            obj->thinkStep[3] = 2;
            return;
        }
    }
    /* Step 4. The player holds an item out to this partner (the look step puts on the "offered" mark unk1080): goal
       11, take it. The bring-an-item timer (unk108A; what sets it is not in our C yet) runs: goal 12. */
    if (obj->unk1080 == 1) {
        obj->wantItem = me->useItem;
        Partner_SetGoal(obj, 11);
        return;
    }
    if (obj->unk108A != 0 && obj->room == me->room) {
        obj->unk108A = 0;
        Partner_SetGoal(obj, 12);
        return;
    }
    /* Step 5. Cindy with a healing item that suits the player: goal 15, take it to the player. */
    if (obj->character == CHARACTER_CINDY && me->room == obj->room &&
        Partner_PickHealingItem(obj, me, (u8 *)&obj->wantItem) != 0) {
        Partner_SetGoal(obj, 15);
        return;
    }
    /* Step 6. The strongest wish (the first of equals) picks the goal. With every wish at 0, or wish 5, 6 or 7 the
       strongest, nothing starts. */
    sel = 0xFF;
    best = 0;
    for (i = 0; i < 8; i++) {
        if (best < obj->weights[i]) {
            best = obj->weights[i];
            sel = i;
        }
    }
    switch (sel) {
    case 0:
        Partner_SetGoal(obj, 3);
        break;
    case 1:
        Partner_SetGoal(obj, 4);
        break;
    case 2:
        Partner_SetGoal(obj, 2);
        break;
    case 3: /* fight, or walk to a place while busy */
        if (Partner_IsNotIdle(obj) == 0) {
            Partner_SetGoal(obj, 5);
        } else {
            Partner_SetGoal(obj, 2);
        }
        break;
    case 4:
        Partner_SetGoal(obj, 1);
        break;
    }
}
#endif

/* Asks whether the partner's current goal should stop because something it cares about happened. Each goal's
   thinking step calls it every frame with a mask of the events that may stop it; 1 stops the goal (the partner then
   chooses again), 0 lets it go on. You see the partner drop what it was doing, for example when an enemy comes into
   view.
   The mask is a set of yes-or-no bits, one per event. The urgent ones first (they count even during the hold time):
     0x80 the partner is dying, 0x100 it is carried while helped up (motion kind 0x3B), 0x200 the player holds an
     item out to it, 0x400 the bring-an-item timer (unk108A) runs (File 2: or it was asked to sort its items, 0x10B4),
     0x800 it is being hurt or held (status bit 0x200, File 2 0x400).
   Then, only once the hold timer (holdTimer) has run out (a goal can set it, goal 2 to 60 frames, 2 seconds, so the
   partner does not change its mind at once): a mask of 0 stops at once; 1 an ad-lib changed its wishes; 2 the
   player's health or virus level changed; 4 its own did; 8 the first enemy came into view; 0x10 the nearest danger
   band changed.
   It never stops a partner that is busy (Partner_IsBusy), except for File 2's 0x800.
   Name: worked out from what it does.
   How the games differ: File 2 tests 0x800 first, before the busy test.
   Games: Both games.
   Versions: Japanese. */
s32 test_single_actor_goal_interruption_mask(DrawObjFull *obj, s32 mask) {
    DrawObjFull *me = &gPlayers[0];

#ifdef VERSION_F2   /* File 2 tests status 0x400 (its 0x200) first: Partner_IsBusy counts it as busy */
    if ((mask & 0x800) && (obj->status & 0x400)) {
        return 1;
    }
#endif
    if (Partner_IsBusy(obj) != 0) {
        return 0;
    }
    if ((mask & 0x80) && (obj->status & 8)) {
        return 1;
    }
    if ((mask & 0x100) && obj->motionKind == 0x3B) {
        return 1;
    }
    if ((mask & 0x200) && obj->unk1080 == 1) {
        return 1;
    }
#ifdef VERSION_F2
    if (mask & 0x400) {
        if (obj->unk108A != 0) {
            return 1;
        }
        if (obj->f2_unk10B4 != 0) {
            return 1;
        }
    }
#else
    if ((mask & 0x400) && obj->unk108A != 0) {
        return 1;
    }
    if ((mask & 0x800) && (obj->status & 0x200)) {
        return 1;
    }
#endif
    if (obj->holdTimer != 0) {
        return 0;
    }
    if (mask == 0) {
        return 1;
    }
    if ((mask & 1) && obj->unk1083 != 0) {
        return 1;
    }
    if (mask & 2) {
        if (me->healthLevel != me->prevHealthLevel) {
            return 1;
        }
        if (me->virusLevel != me->prevVirusLevel) {
            return 1;
        }
    }
    if (mask & 4) {
        if (obj->healthLevel != obj->prevHealthLevel) {
            return 1;
        }
        if (obj->virusLevel != obj->prevVirusLevel) {
            return 1;
        }
    }
    if ((mask & 8) && obj->prevEnemiesSeen == 0 && obj->enemiesSeen != 0) {
        return 1;
    }
    if ((mask & 0x10) && obj->dangerNear != obj->prevDangerNear) {
        return 1;
    }
    return 0;
}

/* The partner's thinking for this frame: chooses a goal when the old one has ended, then runs that goal's thinking
   step. A step that ends its goal answers 1, and the partner chooses and runs again in the same frame, so it never
   stands idle for a frame between goals. Runs every frame from Partner_StepFrame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Partner_RunGoal(DrawObjFull *obj) {
    do {
        Partner_ChooseGoal(obj);
    } while (D_00839240[obj->goal](obj));
}

/* The partner's moves for this frame while it is in a room off screen (the off-screen mark unk105B is on): first
   sets the motion kind other players would see for its moving step (walking, climbing), then runs the step from the
   off-screen moving-step table. Nothing shows: the room is not drawn. Runs every frame from Partner_StepFrame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void dispatch_single_actor_off_room_action(DrawObjFull *obj) {
    Partner_SetActionForMoveStep2(obj);
    D_008394D0[obj->aiStep](obj);
}

/* The partner's moves for this frame in the room on screen: runs its moving step from the moving-step table, except
   while the game is loading (gOptions.unk10[2], set while a scenario loads or a room reloads). You see the partner
   walk, fight or use items. Runs every frame from Partner_StepFrame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void dispatch_actor_action_unless_paused(DrawObjFull *obj) {
    if (gOptions.unk10[2] == 0) {
        D_00839460[obj->aiStep](obj);
    }
}
#ifdef VERSION_F1_PAL
#define RIGHT_STICK 0xFA8
#else
#define RIGHT_STICK 0xF98
#endif

/* One frame of a computer partner's brain. Runs every frame for each partner. Its pad is cleared, then it looks,
   thinks and moves (see the file top), and its moves press its buttons and stick. It does nothing while the game is
   loading (gOptions.unk10[2]), while a room script has stopped it (unkFF1, script op 0x1A4), while a scripted
   reaction holds it (unkBD0), while a scripted paired move has control (D_0048C01D[0]) or while it is dead (status
   bit 0x20).
   Name: worked out from what it does.
   How the games differ: File 2 has its own copy, update_partner_frame (choosing_a_goal_f2.c).
   Games: File 1 only.
   Versions: Japanese. */
void Partner_StepFrame(DrawObjFull *obj) {
    s32 i;

    /* Nothing pressed, both sticks at rest. */
    obj->ctrl.cur = 0;
    obj->ctrl.pressed = 0;
    obj->ctrl.prev[0] = 0;
    for (i = 0; i < 2; i++) {
        /* Written this way so it rebuilds the original exactly; the game plays the same. Code note: the stick is
           found by counting bytes from the start of the character (8 bytes per stick); naming the field builds one
           machine step differently. */
        ((CtrlStick *)((u8 *)obj + i * 8 + RIGHT_STICK))->mag = 0;
        ((CtrlStick *)((u8 *)obj + i * 8 + RIGHT_STICK))->angle = 0;
        ((CtrlStick *)((u8 *)obj + i * 8 + RIGHT_STICK))->x = 0;
        ((CtrlStick *)((u8 *)obj + i * 8 + RIGHT_STICK))->y = 0;
    }
    /* The run mark (unkFF2[0]: 1 run, 0 walk; goal 2 clears it near its goal) back to run, unkFF2[1] to 0; no ad-lib
       to call yet this frame (unk1098). */
    obj->unkFF2[0] = 1;
    obj->unkFF2[1] = 0;
    obj->unk1098 = 0;
    /* Look, think, move: the moves from the off-screen table while it is in another room. */
    if (gOptions.unk10[2] == 0 && !obj->unkFF1 && !obj->unkBD0 && !D_0048C01D[0] &&
        !(obj->status & 0x20)) {
        func_00822520(obj);
        Partner_RunGoal(obj);
        if (obj->unk105B) {
            dispatch_single_actor_off_room_action(obj);
        } else {
            dispatch_actor_action_unless_paused(obj);
        }
    }
}

#ifdef VERSION_F2
/* File 2's partner fields from 0x106E on, as File 2's func_00822520 reads them: include/object.h places several of
   these a few bytes low, and File 2 has fields File 1 lacks (a third queued ad-lib, more timers). q0 to q2 are the
   queued ad-libs (q0 the one called now), t0 and t1 their delays in frames; b0, b8, c0, c8 are the wishes' mode, now,
   danger and total parts (File 1's weightsMode, weightsNow, weightsItem, weights). */
typedef struct {
    u8 unk0[0x106E];
    u16 w106E;          /* 0x106E */
    u8 unk1070[0x1094 - 0x1070];
    u8 flag94;          /* 0x1094 */
    u8 flag95;          /* 0x1095 */
    u8 unk1096;
    u8 f97;             /* 0x1097 */
    u8 unk1098[0x10B2 - 0x1098];
    u16 w10B2;
    u16 w10B4;
    u8 unk10B6[2];
    u16 w10B8;
    u16 w10BA;
    u8 q0;              /* 0x10BC */
    u8 q1;              /* 0x10BD */
    u8 q2;              /* 0x10BE */
    u8 unk10BF;
    u16 t0;             /* 0x10C0 */
    u16 t1;             /* 0x10C2 */
    s32 item;           /* 0x10C4 */
    u16 itemId;         /* 0x10C8 */
    u8 unk10CA[0x10D4 - 0x10CA];
    u16 w10D4;
    u16 w10D6;
    u8 *mode;           /* 0x10D8 */
    u8 b0[8];           /* 0x10DC */
    u8 b8[8];           /* 0x10E4 */
    u8 c0[8];           /* 0x10EC */
    u8 c8[8];           /* 0x10F4 */
} PartnerF2;
#define P2(o) ((PartnerF2 *)(o))

/* A partner's look round, every frame before it thinks (Partner_StepFrame / update_partner_frame). Nothing shows
   by itself; what it finds decides the partner's next goal and what it calls out.
   Step map:
     1. where it stands; is it stuck (then it drops its goal)
     2. which partner answers the player
     3. the danger part of its wishes
     4. the player's ad-lib: answer, and maybe obey (the "now" part)
     5. the most dangerous enemy in view
     6. add up the wishes; an item kept for later wins (255)
     7. is the player holding an item out to it?
     8. what to call out
     9. count the timers down
   How the games differ: File 2 answers the player's ad-libs from 1500 game units (File 1 1000), answers ad-lib 3
   (situation 18) and calls situation 19 while held by an enemy. It tells Partner_RollObeyAdLib which ad-lib it rolls
   for (0, 2, 1, 3 for ad-libs 2, 4, 5, 8); File 1 rolls ad-lib 8 once a room and always obeys ad-lib 5. File 2 keeps
   three queued ad-libs and more timers, and flag 0x10 at 0x10BA stops it taking an offered item.
   Games: File 2 only.
   Versions: Japanese. */
void func_00822520(DrawObjFull *obj) {
    s32 say = -1;
    DrawObjFull *me = &gPlayers[0];
    f32 v[3];
    s32 prio;
    s32 hit;
    u8 w[2][8];
    s32 i;
    s32 k;
    s32 n;
    s32 best;
    s32 near;
    DrawObjFull *other;
    s32 dist;
    Thing *t;
    Relation *r;
    s8 *d;
    s32 id;
    s32 cls;
    s32 j;
    PartnerF2 *p = P2(obj);

    if (obj->kind == 1) {
        other = &gPlayers[2];
    } else {
        other = &gPlayers[1];
    }
    /* Step 1. The room place it stands at (waitPlace). In the room on screen: the zones it stands in or faces
       (the zone list D_0084E0A0 and its count D_0023C264), and whether it is stuck. */
    obj->waitPlace = select_position_node_query_mode(obj, obj->pos, 0);
    if (obj->room == gOptions.room) {
        D_0023C264 = collect_actor_current_or_forward_regions(obj, D_0084E0A0);
        if (Partner_IsBusy(obj) == 0) {
            /* Stuck: a wall within 100 game units ahead, 10 above its feet, for 150 frames (5 seconds) on end. The
               partner then stops and drops its goal. */
            v[0] = 0.0f;
            v[1] = 0.0f;
            v[2] = 100.0f;
            flvecRotY(v, flConvertStoR((u16)obj->rot[1]));
            v[0] += obj->pos[0];
            v[1] += 10.0f + obj->pos[1];
            v[2] += obj->pos[2];
            if (Coll_IsBlockedOnGrid0(obj->pos, v, 0x1FFFF, 0, &hit) != 0) {
                obj->stuckTime++;
                if (obj->stuckTime >= 150) {
                    obj->stuckTime = 0;
                    Partner_SetAction(obj, 0);
                    Partner_SetGoal(obj, 0);
                }
            } else {
                obj->stuckTime = 0;
            }
        } else {
            obj->stuckTime = 0;
        }
        /* Motion kind 8 (set while pushing a box) also stops it. */
        if (obj->motionKind == 8) {
            Partner_SetAction(obj, 0);
            Partner_SetGoal(obj, 0);
        }
    } else {
        D_0023C264 = 0;
        obj->stuckTime = 0;
    }
    /* Step 2. Which partner answers the player (the "who answers" mark unk1081): 0 this one; 2 the player picked the
       other one with ad-lib 9 or 10 (the other's "picked" timer unk1088 runs); 1 the other one stands nearer. */
    obj->unk1081 = 0;
    if (obj->room == other->room && obj->unk1088 == 0) {
        if (other->unk1088 != 0) {
            obj->unk1081 = 2;
        } else if (!(gCharRelations[obj->kind][me->kind].dist <= gCharRelations[other->kind][me->kind].dist)) {
            obj->unk1081 = 1;
        }
    }
    /* Step 3. The danger part: the mode's "player in danger" row (flag94) and "partner in danger" row (flag95),
       the higher of each pair; wish 0 (stay beside the player) is 50 while the player is dying. */
    if (p->flag94 == 0) {
        memset(w[0], 0, 8);
    } else {
        memcpy(w[0], p->mode + 0x28, 8);
    }
    if (p->flag95 == 0) {
        memset(w[1], 0, 8);
    } else {
        memcpy(w[1], p->mode + 0x30, 8);
    }
    for (i = 0; i < 8; i++) {
        if (w[0][i] >= w[1][i]) {
            p->c0[i] = w[0][i];
        } else {
            p->c0[i] = w[1][i];
        }
    }
    if (me->status & 8) {
        p->c0[0] = 0x32;
    }
    /* Step 4. Within 1500 game units, a new ad-lib of the player's (the "new ad-lib" mark unk1082) and not answered
       in the last 90 frames (3 seconds). */
    if (gCharRelations[obj->kind][me->kind].dist < 1500 && obj->unk1086 == 0 && me->unk1082 != 0) {
        /* unk1075 is the player's last ad-lib (Speech_Update sets it). say is the partner's answer, a situation
           for Partner_QueueAdLib. An obeyed ad-lib copies the mode's row for it into the "now" wishes for the
           character's time in the obey-time table (D_00838CC0), held in unk1084, and puts on the "wishes changed"
           mark unk1083 (the goal stops, mask bit 1). After answering it waits 90 frames, 3 seconds (unk1086), before
           answering again. */
        switch (me->unk1075) {
        case 1:
            if (!(obj->status & 8)) {
                say = 10;
            }
            break;
        case 3:
            if (obj->unk1081 != 2) {
                if (!(obj->status & 8)) {
                    say = 18;
                }
            }
            break;
        case 9:
        case 10:
            /* Ad-lib 9 or 10 picks partner 1 or 2: that one answers for 300 frames (10 seconds, unk1088). */
            if (obj->kind == me->unk1075 - 8) {
                obj->unk1088 = 300;
                other->unk1088 = 0;
            }
            break;
        case 2:
            if (obj->unk1081 == 2) {
                break;
            }
            if (obj->unk1081 == 0) {
                if (!(obj->status & 8)) {
                    say = 5;
                }
                if (Partner_RollObeyAdLib(obj, me, 0) != 0) {
                    obj->unk1084 = D_00838CC0[obj->character];
                    obj->unk1083 = 1;
                    memcpy(p->b8, p->mode + 0x8, 8);
                }
            }
            obj->unk1086 = 90;
            break;
        case 4:
            if (obj->unk1081 == 2) {
                break;
            }
            if (obj->unk1081 == 0) {
                say = 6;
                if (Partner_RollObeyAdLib(obj, me, 2) != 0) {
                    obj->unk1084 = D_00838CC0[obj->character];
                    obj->unk1083 = 1;
                    memcpy(p->b8, p->mode + 0x18, 8);
                }
            }
            obj->unk1086 = 90;
            break;
        case 5:
            if (obj->unk1081 == 2) {
                break;
            }
            if (!(obj->status & 8)) {
                say = 7;
            }
            if (Partner_RollObeyAdLib(obj, me, 1) != 0) {
                obj->unk1084 = D_00838CC0[obj->character];
                obj->unk1083 = 1;
                memcpy(p->b8, p->mode + 0x10, 8);
            }
            obj->unk1086 = 90;
            break;
        case 8:
            if (obj->unk1081 == 2) {
                break;
            }
            if (obj->unk1081 == 0) {
                if (!(obj->status & 8)) {
                    say = 8;
                }
                if (Partner_RollObeyAdLib(obj, me, 3) != 0) {
                    obj->unk1084 = D_00838CC0[obj->character];
                    obj->unk1083 = 1;
                    memcpy(p->b8, p->mode + 0x20, 8);
                }
            }
            obj->unk1086 = 90;
            break;
        case 0:
            break;
        case 6:
            break;
        case 7:
            break;
        case 11:
            break;
        }
    }
    if (obj->unk1084 == 0) {
        memset(p->b8, 0, 8);
    }
    /* Step 5. The most dangerous enemy in view: each enemy kind has a class (the class table D_00839AB0), each class
       three distance bands in hundreds of game units and a priority (the danger table D_00838D60). The nearest band
       wins (0 nearest, 3 none), then the higher priority. Hidden enemies and those with enemy flag 0x200 (a mark
       other enemy code puts on) do not count. */
    n = 0;
    i = 0;
    near = 0xFF;
    while (gEnemiesNearPlayer[obj->kind][i] != 0xFF) {
        n++;
        i++;
    }
    best = 3;
    obj->prevEnemiesSeen = obj->enemiesSeen;
    obj->enemiesSeen = n;
    for (j = 0; j < n; j++) {
        id = gEnemiesNearPlayer[obj->kind][j];
        t = (Thing *)((u8 *)gEnemyPool + id * 0xDB0);   /* File 2's things are 0xDB0 bytes each */
        r = &gPlayerRelations[obj->kind][t->index];
        cls = D_00839AB0[t->kind];
        dist = r->dist;
        if (*(u8 *)&r->hidden == 0 && *(u8 *)&r->unk7 == 0 && !(t->enemyFlags & 0x200)) {
            d = D_00838D60[cls];
            for (k = 0; k < 3; k++) {
                if (dist < d[k] * 100) {
                    if (k < best) {
                        prio = d[3];
                        best = k;
                        near = (u8)id;
                    } else if (best == k && prio < d[3]) {
                        best = k;
                        near = (u8)id;
                        prio = d[3];
                    }
                    break;
                }
            }
        }
    }
    obj->prevDangerNear = obj->dangerNear;
    obj->dangerEnemy = near;
    obj->dangerNear = best;
    /* Step 6. Each wish is the sum of its three parts; the fight wish gets 60, 50, 40 or 0 by the danger band (the
       table D_0023B900). The wish kept at 0x10C4 is 255 while the partner still carries the item kept at 0x10C8. */
    memset(p->c8, 0, 8);
    for (i = 0; i < 8; i++) {
        p->c8[i] += p->b0[i];
        p->c8[i] += p->b8[i];
        p->c8[i] += p->c0[i];
    }
    p->c8[3] += D_0023B900[obj->dangerNear];
    if (p->item != -1) {
        if ((u8)Char_FindItemSlot(obj, p->itemId) == 0) {
            p->item = -1;
        } else {
            /* Written this way so it rebuilds the original exactly; the game plays the same. Code note: the wish is
               reached by adding its number first, then the wishes' place in the character; naming the field adds
               them the other way round. */
            FIELD((u8 *)(p->item + (s32)obj), u8, 0x10F4) = 0xFF;
        }
    }
    /* Step 7. The player in motion kind 0x15 at step 10 holds an item out: this partner takes it (the "offered" mark
       unk1080 goes to 1) when it answers and the other is not taking one already (goal 11). Not while it is marked
       0x10 at 0x10BA. */
    if (p->w10BA & 0x10) {
        obj->unk1080 = 0;
    } else if (me->motionKind == 0x15 && me->act[2] == 10 && me->room == obj->room) {
        if (obj->unk1081 == 0 && other->goal != 11 && obj->unk1080 == 0) {
            obj->unk1080 = 1;
        }
    } else {
        obj->unk1080 = 0;
    }
    /* Step 8. What to say: the idle remark (situation 9) every 60 frames (2 seconds); flag 0x200000 (put on as a hurt
       begins, Char_RunActionThree) calls situation 0 and flag 0x400000 (put on as an enemy's hold begins,
       Actor_RunActionFive) situation 1 (talking_f1.c lists the situations). */
    if (obj->remarkWait != 0) {
        obj->remarkWait--;
    } else {
        obj->remarkWait = 60;
        if (say == -1) {
            say = 9;
        }
    }
    if (obj->flags & 0x200000) {
        say = 0;
    }
    if (obj->flags & 0x400000) {
        say = 1;
    }
    /* Held by an enemy (motion kind 0xB0) at the grab's signal 6, with the mark at 0x1097: situation 19. */
    if (obj->motionKind == 0xB0 && obj->grabSignal == 6 && p->f97 == 1) {
        say = 19;
    }
    if (say != -1) {
        Partner_QueueAdLib(obj, say);
    }
    /* The queued ad-libs move up one when the first delay runs out. */
    if (p->t0 != 0) {
        (p->t0)--;
        if (p->t0 == 0) {
            p->q0 = p->q1;
            p->q1 = p->q2;
            p->t0 = p->t1;
            p->q2 = 0;
            p->t1 = 0;
        }
    }
    /* Step 9. The timers, one frame each: the "now" wishes (unk1084; the "wishes changed" mark unk1083 clears when it
       ends), the wait before answering again (unk1086), being picked (unk1088), bring-an-item (unk108A), File 2's
       five extra timers (0x10B4 sort items, 0x10B2 and 0x10D4 no-roll, 0x10B8, 0x10D6, and 0x106E), holdTimer and
       the off-screen timer (unk1060). unk107C (the room where a once-a-room ad-lib failed) clears in a new room. */
    if (obj->unk1084 != 0) {
        obj->unk1084--;
    } else {
        obj->unk1083 = 0;
    }
    if (obj->unk1086 != 0) {
        obj->unk1086--;
    }
    if (obj->unk1088 != 0) {
        obj->unk1088--;
    }
    if (obj->unk108A != 0) {
        obj->unk108A--;
    }
    if (p->w10B4 != 0) {
        p->w10B4--;
    }
    if (p->w10B2 != 0) {
        p->w10B2--;
    }
    if (p->w10B8 != 0) {
        p->w10B8--;
    }
    if (p->w10D4 != 0) {
        p->w10D4--;
    }
    if (p->w10D6 != 0) {
        p->w10D6--;
    }
    if (p->w106E != 0) {
        p->w106E--;
    }
    if (obj->holdTimer != 0) {
        obj->holdTimer--;
    }
    if (obj->unk107C != obj->room) {
        obj->unk107C = 0xFFFF;
    }
    if (obj->unk1060 != 0) {
        obj->unk1060--;
    }
}
#else
/* A partner's look round, every frame before it thinks (Partner_StepFrame). Nothing shows by itself; what it finds
   decides the partner's next goal and what it calls out.
   Step map:
     1. where it stands; is it stuck (then it drops its goal)
     2. which partner answers the player
     3. the danger part of its wishes
     4. the player's ad-lib: answer, and maybe obey (the "now" part)
     5. the most dangerous enemy in view
     6. add up the wishes; an item kept for later wins (255)
     7. is the player holding an item out to it?
     8. what to call out
     9. count the timers down
   How the games differ: File 2's copy (above) answers from 1500 game units, answers more ad-libs and keeps three
   queued ad-libs.
   Games: File 1 only.
   Versions: Japanese. */
void func_00822520(DrawObjFull *obj) {
    s32 say = -1;
    DrawObjFull *me = &gPlayers[0];
    f32 v[3];
    s32 prio;
    s32 hit;
    u8 w[2][8];
    s32 i;
    s32 k;
    s32 n;
    s32 best;
    s32 near;
    DrawObjFull *other;
    s32 dist;
    Thing *t;
    Relation *r;
    s8 *d;
    s32 id;
    s32 cls;
    s32 j;

    if (obj->kind == 1) {
        other = &gPlayers[2];
    } else {
        other = &gPlayers[1];
    }
    /* Step 1. The room place it stands at (waitPlace). In the room on screen: the zones it stands in or faces
       (the zone list D_0084E0A0 and its count D_0023C264), and whether it is stuck. */
    obj->waitPlace = select_position_node_query_mode(obj, obj->pos, 0);
    if (obj->room == gOptions.room) {
        D_0023C264 = collect_actor_current_or_forward_regions(obj, D_0084E0A0);
        if (Partner_IsBusy(obj) == 0) {
            /* Stuck: a wall within 100 game units ahead, 10 above its feet, for 150 frames (5 seconds) on end. The
               partner then stops and drops its goal. */
            v[0] = 0.0f;
            v[1] = 0.0f;
            v[2] = 100.0f;
            flvecRotY(v, flConvertStoR((u16)obj->rot[1]));
            v[0] += obj->pos[0];
            v[1] += 10.0f + obj->pos[1];
            v[2] += obj->pos[2];
            if (Coll_IsBlockedOnGrid0(obj->pos, v, 0x1FFFF, 0, &hit) != 0) {
                obj->stuckTime++;
                if (obj->stuckTime >= 150) {
                    obj->stuckTime = 0;
                    Partner_SetAction(obj, 0);
                    Partner_SetGoal(obj, 0);
                }
            } else {
                obj->stuckTime = 0;
            }
        } else {
            obj->stuckTime = 0;
        }
        /* Motion kind 8 (set while pushing a box) also stops it. */
        if (obj->motionKind == 8) {
            Partner_SetAction(obj, 0);
            Partner_SetGoal(obj, 0);
        }
    } else {
        D_0023C264 = 0;
        obj->stuckTime = 0;
    }
    /* Step 2. Which partner answers the player (the "who answers" mark unk1081): 0 this one; 2 the player picked the
       other one with ad-lib 9 or 10 (the other's "picked" timer unk1088 runs); 1 the other one stands nearer. */
    obj->unk1081 = 0;
    if (obj->room == other->room && obj->unk1088 == 0) {
        if (other->unk1088 != 0) {
            obj->unk1081 = 2;
        } else if (!(gCharRelations[obj->kind][me->kind].dist <= gCharRelations[other->kind][me->kind].dist)) {
            obj->unk1081 = 1;
        }
    }
    /* Step 3. The danger part: the mode's "player in danger" row and "partner in danger" row, the higher of each
       pair; wish 0 (stay beside the player) is 50 while the player is dying. */
    if (me->inDanger == 0) {
        memset(w[0], 0, 8);
    } else {
        memcpy(w[0], (u8 *)obj->modeInfo + 0x28, 8);
    }
    if (obj->inDanger == 0) {
        memset(w[1], 0, 8);
    } else {
        memcpy(w[1], (u8 *)obj->modeInfo + 0x30, 8);
    }
    for (i = 0; i < 8; i++) {
        if (w[0][i] >= w[1][i]) {
            obj->weightsItem[i] = w[0][i];
        } else {
            obj->weightsItem[i] = w[1][i];
        }
    }
    if (me->status & 8) {
        obj->weightsItem[0] = 0x32;
    }
    /* Step 4. Within 1000 game units, a new ad-lib of the player's (the "new ad-lib" mark unk1082) and not answered
       in the last 90 frames (3 seconds). */
    if (gCharRelations[obj->kind][me->kind].dist < 1000.0f && obj->unk1086 == 0 && me->unk1082 != 0) {
        /* unk1075 is the player's last ad-lib (Speech_Update sets it). say is the partner's answer, a situation
           for Partner_QueueAdLib. An obeyed ad-lib copies the mode's row for it into the "now" wishes for the
           character's time in the obey-time table (D_00838CC0), held in unk1084, and puts on the "wishes changed"
           mark unk1083 (the goal stops, mask bit 1). After answering it waits 90 frames, 3 seconds (unk1086), before
           answering again. */
        switch (me->unk1075) {
        case 1:
            if (!(obj->status & 8)) {
                say = 10;
            }
            break;
        case 9:
        case 10:
            /* Ad-lib 9 or 10 picks partner 1 or 2: that one answers for 300 frames (10 seconds, unk1088). */
            if (obj->kind == me->unk1075 - 8) {
                obj->unk1088 = 300;
                other->unk1088 = 0;
            }
            break;
        case 2:
            if (obj->unk1081 == 2) {
                break;
            }
            if (obj->unk1081 == 0) {
                if (!(obj->status & 8)) {
                    say = 5;
                }
                if (Partner_RollObeyAdLib(obj, me, 0) != 0) {
                    obj->unk1084 = D_00838CC0[obj->character];
                    obj->unk1083 = 1;
                    memcpy(obj->weightsNow, (u8 *)obj->modeInfo + 0x8, 8);
                }
            }
            obj->unk1086 = 90;
            break;
        case 4:
            if (obj->unk1081 == 2) {
                break;
            }
            if (obj->unk1081 == 0) {
                say = 6;
                if (Partner_RollObeyAdLib(obj, me, 0) != 0) {
                    obj->unk1084 = D_00838CC0[obj->character];
                    obj->unk1083 = 1;
                    memcpy(obj->weightsNow, (u8 *)obj->modeInfo + 0x18, 8);
                }
            }
            obj->unk1086 = 90;
            break;
        case 5:
            if (obj->unk1081 == 2) {
                break;
            }
            if (!(obj->status & 8)) {
                say = 7;
            }
            obj->unk1084 = D_00838CC0[obj->character];
            obj->unk1083 = 1;
            memcpy(obj->weightsNow, (u8 *)obj->modeInfo + 0x10, 8);
            obj->unk1086 = 90;
            break;
        case 8:
            if (obj->unk1081 == 2) {
                break;
            }
            if (obj->unk1081 == 0) {
                if (!(obj->status & 8)) {
                    say = 8;
                }
                if (Partner_RollObeyAdLib(obj, me, 1) != 0) {
                    obj->unk1084 = D_00838CC0[obj->character];
                    obj->unk1083 = 1;
                    memcpy(obj->weightsNow, (u8 *)obj->modeInfo + 0x20, 8);
                }
            }
            obj->unk1086 = 90;
            break;
        case 0:
            break;
        case 3:
            break;
        case 6:
            break;
        case 7:
            break;
        case 11:
            break;
        }
    }
    if (obj->unk1084 == 0) {
        memset(obj->weightsNow, 0, 8);
    }
    /* Step 5. The most dangerous enemy in view: each enemy kind has a class (the class table D_00839AB0), each class
       three distance bands in hundreds of game units and a priority (the danger table D_00838D60). The nearest band
       wins (0 nearest, 3 none), then the higher priority. Hidden enemies and those with enemy flag 0x200 (a mark
       other enemy code puts on) do not count. */
    n = 0;
    i = 0;
    near = 0xFF;
    while (gEnemiesNearPlayer[obj->kind][i] != 0xFF) {
        n++;
        i++;
    }
    best = 3;
    obj->prevEnemiesSeen = obj->enemiesSeen;
    obj->enemiesSeen = n;
    for (j = 0; j < n; j++) {
        id = gEnemiesNearPlayer[obj->kind][j];
        t = &gEnemyPool[id];
        r = &gPlayerRelations[obj->kind][t->index];
        cls = D_00839AB0[t->kind];
        dist = r->dist;
        if (*(u8 *)&r->hidden == 0 && *(u8 *)&r->unk7 == 0 && !(t->enemyFlags & 0x200)) {
            d = D_00838D60[cls];
            for (k = 0; k < 3; k++) {
                if (dist < d[k] * 100) {
                    if (k < best) {
                        prio = d[3];
                        best = k;
                        near = (u8)id;
                    } else if (best == k && prio < d[3]) {
                        best = k;
                        near = (u8)id;
                        prio = d[3];
                    }
                    break;
                }
            }
        }
    }
    obj->prevDangerNear = obj->dangerNear;
    obj->dangerEnemy = near;
    obj->dangerNear = best;
    /* Step 6. Each wish is the sum of its three parts; the fight wish gets 60, 50, 40 or 0 by the danger band (the
       table D_0023B900). The wish a script keeps (unk109C) is 255 while the partner still carries that script's
       item (unk10A0). */
    memset(obj->weights, 0, 8);
    for (i = 0; i < 8; i++) {
        obj->weights[i] += obj->weightsMode[i];
        obj->weights[i] += obj->weightsNow[i];
        obj->weights[i] += obj->weightsItem[i];
    }
    obj->weights[3] += D_0023B900[obj->dangerNear];
    if (obj->unk109C != -1) {
        if ((u8)Char_FindItemSlot(obj, *(u16 *)&obj->unk10A0) == 0) {
            obj->unk109C = -1;
        } else {
            obj->weights[obj->unk109C] = 0xFF;
        }
    }
    /* Step 7. The player in motion kind 0x15 at step 10 holds an item out: this partner takes it (the "offered" mark
       unk1080 goes to 1) when it answers and the other is not taking one already (goal 11). */
    if (me->motionKind == 0x15 && me->act[2] == 10 && me->room == obj->room) {
        if (obj->unk1081 == 0 && other->goal != 11 && obj->unk1080 == 0) {
            obj->unk1080 = 1;
        }
    } else {
        obj->unk1080 = 0;
    }
    /* Step 8. What to say: the idle remark (situation 9) every 60 frames (2 seconds); flag 0x200000 (put on as a hurt
       begins, Char_RunActionThree) calls situation 0 and flag 0x400000 (put on as an enemy's hold begins,
       Actor_RunActionFive) situation 1 (talking_f1.c lists the situations). */
    if (obj->remarkWait != 0) {
        obj->remarkWait--;
    } else {
        obj->remarkWait = 60;
        say = 9;
    }
    if (obj->flags & 0x200000) {
        say = 0;
    }
    if (obj->flags & 0x400000) {
        say = 1;
    }
    if (say != -1) {
        Partner_QueueAdLib(obj, say);
    }
    /* The queued ad-lib (unk1099) is called (unk1098) when its delay (unk109A) runs out. */
    if (obj->unk109A != 0) {
        obj->unk109A--;
        if (obj->unk109A == 0) {
            obj->unk1098 = obj->unk1099;
            obj->unk1099 = 0;
        }
    }
    /* Step 9. The timers, one frame each: the "now" wishes (unk1084; the "wishes changed" mark unk1083 clears when it
       ends), the wait before answering again (unk1086), being picked (unk1088), bring-an-item (unk108A), holdTimer
       and the off-screen timer (unk1060). unk107C (the room where a once-a-room ad-lib failed) clears in a new room. */
    if (obj->unk1084 != 0) {
        obj->unk1084--;
    } else {
        obj->unk1083 = 0;
    }
    if (obj->unk1086 != 0) {
        obj->unk1086--;
    }
    if (obj->unk1088 != 0) {
        obj->unk1088--;
    }
    if (obj->unk108A != 0) {
        obj->unk108A--;
    }
    if (obj->holdTimer != 0) {
        obj->holdTimer--;
    }
    if (obj->unk107C != obj->room) {
        obj->unk107C = 0xFFFF;
    }
    if (obj->unk1060 != 0) {
        obj->unk1060--;
    }
}
#endif

/* Starts a computer partner's brain afresh: no goal, no moving step, mode 0, the idle remark in 60 frames
   (2 seconds), no queued ad-lib, no item kept for later. For any player it first clears the first word of the
   offline script's buffer (D_008534C0); the rest is skipped for a player the pad controls (isNpc 0).
   Runs for each player slot when an offline game starts (Player_ResetProgress, from Players_ResetAllProgress).
   Name: worked out from what it does.
   How the games differ: File 2 has its own copy, Partner_Restart (choosing_a_goal_f2.c).
   Games: File 1 only.
   Versions: Japanese. */
void Partner_ResetBrain(DrawObjFull *obj) {
    /* Every player, partner or not: the offline script buffer's first word back to 0. */
    D_008534C0[0] = 0;
    if (obj->isNpc != 0) {
        /* Tell the room the partner is here again (Room_RegisterActor, then a message carrying 0); its on-screen
           mark (unk105B) to "not known" (0xFF), its new-room mark (unk1064), the script stop (unkFF1), the queued
           ad-lib (unk1098, unk1099, unk109A), the failed ad-lib's room (unk107C), the "wishes changed" mark
           (unk1083), the walk mark (unk1034) and the script's kept wish (unk109C) all cleared. */
        Room_RegisterActor(0, obj->kind);
        Partner_SendRoomMessage(obj, 0);
        obj->unk105B = 0xFF;
        obj->unk1064 = 0;
        obj->unkFF1 = 0;
        obj->unk1098 = 0;
        obj->unk1099 = 0;
        obj->unk109A = 0;
        obj->unk107C = 0xFFFF;
        obj->unk1083 = 0;
        obj->remarkWait = 0x3C;
        obj->unk1034 = 0;
        obj->unk109C = -1;
        Partner_SetGoal(obj, 0);
        Partner_SetAction(obj, 0);
        Partner_SetProfile(obj, 0);
    }
}

/* Gives the partner mode `mode` (0 to 19, D_00838860): the mode's wishes become its own, and the "now" and danger
   parts are cleared. A higher number is ignored. Called when a brain restarts (mode 0), by the room script op that
   sets a partner's mode, and when a save is restored; you see the partner act more boldly or cautiously after it.
   The modes table is D_00838860 (above).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Partner_SetProfile(DrawObjFull *obj, s32 mode) {
    PartnerMode *m;

    if (mode < 0x14) {
        obj->mode = mode;
        obj->modeInfo = m = &D_00838860[mode];
        memcpy(obj->weightsMode, m, 8);
        memset(obj->weightsNow, 0, 8);
        memset(obj->weightsItem, 0, 8);
    }
}

/* Gives the partner goal v (the list is at the file top) and starts its thinking step from the beginning. Goal 0
   ends the old goal: the old one is kept in prevGoal, and Partner_ChooseGoal may choose again (its "may choose" mark
   unk1074 goes to 1). Every thinking step calls it when it starts or ends a goal.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Partner_SetGoal(DrawObjFull *obj, u16 v) {
    s32 i;

    for (i = 0; i < 4; i++) {
        obj->thinkStep[i] = 0;
        obj->thinkTimer[i] = 0;
    }
    if (v != 0) {
        obj->unk1074 = 0;
    } else {
        obj->unk1074 = 1;
        obj->prevGoal = obj->goal;
    }
    obj->goal = v;
}

/* Gives the partner moving step v (the moving-step table's list, D_00839460 above) and starts it from the beginning;
   the old one is kept in prevAiStep. The thinking steps call it when they pick how the partner moves next.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Partner_SetAction(DrawObjFull *obj, u16 v) {
    obj->prevAiStep = obj->aiStep;
    obj->aiStep = v;
    Partner_ClearSubSteps(obj, v);
}

/* Starts the partner's moving step from the beginning: the four numbers that say how far into the step it is
   (moveSubStep) go to 0, and so does wayBusy (1 while a move along its route runs). v is not used. Partner_SetAction
   and Partner_EnterOrLeaveRoom call it. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Partner_ClearSubSteps(DrawObjFull *obj, u16 v) {
    s32 i;

    for (i = 0; i < 4; i++) {
        obj->moveSubStep[i] = 0;
    }
    obj->wayBusy = 0;
}

/* Whether the partner is busy: 1 in any move but the free ones listed (motion kinds 0 no special move, 1 walking, 3
   running, 5 turning round, 0x21 to 0x24 and 0x2D to 0x2F turning moves, 0x3B carried while helped up, and 2 and
   4), while it uses a door (flag 0x10000), a zone's event marks it (flag 0x20000) or a scene places it (flag
   0x4000000), or while it is being hurt or held (status bit 0x200, File 2 0x400). A busy partner's goal is not stopped
    and
   it is not tested for being stuck. Called every frame by the look and thinking steps.
   Name: worked out from what it does.
   How the games differ: in File 2 motion kind 4 counts as busy.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_IsBusy(DrawObjFull *obj) {
    switch (obj->motionKind) {
    case 0:
    case 1:
    case 2:
    case 3:
#ifndef VERSION_F2  /* File 2: action 4 is busy, and the status bit is 0x400 */
    case 4:
#endif
    case 5:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x3B:
        break;
    default:
        return 1;
    }
    if (obj->flags & 0x4030000) {
        return 1;
    }
#ifdef VERSION_F2
    return (obj->status & 0x400) != 0;
#else
    return (obj->status & 0x200) != 0;
#endif
}

/* Queues a room message about this partner with the number v in it (Room_QueueActorMessage), so the room's other
   code hears of it. Only Partner_ResetBrain and Partner_Restart call it, with 0, when a partner's brain restarts;
   nothing shows on screen. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Partner_SendRoomMessage(DrawObjFull *obj, s8 v) {
    u8 b[4];

    b[0] = v;
    b[1] = 0;
    b[2] = 0;
    b[3] = 0;
    Room_QueueActorMessage(0, obj->kind, b, -1);
}

/* Does nothing. Mark_Update calls it for a mark of type 0 (a player's), which needs no route update.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void single_actor_goal_support_no_op(void) {
}

/* Whether the player is too busy to be handed an item: 1 in the moves listed (motion kinds: 0xA busy at a door, 0xB
   walking to a spot, 0xD, 0x10, 0x1A, 0x25 to 0x32 and 0x39, 0x3A door and scripted moves), while the player uses a
   door (flag 0x10000), a zone's event marks the player (flag 0x20000) or a scene places the player (flag 0x4000000),
   or while the player is being hurt or held (status bit 0x200, File 2 0x400). The first argument is not used. The steps
   that bring the player an item (goals 12 and 15) call it and give up while it is 1. Name: worked out from what it
   does.
   How the games differ: File 1 also counts motion kinds 0xC and 0x2A; File 2 counts 0x33, 0x40, 0x44, 0x45, 0x46.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_OtherIsBusy(s32 unused, DrawObjFull *other) {
    switch (other->motionKind) {
    case 0x6:
    case 0x7:
    case 0xA:
    case 0xB:
#ifndef VERSION_F2
    case 0xC:
#endif
    case 0xD:
    case 0x10:
    case 0x1A:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
#ifndef VERSION_F2
    case 0x2A:
#endif
    case 0x2B:
    case 0x2C:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x30:
    case 0x31:
    case 0x32:
#ifdef VERSION_F2
    case 0x33:
#endif
    case 0x39:
    case 0x3A:
#ifdef VERSION_F2
    case 0x40:
    case 0x44:
    case 0x45:
    case 0x46:
#endif
        return 1;
    }
    if (other->flags & 0x4030000) {
        return 1;
    }
#ifdef VERSION_F2
    return (other->status & 0x400) != 0;
#else
    return (other->status & 0x200) != 0;
#endif
}

/* Goal 6's thinking step: ends the goal at once, so the partner chooses again next frame. Name: worked out from what
   it does.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_GoalReset(DrawObjFull *obj) {
    Partner_SetGoal(obj, 0);
    return 0;
}

/* Goal 0's thinking step: does nothing and answers 0 ("stop for this frame"). With no goal the partner just chooses
   one (Partner_ChooseGoal).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 single_actor_goal_zero_returns_zero(void) {
    return 0;
}

/* Whether the partner is doing something: 1 in any move but motion kinds 0 to 5 (0 no special move, 1 walking, 3
   running, 5 turning round, and 2 and 4; File 2 leaves out 4), while it uses a door (flag 0x10000) or a zone's event
   marks it (flag 0x20000), or while it is being hurt or held (status bit 0x200, File 2 0x400). Partner_ChooseGoal then
   picks goal 2 (walk to a place) in place of a fight. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_IsNotIdle(DrawObjFull *obj) {
    switch (obj->motionKind) {
    case 0:
    case 1:
    case 2:
    case 3:
#ifndef VERSION_F2
    case 4:
#endif
    case 5:
        break;
    default:
        return 1;
    }
    if (obj->flags & 0x30000) {
        return 1;
    }
#ifdef VERSION_F2
    return (obj->status & 0x400) != 0;
#else
    return (obj->status & 0x200) != 0;
#endif
}
