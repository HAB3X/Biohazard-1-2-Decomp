// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > scripts > scripts_22_f2.c */
/* GAME.BIN, File 2: starting Thanatos's motions, with its own tables.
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
#include "gamma_hunter_f1.h"
#include "game_scripts_f2_decls.h"
void start_motion_on_unmarked_tracks(Thing *t, s16 motion,
    s32 blend, f32 start);

/* Starts a motion (an animation, by its number) on Thanatos (the big boss) from frame start of the motion, blending
   in from the old motion over blend frames. It first calls func_006D47F0 (not turned into C yet) with the same
   values. Each animation layer (one part of the body's animation) gets its motion bank (the group of motions it
   plays from) from Thanatos's fixed table, by the variation set number given. When that motion already plays, it
   only moves it on by one frame. The same steps as GMutant_SetMotion with Thanatos's own tables.
   Runs whenever File 2's Thanatos starts a new motion (bursting in, walking, striking, flinching): you see him change
   movement. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Thanatos_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    func_006D47F0(t, motion, set, start, blend);
    if (((DrawObjFull *)t)->unk1F2 != D_0074CC14[motion][0]) {
        for (gSharedLoopCounter = 0; gSharedLoopCounter < t->anims->per; gSharedLoopCounter++) {
            t->layers[gSharedLoopCounter].unk10[0xB] = D_0074C908[set][gSharedLoopCounter];
        }
        start_motion_on_unmarked_tracks(t, motion, blend, start);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    } else {
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    }
}
