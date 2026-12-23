/* FILE 2 ONLY | game > player > push and scripted > push_and_scripted_twins_f2.c */
/* GAME.BIN, File 2 only: functions that File 1 has once, and File 2 has again at other
   addresses under its own names (same code, other data addresses and offsets). */

#include "common.h"
#include "object.h"
#include "game.h"
#include "thing.h"
#include "alpha_hunter_actions.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "player_push_and_scripted_f2_decls.h"
#include "push_and_scripted_11_f2_decls.h"
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);

/* Plays the looping motion of action 0x31 and ticks its animation.
   File 2 only. */
void func_00607050(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x31;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, D_0071DD18, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    }
}
