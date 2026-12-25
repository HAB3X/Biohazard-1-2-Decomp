/* BOTH GAMES | game > not sorted yet > sliding_model_speed_and_stop.c */
/* File 1's sliding room object (a wall, shelf or door the room moves along its x direction): one step of its speed, and
   its stop with a sound. The slide back is in sliding_model_slide_back.c.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "room.h"
#include "savedtarget.h"
#include "vu0.h"
#include "actor_step.h"
#include "batch_gameplay_step.h"
#include "effect_pool.h"
#include "giant_moth.h"
#include "cam_height_step.h"
#include "engine_maths_decls.h"
#include "game_effects_decls.h"
#include "game_effects_pool_decls.h"
#include "shared_decls.h"
#include "enemy_splash.h"
#include "partner_ai.h"
#include "push_zone.h"
#include "avatar_scene_f1_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "floor_effects_and_bone_points_decls.h"

/* The parts of a sliding model's panel that follow it. */
typedef struct {
    u8 pad0[0x4C];
    f32 left;
    u8 pad50[8];
    f32 right;
} SliderPanel;
/* A model that slides along x (a door-like thing): its position, speed, acceleration, speed limit, and the offsets
   it keeps from an anchor. */
typedef struct {
    u8 pad0[9];
    s8 mode;
    u8 phase;
    u8 padB;
    s16 timer;
    u8 padE[0x38 - 0xE];
    f32 x;
    u8 pad3C[0xC0 - 0x3C];
    f32 speed;
    u8 padC4[8];
    f32 accel;
    u8 padD0[8];
    f32 offset;
    u8 padDC[0xF0 - 0xDC];
    f32 speedLimit;
    u8 padF4[0x508 - 0xF4];
    f32 anchorX;
    u8 pad50C[0xC37 - 0x50C];
    u8 shake;
    u8 padC38[0xC40 - 0xC38];
    SliderPanel *panel;
} Slider;
extern f32 D_006D5F38[];
void Slider_MoveAlongX(void *o);

/* One frame of a sliding room object's movement: it moves by its speed, and its speed grows by its acceleration up to
   its limit (game units a frame). It then works out how far it is from its starting place (its "anchor") and moves both
   edges of the area that goes with it (left from 50, right from 500 game units, D_006D5F38) by half that distance, both
   the same way. The sliding object's steps call it every frame (Slider_StepMove, Slider_StartBackAlongX,
   slide_door_to_stop, advance_positive_x_return_and_snap).
   File 2 does not use it, so its build leaves it out.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void integrate_slider_velocity(Slider *s) {
    s->x += s->speed;
    s->speed += s->accel;
    if (s->accel < 0.0f) {
        if (s->speed < s->speedLimit) {
            s->speed = s->speedLimit;
        }
    } else if (s->speed > s->speedLimit) {
        s->speed = s->speedLimit;
    }
    s->offset = s->x - s->anchorX;
    s->panel->left = 50.0f + -s->offset / 2.0f;
    s->panel->right = D_006D5F38[0] - s->offset / 2.0f;
}

/* Step 3 of a sliding room object (the list D_006D5FF0, run every frame): it slides to a stop with a sound. On the
   first frame it takes away its acceleration and speed limit, starts a 20-frame wait (two thirds of a second) and plays
   sound 0x7B of sound table 2 there, with a camera shake and pad rumble when one was asked for. It slides on until it
   reaches x = 2255 game units in the room (its end), the wait runs out or it has stopped; then it goes to step 4 (a
   pause, then the way back) with a 45-frame wait (1.5 seconds).
   File 2 does not use it, so its build leaves it out.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void slide_door_to_stop(Slider *s) {
    s16 left;

    if (s->phase == 0) {
        s->phase = 1;
        s->speedLimit = 0;
        s->accel = 0;
        s->timer = 20;
        request_bank2_sound_remapped(&s->x, 0x7B);
        if (s->shake != 0) {
            Camera_AskForKind5View(0, 0, 10, 5.0f);
            start_pad0_vibration(1);
            s->shake = 0;
        }
    }
    integrate_slider_velocity(s);
    Slider_MoveAlongX(s);
    if (s->x <= (f32)0x8CF) {
        s->x = (f32)0x8CF;
        s->timer = -1;
    }
    left = s->timer - 1;
    s->timer = left;
    if (left < 0 || s->speed == s->speedLimit) {
        s->mode = 4;
        s->phase = 0;
        s->timer = 0x2D;
    }
}
