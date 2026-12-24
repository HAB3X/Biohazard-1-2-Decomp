/* BOTH GAMES | game > scripts > thanatos_scripted_steps.c */
/* Thanatos under a script: patrolling, retargeting, following its route, chasing and jumping at its target. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "enemy.h"
#include "zone.h"
#include "gamedecl.h"
#include "options.h"
#include "item.h"
#include "game.h"
#include "script.h"
#include "message.h"
#include "job.h"
#ifdef VERSION_F2
/* File 2's own versions of these. */
#define Enemy_CanTargetPlayer Enemy_CanTargetPlayerF2
#endif
#include "thanatos_scripted_steps_decls.h"

/* Whether a scripted Thanatos turns on a player now (then it starts action 2, step 3, and this gives 1). Only the
   machine that runs it decides, and not while unk_D50 is set. Half the time it goes for its current target
   (D_0023C028) when that one can be picked (Enemy_CanTargetPlayer) and is more than 100 above or below it. Otherwise,
   with a
   chance of 8 in 16 (1 in 16 once it is interested in any player), it takes the first player in its unkBB6 order
   that it can pick.
   File 2 asks its own copies of the room-owner check and the target check.
   Both games. */
s32 Thanatos_ScriptedTryRetarget(Thing *t) {
    s8 r;
    s32 k;
    s16 j;
    s16 n;
    s16 i;
    f32 d;

#ifdef VERSION_F2
    if ((u8)func_006DE5A0(t) == 0) { /* File 2 asks its own copy */
        return 0;
    }
#else
    if ((u8)Enemy_IsRunByThisMachine(t) == 0) {
        return 0;
    }
#endif
    if (t->unk_D50 != 0) {
        return 0;
    }
    if ((random_number(1) & 0xF) < 8 &&
        Enemy_CanTargetPlayer((DrawObjFull *)t, (s16)D_0023C028->kind == 1)) {
        d = D_0023C028->pos[1] - t->pos[1];
        if (!(d <= 100.0f) || d < -100.0f) {
            t->act[0] = 2;
            t->act[1] = 3;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return 1;
        }
    }
    for (j = 0, n = 0; j < 4; j++) {
        if (t->interest[0][j] != 0) {
            n = 7;
        }
    }
    if ((random_number(1) & 0xF) < 8 - n) {
        for (i = 0; k = i, k < 4; i++) {
            r = Enemy_CanTargetPlayer((DrawObjFull *)t, t->unkBB6[k]);
            if (r == -1) {
                continue;
            }
            if (r == 1) {
                break;
            }
        }
        if (r == 1) {
            t->targetIndex = t->unkBB6[k];
            t->target = D_0023C028 = (Thing *)&gPlayers[t->unkBB6[k]];
            t->act[0] = 2;
            t->act[1] = 3;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return 1;
        }
    }
    return 0;
}

