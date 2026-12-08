/* GAME.BIN (File 1 only): an actor step of the 0x6D1000 group. */

#include "common.h"
#include "thing.h"

extern s8 D_0023C030;

void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006D3980(Thing *t);
s32 func_006D0840(Thing *t);
s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

/* Plays the actor's current motion, then waits out its timer and the end of the animation before handing over. */
void func_006D11C0(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        func_006D36F0(t, t->act[1], 0, 0.0f, 20.0f);
        t->unkC36 = 0x3D;
        break;
    case 0:
        t->act[2] = 1;
        func_006D36F0(t, t->act[1], 0, 0.0f, 20.0f);
        break;
    case 1:
        D_0023C030 = tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            if (D_0023C030 != 0) {
                func_006D3980(t);
            } else {
                t->act[2]++;
            }
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0 && func_006D0840(t) == 0) {
            func_006D3980(t);
        }
        break;
    }
}

typedef struct {
    u8 pad0[0xD50];
    s16 timer; /* 0xD50 */
} V6C0A30;

extern s8 D_0023BFFC;
extern u8 D_0023BF7C;
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006C4410(Thing *t);
s32 func_006C0BE0(Thing *t);
s32 func_006C4EE0(Thing *t);

/* Plays the actor's current motion, waits out its timer and the end of the animation, then branches on the result of
   func_006C0BE0: starts the follow-up action 8, arms the 0xD50 timer, or hands over. */
void func_006C0A30(Thing *t) {
    V6C0A30 *v = (V6C0A30 *)t;

    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        func_006C4300(t, t->act[1], 0, 0.0f, 20.0f);
        t->unkC36 = 0x3D;
        break;
    case 0:
        t->act[2] = 1;
        func_006C4300(t, t->act[1], 0, 0.0f, 20.0f);
        break;
    case 1:
        D_0023BFFC = tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            if (D_0023BFFC != 0) {
                func_006C4410(t);
            } else {
                t->act[2]++;
            }
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0) {
            switch (func_006C0BE0(t) & 0xFF) {
            case 1:
                t->act[0] = 8;
                t->act[1] = 0;
                t->act[2] = 0xFF;
                t->act[3] = 0;
                break;
            case 2:
            case 3:
                v->timer = 0x12C / D_0023BF7C;
                if (func_006C4EE0(t) != 0) {
                    t->act[0] = 1;
                    t->act[1] = 4;
                    t->act[2] = 0xFF;
                    t->act[3] = 0;
                }
                break;
            default:
                func_006C4410(t);
                break;
            }
        }
        break;
    }
}
