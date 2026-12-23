/* FILE 1 ONLY | game > player > push and scripted > push_and_scripted_action_2d_f1.c */
/* GAME.BIN: character action states: the long-running states of a character (an action and its step in act[0..3]) and
   the record-event writers that pass a changed byte on to the other players. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "effect.h"
#include "item.h"
#include "job.h"
#include "alpha_hunter_actions.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "game_player_push_and_scripted_decls.h"
#include "push_and_scripted_action_2d_f1_decls.h"
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);

/* Plays the motion D_006DC170 of action 0x2D and stays in it.
   File 1 only. */
void Char_PlayAction2DMotion(DrawObjFull *o) {
    o->moveFlags |= 0x14;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2D;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC170, 0.0f, 20.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    }
}
