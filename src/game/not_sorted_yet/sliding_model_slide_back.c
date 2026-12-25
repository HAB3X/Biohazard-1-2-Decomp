/* BOTH GAMES | game > not sorted yet > sliding_model_slide_back.c */
/* File 1's sliding room model sliding back: it waits, then slides back along x faster and faster, and its matrix is
   the room's moved by dx. Its speed step is in sliding_model_speed_and_stop.c.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "sliding_model.h"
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
   most -9) for 180 frames. 180 frames is 6 seconds at 30 a second; speeds are in game units a frame. It is step 1 of
   the sliding model's step table D_006D5FF0, run every frame.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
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
   that one is shown. The sliding model's steps call it every frame (Slider_StartBackAlongX, Slider_StepMove,
   slide_door_to_stop and advance_positive_x_return_and_snap).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Slider_MoveAlongX(SlidingModel *o) {
    flmatCopy(&o->bound->matrix, &D_00470090.partMtx[o->index]);
    o->bound->matrix.m[3][0] += o->dx;
    if (o->bound->link != NULL && o->bound->link->live != 0 && o->bound->link->shown != 0) {
        o->bound->link->x = o->dx;
    }
}
