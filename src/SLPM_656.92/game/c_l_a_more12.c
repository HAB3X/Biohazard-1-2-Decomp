#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"

s32 Char_CheckZonesAndIdle(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
extern DrawObjFull D_00476DD0[];
void func_003404F0(f32 *out, f32 *a, f32 *b);
void activate_actor_animation_track_banks(DrawObjFull *o);
typedef struct {
    u8 pad0[0xCBC]; /* File 2: 0x18 later than File 1 */
    f32 savedPos[3];    /* 0xCA4 */
    f32 delta[3];       /* 0xCB0 */
    s16 count;          /* 0xCBC */
    s16 savedYaw;       /* 0xCBE */
    s16 turn;           /* 0xCC0 */
    u8 saved[4];        /* 0xCC2 */
    s16 savedC;         /* 0xCC6 */
    s16 savedE;         /* 0xCC8 */
    u8 flag;            /* 0xCCA */
} ActorLerp;
void switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(DrawObjFull *o, s32 a);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(DrawObjFull *o, s32 id);
f32 func_00341860(f32 x);
s32 func_005CCA80(TalkCond *c, DrawObjFull *me);
s32 func_005CCC30(TalkCond *c, DrawObjFull *me);
void func_005E1D20(DrawObjFull *o);
void func_0062B5F0(DrawObjFull *o);
s32 route_actor_phase2_3_request_release(DrawObjFull *o);
s32 func_00605260(DrawObjFull *o);

s32 func_005CCA80(TalkCond *c, DrawObjFull *me) {
    DrawObjFull *p;
    s32 i;
    s32 found;
    f32 dx;
    f32 dz;
    f32 d;

    p = D_00476DD0;
    found = 0;
    for (i = 0; i < 8; i++, p++) {
        if ((p->active & p->visible) && p != me && me->unk1E2 == p->unk1E2) {
            dx = p->unk38[0] - me->unk38[0];
            dz = p->unk38[2] - me->unk38[2];
            d = func_00341860(dx * dx + dz * dz);
            switch (c->not) {
            case 0:
                if (d <= 800.0f) {
                    found = 1;
                }
                break;
            case 1:
                if (!(d <= 800.0f)) {
                    found = 1;
                }
                break;
            case 2:
                if (d < 800.0f) {
                    found = 1;
                }
                break;
            case 3:
                if (!(d <= 800.0f)) {
                    found = 1;
                }
                break;
            case 4:
                if (d <= 800.0f) {
                    found = 1;
                }
                break;
            case 5:
                if (!(d < 800.0f)) {
                    found = 1;
                }
                break;
            }
        }
    }
    if (c->val == 0) {
        return !found;
    }
    return found != 0;
}

s32 func_005CCC30(TalkCond *c, DrawObjFull *me) {
    DrawObjFull *p;
    s32 i;
    s32 found;
    f32 dx;
    f32 dz;
    f32 d;

    p = D_00476DD0;
    found = 0;
    for (i = 0; i < 8; i++, p++) {
        if ((p->active & p->visible) && p != me && me->unk1E2 == p->unk1E2) {
            dx = p->unk38[0] - me->unk38[0];
            dz = p->unk38[2] - me->unk38[2];
            d = func_00341860(dx * dx + dz * dz);
            switch (c->not) {
            case 0:
                if (d <= 200.0f) {
                    found = 1;
                }
                break;
            case 1:
                if (!(d <= 200.0f)) {
                    found = 1;
                }
                break;
            case 2:
                if (d < 200.0f) {
                    found = 1;
                }
                break;
            case 3:
                if (!(d <= 200.0f)) {
                    found = 1;
                }
                break;
            case 4:
                if (d <= 200.0f) {
                    found = 1;
                }
                break;
            case 5:
                if (!(d < 200.0f)) {
                    found = 1;
                }
                break;
            }
        }
    }
    if (c->val == 0) {
        return !found;
    }
    return found != 0;
}

void func_005E1D20(DrawObjFull *o) {
    ActorLerp *l = (ActorLerp *)o;

    FIELD(o, s16, 0x546) = 5;
    FIELD(o, u8, 0xC9E) = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        l->count = 0x14;
        l->delta[0] /= l->count;
        l->delta[1] /= l->count;
        l->delta[2] /= l->count;
        l->turn /= l->count;
        if (l->flag != 0) {
            switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(o, 4);
            activate_actor_animation_track_banks(o);
        } else {
            switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(o, 3);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        func_003404F0((f32 *)((u8 *)o + 0x38), l->delta, (f32 *)((u8 *)o + 0x38));
        o->unk92 = o->unk92 + l->turn;
        if (--l->count <= 0) {
            *(Vec3 *)o->unk38 = *(Vec3 *)l->savedPos;
            o->unk92 = l->savedYaw;
            o->act[0] = l->saved[0];
            o->act[1] = l->saved[1];
            o->act[2] = l->saved[2];
            o->act[3] = l->saved[3];
            o->unkC = l->savedC;
            o->unkE = l->savedE;
        }
        break;
    }
}

void func_0062B5F0(DrawObjFull *o) {
    ActorLerp *l = (ActorLerp *)o;

    FIELD(o, s16, 0x546) = 5;
    FIELD(o, u8, 0xC9E) = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        l->count = 0x14;
        l->delta[0] /= l->count;
        l->delta[1] /= l->count;
        l->delta[2] /= l->count;
        l->turn /= l->count;
        if (l->flag != 0) {
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 9);
            activate_actor_animation_track_banks(o);
        } else {
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 8);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        func_003404F0((f32 *)((u8 *)o + 0x38), l->delta, (f32 *)((u8 *)o + 0x38));
        o->unk92 = o->unk92 + l->turn;
        if (--l->count <= 0) {
            *(Vec3 *)o->unk38 = *(Vec3 *)l->savedPos;
            o->unk92 = l->savedYaw;
            o->act[0] = l->saved[0];
            o->act[1] = l->saved[1];
            o->act[2] = l->saved[2];
            o->act[3] = l->saved[3];
            o->unkC = l->savedC;
            o->unkE = l->savedE;
        }
        break;
    }
}

/* Lets the actor leave a held action when the control is released: moves it on, or sends its state to the others. */
s32 route_actor_phase2_3_request_release(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    switch (o->act[2]) {
    case 2:
        f = o->ctrl.cur;
        if (!(f & 0x10) || !(f & 0x440)) {
            o->act[2] = 5;
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    case 3:
        f = o->ctrl.cur;
        if (!(f & 0x10) || !(f & 0x440)) {
            o->act[0] = 2;
            o->act[1] = 0xF;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
    return 0;
}

/* Lets the actor leave a held action when the control is released: moves it on, or sends its state to the others. */
s32 func_00605260(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    switch (o->act[2]) {
    case 2:
        f = o->ctrl.cur;
        if (!(f & 0x20) || !(f & 0x440)) {
            o->act[2] = 5;
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    case 3:
        f = o->ctrl.cur;
        if (!(f & 0x20) || !(f & 0x440)) {
            o->act[0] = 2;
            o->act[1] = 0x13;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
    return 0;
}
