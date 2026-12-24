/* BOTH GAMES | game > enemies > common > motion_change.c */
/* What enemies share: small jobs around animations.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "vu0.h"
#include "game_enemies_common_decls.h"
#include "actor_steps_f2.h"
#include "player_13_decls.h"
#include "enemy_motion_change_decls.h"

void *mflRetrieve(s32 handle);
void Enemy_StartMotionOnAllTracks(Thing *t, s32 motion, f32 start, f32 blend);
#ifdef VERSION_F2
#define DISTANCE_LEFT wayLeft
#else
#define DISTANCE_LEFT unkC40
#endif

/* Counts down the distance an enemy has left to move, by how far its animation moved it this frame.

   In: t, the enemy; step, the piece to go to when the distance is used up. Out: nothing; at 0, act[2] becomes "step"
   and the animation does not move the enemy this frame.

   Games: Both games.
   Versions: Japanese. */
void Actor_CountDownMoveDistance(Thing *t, s32 step) {
    t->DISTANCE_LEFT -= flAbs(t->rootMove[0]);
    if (t->DISTANCE_LEFT <= 0.0f) {
        t->act[2] = step;
        /* The animation must not move it this frame. */
        t->rootMove[0] = 0.0f;
        t->rootMove[1] = 0.0f;
        t->rootMove[2] = 0.0f;
    }
}

/* Gives each part of an enemy's model its number back from the table D_006D7330 (36 parts, or 73 for form 1).

   Games: Both games.
   Versions: Japanese. */
void Model_RestoreTrackIds(Thing *t) {
    u32 i;
    u32 n = 0x24;
    void **parts;
    void *p;

    if (t->form == 1) {
        n = 0x49;
    }
    parts = (void **)((u8 *)t->model + 0x820);
    for (i = 0; i < n; i++) {
        p = parts[i];
        if (p != NULL) {
            FIELD(p, u16, 0xC6) = D_006D7330[t->form][i];
        }
    }
}

/* Clears the number (at 0xC6) of each model part that one animation uses.

   In: t, the enemy; n, the animation: set n / 100, number n % 100 of the enemy's animation file. Out: nothing.

   Games: Both games.
   Versions: Japanese. */
void func_005A1680(Thing *t, s16 n) {
    u8 *m = t->motions[0];
    s32 k = ((n / 100) * 200 + (n % 100) * m[1] - m[0]) * 2;
    void *r = mflRetrieve(FIELD(k + (s32)m, u16, 4));
    u32 i;
    void **parts = (void **)((u8 *)t->model + 0x820);

    for (i = 0; i < FIELD(r, s16, 0x2); i++) {
        FIELD(parts[i], s16, 0xC6) = 0;
    }
}

/* Keeps an enemy playing one animation: starts it (blending over 10 frames) if another is playing, otherwise moves it
   on by one frame.

   In: t, the enemy; motion, the animation's number. Out: nothing; when it starts the animation, the one that was
   playing is noted in t->motion.

   Games: Both games.
   Versions: Japanese. */
void Actor_KeepMotion(Thing *t, s32 motion) {
    if (motion != (u16)t->layers[0].motion) {
        t->motion = (u16)t->layers[0].motion;
#ifdef VERSION_F2
        start_motion_on_all_tracks_set_two(t, motion, 0.0f, 10.0f);
#else
        Enemy_StartMotionOnAllTracks(t, motion, 0.0f, 10.0f);
#endif
    } else {
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    }
}

/* Returns a code for the animation the Queen Leech is playing, for the rusted rods to copy: 3 for 0xD2, 4 for 0xD3, 2
   for 0xD4, 5 for 0xCA, 0 for any other.

   Games: Both games.
   Versions: Japanese. */
s32 RustedRods_GetOwnerMotionCode(void) {
    s32 r;

    switch ((u16)gRustedRodsOwner->layers[0].motion) {
    case 0xD2:
        r = 3;
        break;
    case 0xD3:
        r = 4;
        break;
    case 0xD4:
        r = 2;
        break;
    case 0xCA:
        r = 5;
        break;
    default:
        r = 0;
        break;
    }
    return r;
}
