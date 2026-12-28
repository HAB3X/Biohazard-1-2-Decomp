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
/* The distance an enemy has left to walk. Code note: File 2's record names that value wayLeft; File 1's still calls
   the same place unkC40; this name picks the right one for each game. */
#ifdef VERSION_F2
#define DISTANCE_LEFT wayLeft
#else
#define DISTANCE_LEFT unkC40
#endif

/* Counts down the distance an enemy has left to move, by how far its animation moved it this frame.

   What the player sees: an enemy walks a set distance and then stops (or does what comes next).
   When the game runs it: once a frame from steps that walk a set distance (a character's side roll,
   Char_StepSideRoll, for one). The distance is in game units.
   In: t, the enemy; step, the piece of the step (act[2], how far through the step it is) to go to when the distance
   is used up. Out: nothing; at 0, act[2] becomes "step" and the animation does not move the enemy this frame.

   Name: worked out from what it does (first given by a fan's label list).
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

#ifdef VERSION_F1
/* Gives each bone of an enemy's model back the number of the model part it belongs to, from the table gBonePartNumbers
   (36 bones, or 73 when the enemy's form is 1). Model_ClearBonePartsForMotion below clears those numbers for one
   animation; this puts them back.

   When the game runs it: from player_25_f1.c, right after Model_ClearBonePartsForMotion. What the player sees is not
   known yet (the bones' part numbers decide which model part each bone carries).
   In: t, the enemy. Out: nothing. Code note: the bones are read from the model's list of bones (blockTable, 0x820
   into the model), and each bone's part number from its own record (EmBone.id, 0xC6 into it), by those places.

   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Model_RestoreBoneParts(Thing *t) {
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
            FIELD(p, u16, 0xC6) = gBonePartNumbers[t->form][i];
        }
    }
}
#endif

#ifdef VERSION_F1
/* Clears the part number (EmBone.id, at 0xC6) of each bone of the model that one animation moves, so those bones are
   no longer tied to their model part (Model_RestoreBoneParts above puts the numbers back). advance_motion_with_temp_
   track_ids (player_25_f1.c) clears them, moves one animation on, then restores them, so that animation is moved on
   by itself; what the player sees from that is not known yet.

   In: t, the enemy; n, the animation, as a number from 100 up: n / 100 is the set and n % 100 the animation in it.
   Out: nothing. It works out where that animation's entry sits in the enemy's animation file, gets the animation's
   data (mflRetrieve), and clears as many bones as the animation moves (a count kept near the start of that data).

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Model_ClearBonePartsForMotion(Thing *t, s16 n) {
    u8 *m = t->motions[0];
    s32 k = ((n / 100) * 200 + (n % 100) * m[1] - m[0]) * 2;
    void *r = mflRetrieve(FIELD(k + (s32)m, u16, 4));
    u32 i;
    void **parts = (void **)((u8 *)t->model + 0x820);

    for (i = 0; i < FIELD(r, s16, 0x2); i++) {
        FIELD(parts[i], s16, 0xC6) = 0;
    }
}
#endif

/* Keeps an enemy playing one animation: starts it (fading over 10 frames from the old one) if another is playing,
   otherwise moves it on by one frame.

   How the games differ: File 2 starts the animation with start_motion_on_all_tracks_set_two, File 1 with
   Enemy_StartMotionOnAllTracks.

   In: t, the enemy; motion, the animation's number. Out: nothing; when it starts the animation, the one that was
   playing is noted as its last motion. The rat's idle and wander steps call it every frame (Rat_IdleStep,
   Rat_Wander).

   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Actor_KeepMotion(Thing *t, s32 motion) {
    if (motion != (u16)t->layers[0].motion) {
        t->motion = (u16)t->layers[0].motion;
#ifdef VERSION_F2
        start_motion_on_all_tracks_set_two(t, motion, 0.0f, 10.0f); /* from frame 0, fading over 10 frames */
#else
        Enemy_StartMotionOnAllTracks(t, motion, 0.0f, 10.0f); /* from frame 0, fading over 10 frames */
#endif
    } else {
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    }
}

/* Returns a code for the animation the Queen Leech is playing, for the rusted rods to copy: 3 for 0xD2, 4 for 0xD3, 2
   for 0xD4, 5 for 0xCA, 0 for any other. The rusted rods are the metal rods the Queen Leech brings down in its fight
   (src/game/enemies/rusted_rods); they move with what it does. Which animations 0xD2, 0xD3, 0xD4 and 0xCA are is not
   known yet.

   When the game runs it: once a frame from the rusted rods (RustedRods_SyncMotion). In: nothing (gRustedRodsOwner is
   the Queen Leech). Out: the code.

   Name: worked out from what it does.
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
