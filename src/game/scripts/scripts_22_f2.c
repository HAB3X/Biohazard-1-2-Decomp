// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > scripts > scripts_22_f2.c */
/* GAME.BIN, File 2: motion starts of two kinds of actor with their own tables. */
#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "gamma_hunter_f1.h"
#include "game_scripts_f2_decls.h"
void start_motion_on_unmarked_tracks(Thing *t, s16 motion,
    s32 blend, f32 start);

/* Same as GMutant_SetMotion with the tables D_0074CC14 and D_0074C908, after passing the motion to func_006D47F0.
   File 2 only. */
void Thanatos_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    func_006D47F0(t, motion, set, start, blend);
    if (((DrawObjFull *)t)->unk1F2 != D_0074CC14[motion][0]) {
        for (gSharedLoopCounter = 0; gSharedLoopCounter < t->anims->per; gSharedLoopCounter++) {
            t->layers[gSharedLoopCounter].unk10[0xB] = D_0074C908[set][gSharedLoopCounter];
        }
        start_motion_on_unmarked_tracks(t, motion, blend, start);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    } else {
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    }
}
