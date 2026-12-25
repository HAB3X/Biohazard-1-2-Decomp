/* FILE 1 ONLY | game > enemies > queen leech > queen_leech_helpers_f1.c */
/* The Queen Leech (enemy type 19), File 1: finding players, telling the other machines, and starting its glide.

   Games: File 1 only.
   Versions: Japanese. */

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

/* Waiting, step 6: nothing can hit the Queen Leech while it rears up and watches (QueenLeech_WatchPlayersStep).

   What the player sees: after a hit it shrugged off, the Queen Leech rears up and your attacks pass through it.
   When the game runs it: once a frame in action 1, step 6. In: n, the Queen Leech. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void QueenLeech_WatchPlayersInvulnerable(Npc *n) {
    n->unk31[1] = 0xFF; /* its no-hit timer (noHitTimer) at 0xFF: nothing can hit it */
    QueenLeech_WatchPlayersStep((Thing *)n);
}

/* Finds the player nearest to an enemy.

   When the game runs it: when a step of the Queen Leech ends and it picks its next target (QueenLeech_ChooseNext).
   In: who, the enemy. Out: the player's number, 0 to 3; 0xFF when no player counts. A player counts when in the game
   and not in motion kind 0x41 (what 0x41 is is not known yet).

   @bug (the original's): the status mark 8 test (what mark 8 is is not known yet) looks at the nearest player found so
   far, not at the one being tested. Until one is found it reads player number 0xFF, far past the four players.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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

/* Finds a player nearer than a given distance.

   When the game runs it: from its waiting steps, to see whether someone has come close.
   In: t, the Queen Leech; limit, the distance in game units. Out: the first such player's number plus 1 (1 to 4); 0
   when there is
   none; 0xFF when another player's machine runs this enemy. A player counts when in the game, without status mark 8,
   and not in motion kind 0x41 (what 8 and 0x41 are is not known yet).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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

/* (Online) tells the other players' machines what the Queen Leech is doing, when an action asked for that.

   When the game runs it: at the end of each frame, from QueenLeech_Update. Only in an online game
   (is_session_submode_1_or_2 answers 1 in one). In: t, the Queen Leech; its tellOthers holds the message to send (0:
   none). Out:
   nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void QueenLeech_SendActionOnline(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        Enemy_SendChangedMessage(t, t->tellOthers);
    }
}

/* Puts the Queen Leech in action 5, the glide back to its saved place (QUEEN_LEECH_ACT_GLIDE_TO_SAVED_SPOT_STEP is
   that action's number), from its first piece. Online, the shared slide code runs it from its table of enemy handlers
   (enemy_handlers_f1.c, enemy_handlers_f2.c: row 19, the Queen Leech) to start the slide to a place another player's
   console sent.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void QueenLeech_StartGlide(Thing *t) {
    t->act[0] = QUEEN_LEECH_ACT_GLIDE_TO_SAVED_SPOT_STEP;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
}
