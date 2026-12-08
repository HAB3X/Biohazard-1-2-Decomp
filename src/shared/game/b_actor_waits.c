/* GAME.BIN: partner waits, paired exit offsets, the 6ed9c0 dispatcher and the 6ffca0 saved pose tick */

#include "common.h"
#include "ver.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_006BBF30(Thing *t, s32 motion);

typedef struct {
    u8 pad54A[VER(0x54A, 0x546)];
    u16 flags;
    u8 padBA3[VER(0x657, 0x673)];
    u8 mode;
    u8 padBA5[0x1];
    u8 hold;
    u8 padC29[VER(0x83, 0x88)];
    u8 savedMode;
    u8 padC36[VER(0xC, 0xD)];
    s8 event;
    u8 padC82[VER(0x4B, 0x49)];
    s8 clear;
    u8 padC94[0x11];
    s32 bits;
} PoseView;

typedef struct {
    s16 v[4];
} Rot4;

extern void (*D_00708460[])(Thing *);

void Thing_UpdateTargetRelation(Thing *t, void *target);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 n);

/* Starts the actor's motion by its link state and moves it on when its animation and wait end. */
void tick_actor_6edec0_interaction_repeat(Thing *t) {
    Thing *other = t->target;
    u8 link = t->unkB1E;

    if (link == 5) {
        t->act[2] = 5;
        if (t->unkC39 != 0) {
            func_006BBF30(t, 5);
        } else {
            func_006BBF30(t, 8);
        }
        t->unk32 = 0xFF;
        return;
    }
    if (link == 4 || link == 6) {
        t->act[2] = 5;
        if (t->unkC39 != 0) {
            func_006BBF30(t, 5);
        } else {
            func_006BBF30(t, 8);
        }
        t->unk32 = 0xFF;
        return;
    }
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        if (--t->unkE <= 0) {
            t->act[2] = 5;
            FIELD(other, s8, VER(0xB1E, 0xB36)) = 0x63;
        }
    }
}

/* Saves the actor's previous pose, updates its target relation and runs the handler for its action. */
void tick_actor_6ffca0_saved_pose_primary(Thing *t) {
    PoseView *v = (PoseView *)t;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    v->flags = 0x10;
    v->clear = 0;
    v->event = 0;
    Thing_UpdateTargetRelation(t, t->target);
    v->savedMode = v->mode;
    D_00708460[t->act[0]](t);
    v->bits |= 0x20B;
    v->flags |= 0x25;
    v->hold = 1;
    t->unk32 = 0xFF;
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, v->event);
}
