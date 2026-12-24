/* FILE 2 ONLY | game > enemies > queen leech > queen_leech_helpers_f2.c */
/* The Queen Leech (enemy type 19), File 2: starting an animation, finding the nearest player, telling the other
   machines, and starting its glide.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "ver.h"
#include "actor_f2.h"
#include "options.h"
#include "gamedecl.h"
#include "actord.h"
#include "actorm.h"
#include "enemy.h"
#include "game.h"
#include "item.h"
#include "actor_step.h"
#include "queen_leech_steps.h"
#include "caterpillar_init_f1.h"
#include "hurt_terminal_step.h"
#include "player_movement.h"
#include "game_enemies_queen_leech_decls.h"
#include "enums/act_queen_leech.h"

extern s16 D_006FBA74[][3];
void start_motion_on_unmarked_tracks(DrawObjFull *o, s16 motion,
    s8 blend, f32 start);

s32 Char_IsOutOfGame(ActorF2 *a, s32 x);
f32 Enemy_MeasurePlayerDistance(ActorF2 *t, s8 p);
s32 Char2_IsInMotion41(ActorF2 *a);
void Enemy_SendChangedMessage(ActorF2 *a, s8 se);

/* Waiting, step 6: nothing can hit the Queen Leech while it rears up and watches (QueenLeech_WatchPlayersStep).

   Games: File 2 only.
   Versions: Japanese. */
void QueenLeech_WatchPlayersInvulnerable(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    QueenLeech_WatchPlayersStep(t);
}

/* Plays one of the Queen Leech's animations: starts it, or moves it on by one frame if it is the one playing.

   In: o, the Queen Leech; motion, the animation's row in its table; blend, over how many frames to blend into it;
   start, the frame to start at. Out: nothing.

   How the games differ: File 1's copy (queen_leech_choose.c) always starts the animation.

   Games: File 2 only.
   Versions: Japanese. */
void QueenLeech_StartMotion(DrawObjFull *o, s32 motion, s32 blend, f32 start) {
    if (o->unk1F2 != D_006FBA74[motion][0]) {
        start_motion_on_unmarked_tracks(o, motion, blend, start);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
    } else {
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
    }
}

/* Finds the player nearest to an enemy.

   In: who, the enemy. Out: the player's number, 0 to 3; 0xFF when no player counts. A player counts when in the game
   and not in state 0x41.

   Games: File 2 only.
   Versions: Japanese. */
u8 QueenLeech_FindNearestPlayer(ActorF2 *who) {
    u8 best;
    f32 bestDist;
    f32 dist;

    best = 0xFF;
    bestDist = 999999;
    for (gQueenLeechLoop = 0; gQueenLeechLoop < 4; gQueenLeechLoop++) {
        /* @bug (the original's): the "status flag 8" test looks at the nearest player found so far, not at the one
           being tested. Until one is found it reads player number 0xFF, far past the four players. */
        if (Char_IsOutOfGame((ActorF2 *)&gPlayers[gQueenLeechLoop], 0) == 0
            && !(((ActorF2 *)&gPlayers[best])->unkBB8 & 8)
            && Char2_IsInMotion41((ActorF2 *)&gPlayers[gQueenLeechLoop]) == 0) {
            dist = Enemy_MeasurePlayerDistance(who, gQueenLeechLoop);
            if (dist < bestDist) {
                best = gQueenLeechLoop;
                bestDist = dist;
            }
        }
    }
    return best;
}

/* (Online) tells the other players' machines what the Queen Leech is doing, when an action asked for that.

   Games: File 2 only.
   Versions: Japanese. */
void QueenLeech_SendActionOnline(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        Enemy_SendChangedMessage((ActorF2 *)t, t->tellOthers);
    }
}

/* Puts the Queen Leech in action 5 (gliding back to its saved place), from the start.

   Games: File 2 only.
   Versions: Japanese. */
void QueenLeech_StartGlide(ActorF2 *a) {
    a->act[0] = QUEEN_LEECH_ACT_GLIDE_TO_SAVED_SPOT_STEP;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
}
