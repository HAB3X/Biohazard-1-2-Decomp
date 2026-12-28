// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > scripts > scripts_10.c */
/* GAME.BIN: starting an enemy's motion with a variation set (the same steps as Thanatos_SetMotion).
   Games: Both games.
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
#include "script_range_step.h"
#include "gamma_hunter_f1.h"
#include "game_scripts_decls.h"
#include "scripts_10_decls.h"
void func_006D3800(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void Enemy_StartMotionsFromTable(Thing *t, s16 motion, u32 blend, f32 start);

/* Starts a motion (an animation, by its number) on enemy t from frame start of the motion, blending in from the
   old motion over blend frames. Each animation layer (one part of the body's animation) first gets its motion bank
   (the group of motions it plays from) from a fixed table, by the variation set number given. The same steps as
   Thanatos_SetMotion, with this file's own tables.
   Runs whenever the room script's Thanatos (the one scenes move) starts a new motion: walking, turning, leaping,
   reacting to a hit. You see him change movement.
   Name: worked out from what it does.
   How the games differ: File 1 first calls func_006D3800 (not turned into C yet) with the same values. File 2 first
   calls func_006DDD20 (not turned into C yet), and when the motion asked for already plays, only moves it on by one
   frame.
   Games: Both games.
   Versions: Japanese. */
void Enemy_StartMotionForSet(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
#ifdef VERSION_F2
    func_006DDD20(t);
    /* File 2 only ticks the motion when it is already the one asked for. */
    if ((u16)t->layers[0].motion != D_00709504[motion][0]) {
        for (D_0023C034 = 0; D_0023C034 < t->anims->per; D_0023C034++) {
            t->layers[D_0023C034].unk10[0xB] = D_007092A0[set][D_0023C034];
        }
        Enemy_StartMotionsFromTable(t, motion, blend, start);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    } else {
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    }
#else
    func_006D3800(t, motion, set, start, blend);
    for (D_0023C034 = 0; D_0023C034 < t->anims->per; D_0023C034++) {
        t->layers[D_0023C034].unk10[0xB] = D_007092A0[set][D_0023C034];
    }
    Enemy_StartMotionsFromTable(t, motion, blend, start);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
#endif
}
