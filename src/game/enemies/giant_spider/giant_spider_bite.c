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

/* Plays a stagger motion, then goes down (action 4, step 4 or 5, by its health) when it ends.
   Action 4, step 3. Runs every frame of the step; you see the spider stagger.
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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp > 0) {
                GiantSpider_StartAction(t, 4, 4);
            } else {
                GiantSpider_StartAction(t, 4, 5);
            }
        }
        break;
    }
}

/* While it has a target, bites: plays the bite motion with a hit zone, then chooses its next action.
   Action 2, step 3. Runs every frame of the step; you see the spider bite.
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
            t->parts[33] &= 0xFE;
            Sound_StartFromBank(t, 0x80, 1);
            break;
        case 1:
            profile = t->speedRow;
            if (Actor_AdvanceMotionTracks(t, gEnemySpeedsColumn2[t->speedRow][0]) > 0) {
                GiantSpider_ChooseAction(t);
                t->timer3 = 0x12C / gFrameStep;
            }
            break;
        }
    }
}
