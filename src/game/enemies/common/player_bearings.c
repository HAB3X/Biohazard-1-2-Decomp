/* BOTH GAMES | game > enemies > common > player_bearings.c */
/* What enemies share: which way a player is from an enemy, and whether the enemy is hidden from that player.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "thing.h"
#include "options.h"
#include "room.h"
#include "talkcond.h"
#include "alpha_hunter_actions.h"

void Enemy_StartMotionOnAllTracks(DrawObjFull *o, s32 motion, f32 start, f32 blend);

/* Returns the direction of a player from an enemy, counted from the way the enemy faces.

   In: o, the enemy (no enemy: 0); k, the player's number. Out: the angle (0x10000 is a full turn). It comes from the
   game's table of who is where (gPlayerRelations), which keeps the direction from the player to the enemy: so the
   code turns it half a turn (0x8000, written as 0x7FFF + 1 as the original has it) and takes off the way the enemy
   faces. An enemy whose switches (enemyFlags) have 0x80 on gets the angle to its target it already has instead
   (what turns 0x80 on is not known yet). Enemy_PickTarget asks it as it weighs up each player.

   Code note: the enemy's switches and its kept angle are read by their places in its record, which differ between
   the two games, as the original reads them.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u16 Enemy_GetPlayerAngleOrOverride(DrawObjFull *o, s8 k) {
    if (o == NULL) {
        return 0;
    }
    if (FIELD(o, u32, VER(0xC94, 0xCB0)) & 0x80) {
        return FIELD(o, u16, VER(0xBD8, 0xBF4));
    }
    return (u16)gPlayerRelations[k & 3][o->index].angle + 0x7FFF + 1 - o->rot[1];
}

/* Returns 1 when an enemy is hidden from a player (the table of who is where marks it hidden), 0 when not. Always 0
   for no enemy and for an enemy whose switches (enemyFlags) have 0x10 on: such an enemy is never hidden (what turns
   0x10 on is not known yet). Enemy_Notices (whether an enemy notices a player) and Npc_MayInteractWith ask it.

   In: o, the enemy; k, the player's number (0 to 3).

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u8 Enemy_IsHiddenFromPlayer(Actor *o, s8 k) {
    if (o == NULL) {
        return 0;
    }
    if (FIELD(o, u32, VER(0xC94, 0xCB0)) & 0x10) {
        return 0;
    }
    return gPlayerRelations[k & 3][o->index].hidden;
}

/* NOT USED BY FILE 2: its own is in game/enemies/common/common_f2.c. */
/* Plays motion 0x64 (100; enemy motion numbers start at 0x64, so it is the enemy's first motion) over and over.
   act[2] counts how far through the step it is: piece 0 starts it, piece 1 keeps it going.

   When the game runs it: once a frame, for actions that only loop one motion: in File 1, four actions of the giant
   bee (its step table's entries 5 to 8). This copy is File 1's only; File 2's callers run the copy in common_f2.c.
   In: o, the enemy. Out: nothing.

   How the games differ: File 2's copy is in common_f2.c.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Enemy_PlayLoopingMotion(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Enemy_StartMotionOnAllTracks(o, 0x64, 0.0f, 0.0f); /* from frame 0, with no fade */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}
