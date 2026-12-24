// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > scripts > scripts_10.c */
/* A motion start for another kind of enemy, the same steps as Thanatos_SetMotion. */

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

/* Starts motion `motion` from frame start, blending by blend, with each layer's motion bank as variation set has it
   (D_007092A0[set]): Thanatos_SetMotion's steps for another kind (func_006D3800, the banks,
   Enemy_StartMotionsFromTable and Actor_SetTrackRestartMarks). File 2 calls func_006DDD20 first instead, and when
   the motion asked for (by D_00709504) already plays, only ticks it.
   Both games. */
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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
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
