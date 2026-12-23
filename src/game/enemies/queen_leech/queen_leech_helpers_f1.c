/* FILE 1 ONLY | game > enemies > queen leech > queen_leech_helpers_f1.c */
/* Queen leech (type 19), File 1: finding players, sending its action online, starting its tail swing and its glide. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "actor_step.h"
#include "queen_leech_steps.h"
#include "alpha_hunter_actions.h"
#include "caterpillar_init_f1.h"
#include "enemy_splash.h"
#include "enums/act_queen_leech.h"

extern s16 gQueenLeechLoop;                 /* a shared loop counter */

s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
f32 Enemy_MeasurePlayerDistance(s32 who, s8 p);
s32 Char2_IsInMotion41(DrawObjFull *o);
f32 Enemy_GetPlayerDistance(Thing *t, s8 p);

/* Action 1, step 6. Becomes unhittable, then runs the watching step.
   File 1 only. */
void QueenLeech_WatchPlayersInvulnerable(Npc *n) {
    n->unk31[1] = 0xFF;
    QueenLeech_WatchPlayersStep((Thing *)n);
}

/* Which of the four players is closest to who, of those in the game and not (as character 2) in motion 0x41; 0xFF when
   there is none.
   File 1 only. */
/* @bug: the status 8 test looks at the closest player so far, not at the one being tested; until one is found it reads
   player 0xFF, far past the four players.
   File 1 only. */
u8 QueenLeech_FindNearestPlayer(s32 who) {
    u8 best;
    f32 bestd;
    f32 d;

    best = 0xFF;
    bestd = (f32)999999;
    for (gQueenLeechLoop = 0; gQueenLeechLoop < 4; gQueenLeechLoop++) {
        if (Char_IsOutOfGame(&gPlayers[gQueenLeechLoop], 0) == 0 && !(gPlayers[best].status & 8) &&
            Char2_IsInMotion41(&gPlayers[gQueenLeechLoop]) == 0) {
            d = Enemy_MeasurePlayerDistance(who, (s8)gQueenLeechLoop);
            if (d < bestd) {
                best = gQueenLeechLoop;
                bestd = d;
            }
        }
    }
    return best;
}

/* The number (from 1) of the first player closer than limit, of those in the game, without status 8 and not (as
   character 2) in motion 0x41; 0 when there is none, 0xFF when another player's console runs this enemy.
   File 1 only. */
s32 QueenLeech_FindPlayerWithin(Thing *t, f32 limit) {
    s16 i;
    DrawObjFull *o;

    if (!(Enemy_IsRunByThisMachine(t) & 0xFF)) {
        return 0xFF;
    }
    for (i = 0; i < 4; i++) {
        o = &gPlayers[i];
        if (Char_IsOutOfGame(o, 0) == 0 && !(o->status & 8) &&
            Char2_IsInMotion41(o) == 0 &&
            Enemy_GetPlayerDistance(t, (s8)i) < limit) {
            return (i + 1) & 0xFF;
        }
    }
    return 0;
}

/* In an online session, tells the other players about the queen leech's new action.
   File 1 only. */
void QueenLeech_SendActionOnline(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        Enemy_SendChangedMessage(t, t->tellOthers);
    }
}

/* Starts action 5 (gliding back to its saved place) at step 0.
   File 1 only. */
void QueenLeech_StartGlide(Thing *t) {
    t->act[0] = QUEEN_LEECH_ACT_GLIDE_TO_SAVED_SPOT_STEP;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
}
