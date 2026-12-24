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

void Enemy_StartMotionOnAllTracks(DrawObjFull *o, s32 motion, f32 start,
                                                                           f32 blend);

/* Returns the direction of a player from an enemy, counted from the way the enemy faces.

   In: o, the enemy (no enemy: 0); k, the player's number. Out: the angle. It comes from the game's table of who is
   where (gPlayerRelations, worked out once a frame). An enemy with flag 0x80 set gets its own kept target angle
   instead.

   How the games differ: the flag word is at 0xC94 in File 1 and 0xCB0 in File 2.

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

/* Returns 1 when an enemy is hidden from a player (something stands between them), 0 when not. Always 0 for no enemy
   and for an enemy with flag 0x10.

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
/* Plays animation 0x64 over and over: piece 0 starts it, piece 1 keeps it going.

   In: o, the enemy. Out: nothing.

   How the games differ: File 2's copy is in common_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy_PlayLoopingMotion(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Enemy_StartMotionOnAllTracks(o, 0x64, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}
