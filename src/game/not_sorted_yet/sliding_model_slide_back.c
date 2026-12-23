/* BOTH GAMES | game > not sorted yet > sliding_model_slide_back.c */
/* The sliding model's slide back (File 1): it waits, then slides back along x with a growing speed, and its matrix
   is copied from the room moved by dx. Its speed step is in sliding_model_speed_and_stop.c. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "sliding_model_f1.h"
#include "thing.h"
#include "game.h"
#include "talkcond.h"
#include "vu0.h"
#include "actor_step.h"
#include "job.h"
#include "actor_motion_step.h"
#include "batch_gameplay_step.h"
#include "game_effects_pool_decls.h"
#include "game_player_commands_decls.h"
#include "crow_actions.h"
#include "game_setup.h"
#include "room_model_turn.h"
#include "game_scripts_f2_decls.h"
#include "camera_view_and_small_jobs_decls.h"

void integrate_slider_velocity(void *t);
void Slider_MoveAlongX(SlidingModel *o);

/* Lets the sliding model go on until its wait is over, then sends it back along x with a growing speed (from -1, at
   most -9) for 180 frames.
   File 1 only. */
void Slider_StartBackAlongX(DrawObjFull *o) {
    s16 timer = o->timer0 - 1;

    o->timer0 = timer;
    if (timer < 0) {
        o->act[1]++;
        o->vel[0] = -1.0f;
        o->accel[0] = D_00239E1C;
        o->moveScale = -9.0f;
        o->pushLocal[0] = 0;
        o->timer0 = 0xB4;
    } else {
        integrate_slider_velocity(o);
        Slider_MoveAlongX((SlidingModel *)o);
    }
}

/* Copies the sliding model's matrix from the room, moved along x by dx, and gives dx to the thing linked to it when
   that one is shown.
   File 1 only. */
void Slider_MoveAlongX(SlidingModel *o) {
    flmatCopy(&o->bound->matrix, &D_00470090.partMtx[o->index]);
    o->bound->matrix.m[3][0] += o->dx;
    if (o->bound->link != NULL && o->bound->link->live != 0 && o->bound->link->shown != 0) {
        o->bound->link->x = o->dx;
    }
}
