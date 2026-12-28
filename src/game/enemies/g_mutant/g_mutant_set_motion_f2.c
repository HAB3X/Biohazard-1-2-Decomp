// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > enemies > g mutant > g_mutant_set_motion_f2.c */
/* The G mutant (enemy type 29), File 2: starting its animations.

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "g_mutant.h"
#include "gamma_hunter_f1.h"
#include "game_enemies_g_mutant_decls.h"

void start_motion_on_unmarked_tracks(Thing *t, s16 motion, s32 blend, f32 start);

/* Start one of the G mutant's animations. Each of its animation layers is first set to the animation set its variation
   uses (a table gives one animation set for each of its three variations, the versions of the G mutant). When it is
   already playing that animation, it just moves on one frame.

   When the game runs it: as most steps begin. In: t, the G mutant; motion; set, its variation (0 to 2); start, the
   first frame; blend, the frames to change over. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void GMutant_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    if (((DrawObjFull *)t)->unk1F2 != D_00720774[motion][0]) {
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->layers[gLoopIndex].unk10[0xB] = D_007213E0[set][gLoopIndex];
        }
        start_motion_on_unmarked_tracks(t, motion, blend, start);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    } else {
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    }
}
