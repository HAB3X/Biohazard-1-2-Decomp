/* FILE 2 ONLY | game > enemies > queen leech > queen_leech_helpers_f2.c */
/* Queen leech (type 19), File 2: starting a motion, finding the nearest player, sending its action online and
   starting its glide. */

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

/* Action 1, step 6. Becomes unhittable, then runs the watching step.
   File 2 only. */
void QueenLeech_WatchPlayersInvulnerable(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    QueenLeech_WatchPlayersStep(t);
}

/* Starts a motion with a blend of the given length from a frame (a motion that is playing already plays on) and
   turns its tracks on.
   File 2 only. */
void QueenLeech_StartMotion(DrawObjFull *o, s32 motion, s32 blend, f32 start) {
    if (o->unk1F2 != D_006FBA74[motion][0]) {
        start_motion_on_unmarked_tracks(o, motion, blend, start);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
    } else {
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
    }
}

/* Returns the number (0 to 3) of the in-game player nearest to the given actor, leaving out
   character 2 while the byte at 0x54B is 0x41; 0xFF when there is none.
   File 2 only. */
u8 QueenLeech_FindNearestPlayer(ActorF2 *who) {
    u8 best;
    f32 bestDist;
    f32 dist;

    best = 0xFF;
    bestDist = 999999;
    for (gQueenLeechLoop = 0; gQueenLeechLoop < 4; gQueenLeechLoop++) {
        /* @bug: the flag 8 test reads the best player so far instead of the one being looked at; until one is found
           that is entry 0xFF, past the table. */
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

/* In an online session, tells the other players about the queen leech's new action.
   File 2 only. */
void QueenLeech_SendActionOnline(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        Enemy_SendChangedMessage((ActorF2 *)t, t->tellOthers);
    }
}

/* Starts action 5 (gliding back to its saved place) at step 0.
   File 2 only. */
void QueenLeech_StartGlide(ActorF2 *a) {
    a->act[0] = QUEEN_LEECH_ACT_GLIDE_TO_SAVED_SPOT_STEP;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
}
