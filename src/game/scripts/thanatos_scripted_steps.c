/* BOTH GAMES | game > scripts > thanatos_scripted_steps.c */
/* Thanatos while the room's script runs it: deciding to turn on a player.

   Games: Both games.
   Versions: Japanese. */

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

/* Decides whether Thanatos, while the room's script runs it, attacks a player now; you see it turn and go for them.
   Thanatos's scripted steps ask it (func_006D11C0).

   In: t, Thanatos. Out: 1 when it does (it starts action 2, attack, step 3); 0 when not. Only the machine that runs
   Thanatos decides, and not while its number at 0xD50 is not 0 (what that number is is not known yet). Two chances:
   - First chance, one in two: it attacks its present target when that player is more than 100 game units above or
     below it. @bug (in the original game): the "may it be targeted" test (Enemy_CanTargetPlayer) is passed a
     yes-or-no (is the target's kind 1?) in place of a player number, so it tests player 0 or 1. Its two answers, 1
     (may) and -1 (may not), both count as yes here, so this test always passes.
   - Second chance, one in two (one in 16 once it has any interest in a player): it goes through the players in its
     own order (the list at 0xBB6) and takes the first one the test answers 1 for (-1 is skipped), who becomes its
     target. This loop reads the answer correctly.

   Name: worked out from what it does.
   How the games differ: File 2 uses its own copies of the two tests (func_006DE5A0 and Enemy_CanTargetPlayerF2).

   Games: Both games.
   Versions: Japanese. */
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
        Enemy_CanTargetPlayer((DrawObjFull *)t, (s16)gScriptedThanatosTarget->kind == 1)) {
        d = gScriptedThanatosTarget->pos[1] - t->pos[1];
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
            t->target = gScriptedThanatosTarget = (Thing *)&gPlayers[t->unkBB6[k]];
            t->act[0] = 2;
            t->act[1] = 3;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return 1;
        }
    }
    return 0;
}

