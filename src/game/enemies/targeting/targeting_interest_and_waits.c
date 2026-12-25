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

/* Per player: how many zombies have a strong interest (4000 or more) in that player this frame (offline play).
   Enemy_UpdateAll (placement.c) sets all four back to 0 at the start of each frame. */
extern s8 D_0023BF84[4];

void Actor_StartMotionTrack(Thing *t, MotionSet *ms, s32 frame, u16 layer, f32 start, f32 blend);
s32 Session_IsOfflineGame(Thing *t);

/* Brings an enemy's interest in each player up to date. Interest is a score that builds while the enemy sees or
   hears a player and fades when it does not; it picks targets by it (250 to be noticed, 4000 is strong).
   func_00604870 (still in machine code) does the work.

   When the game runs it: once a frame from most enemies' moving-about code (Licker_RunMovingAction and others).
   In: t, the enemy; c, how far it sees; a, how wide its view is; d, how near someone must be to be sensed outside the
   view; b, passed on (what it is not known yet). Out: nothing.

   Offline, a cap for zombies: each frame at most three zombies may keep a strong interest in one player. The count
   per player (D_0023BF84) starts at 0 each frame (Enemy_UpdateAll) and goes up once for each zombie whose interest in
   its target reaches 4000; once three have, any further zombie's interest in that player is put to 0 that frame, so
   only three go for one player at a time.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b) {
    if (Session_IsOfflineGame(t) != 0) {
        switch (t->kind) {
        case ENEMY_ZOMBIE:
            if (D_0023BF84[t->targetIndex] >= 3) {
                t->interest[0][t->targetIndex] = 0;
            } else {
                func_00604870(t, c, a, d, b);
                if (t->interest[0][t->targetIndex] >= 4000) {
                    D_0023BF84[t->targetIndex]++;
                }
            }
            break;
        default:
            func_00604870(t, c, a, d, b);
            break;
        }
    } else {
        func_00604870(t, c, a, d, b);
    }
}

#ifdef NON_MATCHING   /* 7 of 77 instructions differ: the two factors' float registers (f1 and f2) are swapped */
/* Returns a random wait, such as how long an enemy lies down after a hit, in frames (at least 1).

   When the game runs it: as an enemy's down or lying step starts (Licker_SetStepTimers, Dog_StartStepTimers and
   others).
   In: t, the enemy; kind picks the row of eight waits. The wait comes from the wait table D_006F7740 (in seconds, by
   difficulty and kind, one of eight at random), turned into 60ths of a second (times 60), scaled by the percentage the
   weapon table D_006F79E0 holds for the weapon that hit the enemy, and halved by gFrameStep.

   Code note: this C does what the original does, but does not yet rebuild the same machine code (two numbers sit in
   swapped places), so the build uses the original's code here.
   Name: worked out from what it does (first given by a fan's label list).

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

/* Returns a random short count from one row of the table D_006F7840 (1 to 4 in its rows), divided by gFrameStep (at
   least 1). Enemies' steps use it for how long or how many times an idle lasts (the alpha hunter's and the crow's,
   among others); some count it down once a frame, some once an animation plays.
   Name: worked out from what it does (first given by a fan's label list).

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

/* Returns a random short count from the table D_006F78D0 (2 to 6), divided by gFrameStep (at least 1). Enemies' idle
   steps use it (the alpha hunter's, the crow's and the scissortail's, among others); some count it down once a frame,
   some once an animation plays (Scissortail_PlayMotionLoops counts plays).
   Name: worked out from what it does.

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
/* Starts an animation on every layer of an enemy (a layer is one animation playing on the model; several may play at
   once) that is not marked to keep what it is playing: the mark is byte 0xB of the layer's data (unk10[0xB]); a
   layer with it set is left alone. Enemies' own motion starters call it (Neptune_StartMotion, QueenLeech_StartMotion,
   Caterpillar_SetMotion and others) whenever one of their steps changes animation. The animation's number is looked
   up in the enemy type's row of gEnemyMotionTables (each type's list of its animations).

   In: t, the enemy; motion, the animation's row in the table for this enemy type; blend, over how many frames to blend
   into it; start, the frame to start at. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list; an early name, still in lower case).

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
