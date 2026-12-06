/* GAME.BIN (File 1 only): phase ticks that end by turning the actor half a turn */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad115[0x115];
    u8 bits;
    u8 padC36[0xB20];
    s8 event;
} FlipView;

extern u8 D_0023BF7C;

s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend);

void func_006BFD40(Thing *t) {
    FlipView *v = (FlipView *)t;

    v->bits |= 1;
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        func_006C4300(t, 7, 0, 0.0f, 10.0f);
        v->event = 0x3C;
        break;
    case 0:
        t->act[2] = 1;
        func_006C4300(t, 7, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = 2 / D_0023BF7C;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--FIELD(t, s16, 0xC) <= 0) {
            t->act[0] = 5;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            t->rot[1] ^= -0x8000;
        }
        break;
    }
}

void func_006D0C00(Thing *t) {
    FlipView *v = (FlipView *)t;

    v->bits |= 1;
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        func_006D36F0(t, 0xA, 0, 0.0f, 10.0f);
        v->event = 0x3C;
        break;
    case 0:
        t->act[2] = 1;
        func_006D36F0(t, 0xA, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = 2 / D_0023BF7C;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--FIELD(t, s16, 0xC) <= 0) {
            t->act[0] = 5;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            t->rot[1] ^= -0x8000;
        }
        break;
    }
}
