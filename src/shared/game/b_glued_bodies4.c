/* GAME.BIN: first phase bodies of glued dispatchers (6d descriptor, 6c fade, 6d6de0 init) */

#include "common.h"
#include "ver.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);

typedef struct {
    u8 pad54A[VER(0x54A, 0x546)];
    s16 flags;
    u8 padC94[VER(0x748, 0x768)];
    s32 bits;
    u8 padCCC[VER(0x34, 0x30)];
    u8 fade0;
    u8 fade1;
    u8 fade2;
    u8 fade3;
} FadeView;

void func_006050D0(Thing *t);
void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Thing *t, s32 motion, f32 start);

typedef struct {
    u8 padBA0[VER(0xBA0, 0xBB8)];
    s32 flags;
    u8 padFB5[VER(0x411, 0x415)];
    u8 slot;
    u8 padFB7[0x1];
    u8 armed;
    s8 hold;
    u8 padFCF[0x16];
    s8 state;
    s8 c0;
    s8 c1;
    u8 c2;
    s8 c3;
} CmdView;

typedef struct {
    u8 pad0[0x22];
    u16 flags;
    u8 pad24[0x78 - 0x24];
} CmdRec;

extern CmdRec D_003614F0[];

void func_00696AA0(Thing *t) {
    FadeView *v = (FadeView *)t;
    u8 level;

    v->flags = 4;
    v->bits |= 0x209;
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = 0x14;
        func_006050D0(t);
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x14, 0.0f);
        break;
    case 1:
        if (--t->unkE <= 0) {
            t->act[2]++;
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        if (v->fade0 < 8) {
            v->fade0 = 0;
            t->act[2]++;
            t->visible = 0;
            v->fade0 = 0xFF;
        } else {
            v->fade0 -= 8;
        }
        level = v->fade0;
        v->fade2 = level;
        v->fade1 = level;
        v->fade3 = level;
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 3:
        t->visible = 0;
        break;
    case 5:
        t->act[2] = 3;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x14, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
}

/* Flags the actor's slot record, clears its counters and command bytes, puts it in action 0 and shows it. */
void initialize_actor_6d6de0_command_fields(Thing *t) {
    CmdView *v = (CmdView *)t;
    CmdRec *r = &D_003614F0[v->slot];

    r->flags |= 9;
    v->c3 = 0;
    v->c2 = 0;
    v->c1 = 0;
    v->c0 = 0;
    t->act[0] = 0;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    v->hold = 0;
    v->armed = 0;
    v->state = 1;
    if (!(v->flags & VER(0x80000, 0x8000000))) {
        if (v->armed != 0) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->hold = 0;
        }
        v->armed = 0;
        t->visible = 1;
    }
}
