// cc: mwcps2-3.0b52-030722 -O3
/* FILE 1 ONLY | game > enemies > zombie > zombie_timed_entrances_f1.c */
/* Zombie (type 1), File 1 only: two timed entrances (Zombie_HideThenWalkAndGetUp and Zombie_StandThenRaiseFlag) of a
   zombie that waits hidden for its enemy set or for an event flag.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 1 only.
   Versions: Japanese. */
#include "thing.h"
#include "gamedecl.h"
#include "actor_step.h"
#include "regis_licker.h"
#include "game_enemies_alpha_hunter_decls.h"
#include "game_enemies_licker_decls.h"


s32 Actor_AdvanceMotionTracks(Thing *t, f32 speed);
void Actor_SetTrackRestartMarks(Thing *t);
void EvFlag_PutAsOurs();
void Enemy_EnterAction(Thing *t, s32 act, s32 step);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void Zombie_SetMotionFromFrame(Thing *t, s32 motion, s8 mode, f32 frame);
void Enemy_ClearAndSendEvent(Thing *t, s32 flag);
void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);
void Enemy_SaveOldActionAndEnd(Thing *t);

/* The entrance's own byte: its wait in seconds or its event flag. */
typedef struct {
    u8 pad0[0xBB1];
    u8 value; /* 0xBB1 */
} EntranceEnemy;

/* Action 5, timed entrance: it stays hidden until its enemy set is ready, tells the other players and waits that
   set's delay; then it shows itself. Usually it walks for the seconds its entrance byte names and then ends the
   action (piece 2) to pick its next one. Only in the Outbreak scenario's room 1, variant 1 (gOptionsScenario: scenario,
   room and variant all 1) it skips the walk: it plays three motions in turn (pieces 3 to 5) and then gets up (action
   4, step 12, Zombie_GetUpBlend).
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 33; you see a zombie appear and walk in.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_HideThenWalkAndGetUp(Thing *t) {
    s16 left;
    u8 who;
    s16 delay;

    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0; /* not drawn */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            who = t->set;
            delay = gEnemySets[who].startDelay;
            t->timer1 = delay * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 1:
        left = t->timer1 - 1;
        t->timer1 = left;
        if (left <= 0) {
            t->visible = 1; /* drawn */
            if (gOptionsScenario[0] == 1 && gOptionsScenario[1] == 1 && gOptionsScenario[2] == 1) {
                t->act[2] = 3;
                Zombie_SetMotionBlend(t, 0x36, 0);
            } else {
                t->act[2]++; /* on to the next piece */
                t->timer1 = ((EntranceEnemy *)t)->value * 0x3C / gFrameStep;
                Zombie_SetMotion(t, 8, 0);
                Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
            }
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        left = t->timer1 - 1;
        t->timer1 = left;
        if (left <= 0) {
            Enemy_SaveOldActionAndEnd(t);
        }
        break;
    case 3:
        if ((s8)Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 8, 0);
        }
        break;
    case 4:
        if ((s8)Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x68, 0);
        }
        break;
    case 5:
        if ((s8)Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Enemy_EnterAction(t, 4, 0xC);
        }
        break;
    }
}

/* Tells whether event flag id is on. The event flags are flag bank 6 of gWorldState: one on/off mark per flag, 32 to a
   word. Zombie_StandThenRaiseFlag below asks it before it raises its flag.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline s32 EvFlagIsSet(s32 id) {
    u8 b = id;
    u32 word = gWorldState.flagBanks[6][b >> 5];
    return (word & (1 << (b & 0x1F))) != 0;
}

/* Action 5, entrance with an event flag: the zombie stands in view, waits for its enemy set, counts the set's delay
   down, raises its event flag, plays its next motion and then walks its route (action 1 step 1, Zombie_WalkRoute).
   It skips to that last motion at once only when it has a flag number (its entrance byte not 0) and that flag is
   already raised.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 36; you see a zombie standing still that starts to
   move.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_StandThenRaiseFlag(Thing *t) {
    s16 left;
    u8 flag;
    s32 id;

    t->moveFlags = 0xD;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        if (((EntranceEnemy *)t)->value != 0) {
            if (EvFlagIsSet(((EntranceEnemy *)t)->value)) {
                t->act[2] = 3;
                Zombie_SetMotionBlend(t, 0, 0);
                Enemy_ClearAndSendEvent(t, 1);
                break;
            }
        }
        Zombie_SetMotionFromFrame(t, 0x58, 0, (f32)(s32)(random_number(1) % 0x50));
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 0x3C / gFrameStep;
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        left = t->timer1 - 1;
        t->timer1 = left;
        if (left <= 0) {
            t->act[2]++; /* on to the next piece */
            id = ((EntranceEnemy *)t)->value;
            if (id != 0) {
                flag = id;
                if (!EvFlagIsSet(flag)) {
                    EvFlag_PutAsOurs(flag, 1);
                }
            }
            Enemy_ClearAndSendEvent(t, 1);
            Zombie_SetMotionBlend(t, 0x59, 0);
        }
        break;
    case 3:
        if ((s8)Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Enemy_EnterAction(t, 1, 1);
        }
        break;
    }
}
