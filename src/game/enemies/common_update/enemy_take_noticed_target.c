// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > common update > enemy_take_noticed_target.c */
/* What every enemy shares: taking the one it notices as its target.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "common_update.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "dog_f1.h"
#include "alpha_hunter_actions.h"
#include "caterpillar_init_f1.h"
#include "enemy_messages_f2_externs.h"
#include "enums/actor_type.h"


/* Makes an enemy that is already holding on to a target turn on whoever last did something to it (its "partner"; when
   it has just been hit, the one who hit it), when it notices them within its sight range.
   Runs when a zombie is hurt or gets up again (Zombie_TurnAndRecoil, Zombie_ChooseAfterGetUp, Enemy45_Hurt); you see
   it turn on that character.
   In: t, the enemy; flag, passed to Enemy_Notices. Out: 1 when it took them, else 0 (another machine runs it, it is
   not holding on to a target yet, a script moves it, or it does not notice them).
   It forgets its other targets, its interest in them is set to the highest value (8191), and it holds on for one of 8
   numbers of seconds picked at random from a table, and for 5 seconds on a second timer.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Enemy_TakeNoticedTarget(Thing *t, s32 flag) {
    Thing *src;
    s16 mult;

    if ((u8)Enemy_IsRunByThisMachine(t) == 0) {
        return 0;
    }
    if (!(t->enemyFlags & 0x20)) {
        return 0;
    }
    if (t->scripted == 1) {
        return 0;
    }
    src = t->partner;
    if (Enemy_Notices(t, src, 0x10000, flag, t->sightRange) != 0) {
        Enemy_ForgetTargets(t);
        t->targetIndex = src->kind;
        if (src->type == ACTOR_TYPE_PLAYER) {
            t->target = &gPlayers[src->index];
            t->targetIsNpc = 0;
        } else {
            t->target = &gNpcPool[src->index];
            t->targetIsNpc = 1;
        }
        t->interest[t->targetIsNpc][t->targetIndex] = 0x1FFF;
        t->enemyFlags |= 0x20;
        gEnemySets[t->set].dead |= 0x20;
        mult = D_0023AFC8[random_number(0) & 7];
        t->targetHoldFrames = mult * (s16)(60 / gFrameStep);
        ((TargetHoldView *)t)->holdTimer = 300 / gFrameStep;
        return 1;
    }
    return 0;
}
