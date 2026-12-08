/* GAME.BIN (File 1 only): an actor step of the 0x6D1000 group. */

#include "common.h"
#include "thing.h"
#include "object.h"

typedef struct {
    u8 pad0[0xC];
    s16 wait; /* 0x0C */
    u8 padE[0x115 - 0xE];
    u8 unk115; /* 0x115 */
    u8 pad116[0x11C - 0x116];
    DrawObjFull *held; /* 0x11C */
} HitView;

extern DrawObjFull *D_0023C024;
extern s16 D_00709540[16];
void dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(Thing *t, u8 kind);
void Player_CountHit(DrawObjFull *o);
void flmatInit33(f32 *m);
void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void EvFlag_PutAsOurs(s32 id, s32 on);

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

/* Plays the strike motion of a hit actor (turning it around when the blow lands past frame 40), then the follow-up
   motion, counts down 90 frames and sets event flag 0x99 for the first kind of actor. */
void func_006D3510(Thing *t) {
    HitView *v = (HitView *)t;

    t->unk32 = 0xFF;
    v->unk115 |= 1;
    t->unkC94 |= 0x201;
    D_0023C024 = v->held;
    switch (t->act[2]) {
    case 0:
        dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(t, t->kind);
        Player_CountHit(D_0023C024);
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->unkC36 = 0x46;
        }
        t->act[2] = 1;
        if (D_00709540[0] == (u16)t->layers[0].frame) {
            if (!(t->layers[0].unk0 < 40.0f)) {
                t->rot[1] += -0x8000;
                flmatInit33((f32 *)(*(s32 *)((u8 *)t->model + 0x824) + 0x40));
            }
        }
        func_006D36F0(t, 0x16, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0) {
            t->act[2]++;
            v->wait = 0x5A / D_0023BF7C;
            func_006D36F0(t, 0x1C, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--v->wait <= 0) {
            t->act[2]++;
            if (t->unk4 == 0) {
                EvFlag_PutAsOurs(0x99, 1);
                return;
            }
        }
        break;
    default:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}
