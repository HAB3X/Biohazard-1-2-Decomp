/* BOTH GAMES | game > enemies > targeting > targeting_interest_and_waits.c */
/* Angles, distances and choosing who to attack: noticing a player, random waits and starting a motion. */

#include "common.h"
#include "enemy_motion.h"
#include "thing.h"
#include "gamedecl.h"
#include "alpha_hunter_actions.h"
#include "game_enemies_targeting_decls.h"
#include "enums/enemy_type.h"

typedef struct {
    u8 unk0;
    u8 nlayers;         /* 0x1 */
} MotionSet;

extern s8 D_0023BF84[4];        /* per player, times t got close */

void Actor_StartMotionTrack(Thing *t, MotionSet *ms, s32 frame, u16 layer, f32 start, f32 blend);
s32 Session_IsOfflineGame(Thing *t);

/* Runs Enemy_ScoreAll, which works out how well t knows each player (unkBF8). Offline, a zombie (type 1) gets to know
   player unkC26 well (4000 or more) three times at most; after that it forgets the player each time.
   Both games. */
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
/* One of kind's eight waits at random, by the difficulty (D_006F7740, in seconds), scaled by the percentage the
   weapon that hit t has in D_006F79E0, in game frames (at least 1).
   Both games. */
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

/* One of kind's eight frame counts (D_006F7840) at random, in game frames (at least 1).
   Both games. */
s16 Enemy_RollWaitFrames(u8 kind) {
    u16 r = random_number(1);
    s16 n = D_006F7840[kind][r & 7];

    n /= gFrameStep;
    if (n == 0) {
        n = 1;
    }
    return n;
}

/* One of D_006F78D0's frame counts at random, in game frames (at least 1).
   Both games. */
s16 Enemy_RandomWaitFrames(void) {
    s16 n = D_006F78D0[random_number(1) & 7];

    n /= gFrameStep;
    if (n == 0) {
        n = 1;
    }
    return n;
}

/* NOT USED BY FILE 2: its own is in game/enemies/targeting/start_motion_on_unmarked_tracks_f2.c. */
/* Starts motion from frame start on every layer of t that isn't held (byte 0x1B of the layer), blending by blend.
   File 1 only. */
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
