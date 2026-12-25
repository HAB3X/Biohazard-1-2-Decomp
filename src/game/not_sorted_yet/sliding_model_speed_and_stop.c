/* BOTH GAMES | game > not sorted yet > sliding_model_speed_and_stop.c */
/* File 1's sliding room model (a door or a panel that slides along x): one step of its speed, and its stop with a
   sound. The slide back is in sliding_model_slide_back.c.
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

/* One step of a sliding model: moves it by its speed, speeds it up by the acceleration up to the limit, and puts the
   panel's bounds half the distance from the anchor either side. Distances are in game units and speeds in game units
   a frame. The sliding model's steps call it every frame (Slider_StepMove, Slider_StartBackAlongX,
   slide_door_to_stop, advance_positive_x_return_and_snap).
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

/* A sliding model brought to a stop: the first frame sets its speed limit and acceleration to 0, starts a 20-frame
   timer and a sound (with a camera shake and rumble if one was pending). It slides on until it reaches x 2255, the
   timer runs out or its speed is 0, then goes to mode 4 for 45 frames. At 30 frames a second 20 frames is two thirds
   of a second and 45 frames 1.5 seconds; the sound is bank-2 sound 0x7B. It is step 3 of the sliding model's step
   table D_006D5FF0, run every frame.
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
