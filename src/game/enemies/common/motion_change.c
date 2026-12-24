/* BOTH GAMES | game > enemies > common > motion_change.c */
/* GAME.BIN: changing an enemy's motion, with the blend time that suits the change. */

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
/* Starts motion from frame start: blend -5 (action 1 step 11) or 5 (action 1) per game frame,
   none otherwise. */
#ifdef NON_MATCHING   /* 7 words: the original also loads 5 for a last act[0] test that does nothing */
#pragma opt_propagation off
#pragma opt_propagation reset
#endif
#ifdef VERSION_F2
#define DISTANCE_LEFT wayLeft
#else
#define DISTANCE_LEFT unkC40
#endif

/* Counts t's distance left down by its speed (unk4E4); at 0 the speed is cleared and act[2] becomes
   step.
   Both games. */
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

/* Gives each part of t's model (0x24, or 0x49 with unk54D at 1) its word from D_006D7330.
   Both games. */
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

/* Clears the word at 0xC6 of the model parts that motion n (set n / 100, number n % 100 of
   t's motion file) lists.
   Both games. */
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

/* Keeps t in motion: starts it (blend 10, the old one noted in unk520) when layer 0 holds
   another, else advances the motion a frame.
   Both games. */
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

/* A number for the motion gRustedRodsOwner's first layer holds: 3, 4, 2 (0xD2 to 0xD4), 5 (0xCA),
   else 0.
   Both games. */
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
