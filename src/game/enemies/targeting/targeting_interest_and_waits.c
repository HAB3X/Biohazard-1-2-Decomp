/* BOTH GAMES | game > enemies > targeting > targeting_interest_and_waits.c */
/* Enemies choosing a target: keeping the interest numbers up to date, random waits, and starting an animation.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "enemy_motion.h"
#include "thing.h"
#include "gamedecl.h"
#include "alpha_hunter_actions.h"
#include "game_enemies_targeting_decls.h"
#include "enums/enemy_type.h"

/* The start of an enemy's set of animations: byte 1 is how many layers it plays at once. */
typedef struct {
    u8 unk0;
    u8 nlayers;         /* 0x1 */
} MotionSet;

/* per player: how many times a zombie's interest in them has reached the top (offline play) */
extern s8 D_0023BF84[4];        /* per player, times t got close */

void Actor_StartMotionTrack(Thing *t, MotionSet *ms, s32 frame, u16 layer, f32 start, f32 blend);
s32 Session_IsOfflineGame(Thing *t);

/* Brings an enemy's interest in each player up to date (Enemy_ScoreAll does the work).

   When the game runs it: once a frame from most enemies' update functions.
   In: t, the enemy; c, how far it sees; a, how wide its view is; d, how near someone must be to be sensed outside the
   view; b, passed on. Out: nothing.

   Offline only, a zombie takes a strong interest (4000 or more) in the same player three times at most; after that its
   interest in that player is put to 0 each frame.

   Games: Both games.
   Versions: Japanese. */
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b) {
    if (Session_IsOfflineGame(t) != 0) {
        switch (t->kind) {
        case ENEMY_ZOMBIE:
            if (D_0023BF84[t->targetIndex] >= 3) {
                t->interest[0][t->targetIndex] = 0;
            } else {
                Enemy_ScoreAll(t, c, a, d, b);
                if (t->interest[0][t->targetIndex] >= 4000) {
                    D_0023BF84[t->targetIndex]++;
                }
            }
            break;
        default:
            Enemy_ScoreAll(t, c, a, d, b);
            break;
        }
    } else {
        Enemy_ScoreAll(t, c, a, d, b);
    }
}

#ifdef NON_MATCHING   /* 7 of 77 instructions differ: the two factors' float registers (f1 and f2) are swapped */
/* Returns a random wait after a hit, in frames of game time (at least 1).

   In: t, the enemy; kind picks the row of eight waits. The wait comes from D_006F7740 (seconds, by difficulty and kind)
   and is scaled by the percentage that D_006F79E0 holds for the weapon that hit the enemy.

   Not matched yet (see the note above).

   Games: Both games.
   Versions: Japanese. */
s16 Enemy_RollWaitByDifficulty(Thing *t, u8 kind) {
    u16 r = random_number(1) & 7;
    s16 n = (s16)(s32)(D_006F7740[gGameDifficulty[0] & 3][kind][r] * 60.0f * (D_006F79E0[t->hitWeapon] / 100.0f));

    n /= gFrameStep;
    if (n == 0) {
        n = 1;
    }
    return n;
}
#endif

/* Returns a random short wait from one row of D_006F7840, in frames of game time (at least 1).

   Games: Both games.
   Versions: Japanese. */
s16 Enemy_RollWaitFrames(u8 kind) {
    u16 r = random_number(1);
    s16 n = D_006F7840[kind][r & 7];

    n /= gFrameStep;
    if (n == 0) {
        n = 1;
    }
    return n;
}

/* Returns a random short wait from D_006F78D0 (2 to 6), in frames of game time (at least 1).

   Games: Both games.
   Versions: Japanese. */
s16 Enemy_RandomWaitFrames(void) {
    s16 n = D_006F78D0[random_number(1) & 7];

    n /= gFrameStep;
    if (n == 0) {
        n = 1;
    }
    return n;
}

/* NOT USED BY FILE 2: its own is in game/enemies/targeting/start_motion_on_unmarked_tracks_f2.c. */
/* Starts an animation on every layer of an enemy that is not marked to keep what it is playing.

   In: t, the enemy; motion, the animation's row in the table for this enemy type; blend, over how many frames to blend
   into it; start, the frame to start at. Out: nothing.

   How the games differ: File 2's copy is in start_motion_on_unmarked_tracks_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void start_motion_on_unmarked_tracks(Thing *t, s16 motion,
                                                                                         u32 blend, f32 start) {
    s16 i;
    s16 *f;

    f = &((ThingMotion6 *)gEnemyMotionTables[t->kind])[motion].frame;
    for (i = 0; i < t->anims->per; i++) {
        if (t->layers[i].unk10[0xB] == 0) {
            Actor_StartMotionTrack(t, (MotionSet *)t->anims, *f, i, start, blend);
            t->layers[i].motion = *f;
        }
    }
}
