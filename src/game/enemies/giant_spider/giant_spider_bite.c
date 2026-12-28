/* BOTH GAMES | game > enemies > giant spider > giant_spider_bite.c */
/* Giant spider (type 7), both games: the stagger and bite steps.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "ver.h"
#include "actor_steps_f2.h"
#include "gamma_hunter.h"
#include "surface_decls.h"
#include "game_enemies_licker_decls.h"

extern u8 gFrameStep;

void GiantSpider_ChooseAction(Thing *t);

/* Action 4, step 3: the spider staggers (its stagger motion, 0xE), then goes down on its back when it ends: step 4 (get
   up from its back) alive, step 5 (die on its back) dead.
   Runs every frame of the step; you see the spider stagger and fall.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantSpider_StaggerStep(Thing *t) {
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantSpider_PlayMotion(t, 0xE, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                GiantSpider_StartAction(t, 4, 4);
            } else {
                GiantSpider_StartAction(t, 4, 5);
            }
        }
        break;
    }
}

/* Action 2, step 3: while it has a target, the spider bites: it plays its bite motion (0xC) with its bite sound (0x80);
   its attack can hurt meanwhile. When the motion ends it chooses its next action and rests 5 seconds (timer3 = 0x12C /
   gFrameStep: 300 60ths).
   Runs every frame of the step; you see the spider bite.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantSpider_BiteStep(Thing *t) {
    u8 profile;

    if (t->target != NULL) {
        t->moveFlags |= 8; /* for this frame: it moves as far as its animation does */
        switch (t->act[2]) {
        case 0:
            t->act[2]++; /* on to the next piece */
            GiantSpider_PlayMotion(t, 0xC, 0.0f);
            /* Its attack can hurt (bit 0 of its contact byte off). */
            t->parts[33] &= 0xFE;
            Sound_StartFromBank(t, 0x80, 1);
            break;
        case 1:
            profile = t->speedRow; /* (read and not used) */
            if (Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeedsColumn2[t->speedRow][0]) > 0) {
                GiantSpider_ChooseAction(t);
                /* A 5-second rest before it may act again. */
                t->timer3 = 0x12C / gFrameStep;
            }
            break;
        }
    }
}
