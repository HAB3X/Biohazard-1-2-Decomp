// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > enemies > g mutant > g_mutant_set_motion_f2.c */
/* The G mutant (enemy type 29), File 2: starting its animations. */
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

/* Start one of the G mutant's animations on some of its animation layers. A layer marked 1 in the chosen row of a table
   keeps the animation it plays; the others change. When it is already playing that animation, it just moves on one
   frame.

   When the game runs it: as most steps begin. In: t, the G mutant; motion; layerRow, which layers change (0 all,
   1 all but the first, 2 only the first); start, the first frame; blend, the frames to change over. Out: nothing. */
void GMutant_SetMotion(Thing *t, s32 motion, u8 layerRow, f32 start, f32 blend) {
    if (t->motionTracks[0].motion != D_00720774[motion][0]) {
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->motionTracks[gLoopIndex].keepMotion = gGMutantKeptLayers[layerRow][gLoopIndex];
        }
        start_motion_on_unmarked_tracks(t, motion, blend, start);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    } else {
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    }
}
