/* FILE 2 ONLY | game > enemies > crow > crow_move_steps_f2.c */
/* File 2's crow: move steps 3 and 4 of action 1 (play the motion once, then pick the next step, or wait and go for
   a target that has come near). */

#include "common.h"
#include "object.h"
#include "game.h"
#include "thing.h"
#include "effect.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_type30.h"
#include "enemy_update.h"
#include "gamedecl.h"
#include "hurt_terminal_step.h"
#include "vu0.h"
#include "game_effects_pool_decls.h"
#include "game_types.h"
#include "tentacle_tip.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "collapse_and_room_sound_steps_f2_decls.h"

/* The row of the crow's random wait table (Enemy.waitRow, which Character does not name). */
#define CROW_WAIT_ROW(o) FIELD(o, u8, 0xCA2)

/* Action 1, step 3: plays motion 3 once, then picks the next step, or waits and goes for a target that has come
   near.
   File 2 only. */
void Crow_MoveStep3F2(DrawObjFull *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Crow_SetMotion(o, 3, 0.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 1:
        if (o->timer3 != 0) {
            Crow_TakeOffOrChooseNextStepF2(o);
        } else if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Crow_ChooseNextMoveStep(o);
        } else if (Enemy_PickTarget(o, 0xFA)) {
            o->act[2]++;
            o->timer0 = Enemy_RollWaitFrames(CROW_WAIT_ROW(o));
        }
        break;
    case 2:
        if (o->timer3 != 0) {
            Crow_TakeOffOrChooseNextStepF2(o);
        } else {
            t = o->timer0 - 1;
            o->timer0 = t;
            if (t < 0) {
                if (Enemy_PickTarget(o, 0xFA)) {
                    Crow_TakeOffOrChooseNextStepF2(o);
                } else {
                    o->act[2] = 1;
                }
            }
        }
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    }
}

/* Action 1, step 4: plays motion 4 once, then picks the next step, or waits and goes for a target that has come
   near.
   File 2 only. */
void Crow_MoveStep4F2(DrawObjFull *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Crow_SetMotion(o, 4, 0.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 1:
        if (o->timer3 != 0) {
            Crow_TakeOffOrChooseNextStepF2(o);
        } else if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Crow_ChooseNextMoveStep(o);
        } else if (Enemy_PickTarget(o, 0xFA)) {
            o->act[2]++;
            o->timer0 = Enemy_RollWaitFrames(CROW_WAIT_ROW(o));
        }
        break;
    case 2:
        if (o->timer3 != 0) {
            Crow_TakeOffOrChooseNextStepF2(o);
        } else {
            t = o->timer0 - 1;
            o->timer0 = t;
            if (t < 0) {
                if (Enemy_PickTarget(o, 0xFA)) {
                    Crow_TakeOffOrChooseNextStepF2(o);
                } else {
                    o->act[2] = 1;
                }
            }
        }
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    }
}
