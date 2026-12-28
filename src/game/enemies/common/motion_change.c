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
#ifdef VERSION_F1_PAL
    /* SLES_515.89 keeps the distance at 0xC50, where File 2 does. */
    typedef struct {
        u8 pad[3152];
        f32 left;
    } PalThing;
    PalThing *p = (PalThing *)t;

    p->left -= flAbs(t->rootMove[0]);
    if (p->left <= 0.0f) {
#else
    t->DISTANCE_LEFT -= flAbs(t->rootMove[0]);
    if (t->DISTANCE_LEFT <= 0.0f) {
#endif
        t->act[2] = step;
        /* The animation must not move it this frame. */
        t->rootMove[0] = 0.0f;
        t->rootMove[1] = 0.0f;
        t->rootMove[2] = 0.0f;
    }
}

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
