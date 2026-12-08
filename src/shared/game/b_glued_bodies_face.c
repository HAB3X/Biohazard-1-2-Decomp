/* GAME.BIN: first phase bodies that face the target (half turn) or hold the contact */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad1F1[0x1F1];
    s8 flags;
    u8 padB1F[VER(0x92D, 0x945)];
    u8 variant;
    u8 padC36[VER(0x116, 0x11C)];
    s8 event;
    u8 padC94[VER(0x5D, 0x5B)];
    s32 bits;
} FaceView;

extern s16 D_00707EBE[];
extern s16 D_00709540[];
extern u8 D_0023B2E8[8];
extern u8 D_0023B2D8[8];
extern u8 D_0023B2E0[8];
extern u8 D_0023B3C8[8];
extern u8 D_0023B3C0[8];

void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006D3980(Thing *t);
s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(Thing *t, u8 kind);
void flmatInit33(f32 *m);
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006C4410(Thing *t);

/* Starts a motion chosen from the actor's variant (turning it around for one motion), then ticks it and runs its
   next step. */
void func_006C3C20(Thing *t) {
    FaceView *v = (FaceView *)t;

    switch (t->act[2]) {
    case 0:
        dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(t, t->kind);
    case 0xFF:
        if (D_00707EBE[0] == FIELD(t, u16, 0x1F2) && !(t->layers[0].unk0 < 40.0f)) {
            t->rot[1] += (s16)0x8000;
            flmatInit33((f32 *)(FIELD(FIELD(t, u8 *, 0x34), s32, 0x824) + 0x40));
            func_006C4300(t, D_0023B2E8[v->variant], 0, 0.0f, 10.0f);
        } else {
            func_006C4300(t, D_0023B2D8[v->variant], 0, 0.0f, 10.0f);
        }
        if (t->act[2] == 0xFF) {
            v->event = 0x3E;
        }
        t->act[2] = 1;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (v->flags & 0x40) {
            if (v->bits & 0x20) {
                v->event = 0x58;
            }
            func_006C4410(t);
        }
        break;
    }
}

/* Starts a motion chosen from the actor's variant (turning it around for one motion), then ticks it and runs its
   next step. */
void tick_actor_6f18a0_alternate_directional(Thing *t) {
    FaceView *v = (FaceView *)t;

    switch (t->act[2]) {
    case 0:
        dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(t, t->kind);
    case 0xFF:
        if (D_00707EBE[0] == FIELD(t, u16, 0x1F2) && !(t->layers[0].unk0 < 40.0f)) {
            t->rot[1] += (s16)0x8000;
            flmatInit33((f32 *)(FIELD(FIELD(t, u8 *, 0x34), s32, 0x824) + 0x40));
            func_006C4300(t, D_0023B2E8[v->variant], 0, 0.0f, 10.0f);
        } else {
            func_006C4300(t, D_0023B2E0[v->variant], 0, 0.0f, 10.0f);
        }
        if (t->act[2] == 0xFF) {
            v->event = 0x3E;
        }
        t->act[2] = 1;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (v->flags & 0x40) {
            if (v->bits & 0x20) {
                v->event = 0x58;
            }
            func_006C4410(t);
        }
        break;
    }
}

/* Starts a motion chosen from the actor's variant (turning it around for one motion), then ticks it and runs its
   next step. */
void func_006D3370(Thing *t) {
    FaceView *v = (FaceView *)t;

    switch (t->act[2]) {
    case 0:
        dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(t, t->kind);
    case 0xFF:
        if (D_00709540[0] == FIELD(t, u16, 0x1F2) && !(t->layers[0].unk0 < 40.0f)) {
            t->rot[1] += (s16)0x8000;
            flmatInit33((f32 *)(FIELD(FIELD(t, u8 *, 0x34), s32, 0x824) + 0x40));
            func_006D36F0(t, D_0023B3C8[v->variant & 7], 0, 0.0f, 10.0f);
            break;
        }
        func_006D36F0(t, D_0023B3C0[v->variant & 7], 0, 0.0f, 20.0f);
        if (t->act[2] == 0xFF) {
            v->event = 0x3E;
        }
        t->act[2] = 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0) {
            if (v->bits & 0x20) {
                v->event = 0x58;
            }
            func_006D3980(t);
        }
        break;
    }
}
