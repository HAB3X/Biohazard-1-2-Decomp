#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "gamedecl.h"

extern void (*jtbl_0074E600[])(Thing *t);
void activate_actor_animation_track_banks(Thing *t);
void Char_SaveStart(DrawObjFull *o);
typedef struct {
    u8 pad0[0x92];
    s16 yaw;
    u8 pad94[0xBE6 - 0x94];
    s16 savedYaw;
    u8 padBE8[0xF90 - 0xBE8];
    u32 ctrl;
} YawView;
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void dispatch_actor_snapshot_terminal_auxiliary_event_by_class_candidate(Thing *t);
void initialize_actor_zero_health_flags_motion2050_and_publish_selector_one_candidate(DrawObjFull *o);
s32 turn_actor_yaw_from_f80_and_snap_to_saved_yaw(YawView *o);

void dispatch_actor_snapshot_terminal_auxiliary_event_by_class_candidate(Thing *t) {
    jtbl_0074E600[t->kind](t);
}

void initialize_actor_zero_health_flags_motion2050_and_publish_selector_one_candidate(DrawObjFull *o) {
    o->unkBA0 &= ~0x68;
    o->unkBA0 |= 8;
    o->unkB9C = 3;
    o->unkB9B = 3;
    o->unk544 = 0;
    o->unk54F = 0;
    o->unk548 &= ~1;
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 1;
    o->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
    activate_actor_animation_track_banks((Thing *)o);
    serialize_actor_state_message_candidate(o, 1);
}

s32 turn_actor_yaw_from_f80_and_snap_to_saved_yaw(YawView *o) {
    if (o->ctrl & 8) {
        o->yaw -= 0x800;
    }
    if (o->ctrl & 4) {
        o->yaw += 0x800;
    }
    if (flAbs((f32)(o->savedYaw - o->yaw)) < 2048.0f) {
        o->yaw = o->savedYaw;
    }
    return 0;
}
