#include "common.h"
#include "thing.h"
#include "object.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(Thing *t, s16 turn, s16 step);
void func_005D9DB0(Thing *t, s32 motion, f32 start);
void func_005D9860(Thing *t, s32 a, s32 b);
void func_00659EA0(Thing *t, s32 motion, f32 start);
void func_006590A0(Thing *t, s32 a, s32 b);
void func_00615DB0(Thing *t, f32 x, f32 *pos, void *table);
extern u8 D_0071CD50[];
extern u8 D_007267C8[];

void func_005D6720(Thing *t);
void f2_func_00657550(Thing *t);
void func_005D67B0(Thing *t);
void func_00657120(Thing *t);
void func_005E7820(Thing *t);
void func_00682B30(Thing *t);

void func_005D6720(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005D9DB0(t, 0xF, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_005D9860(t, 1, 5);
        }
        break;
    }
}

void func_00657120(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00659EA0(t, 0xE, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_006590A0(t, 4, 0);
        }
        break;
    }
}

void func_005E7820(Thing *t) {
    FIELD(t, s16, 0x546) = 4;
    FIELD(t, u8, 0xC9E) = 1;
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, FIELD(t, s32, 0xAC8) - FIELD(t, s16, 0x92), 0x800)) {
        t->act[2]++;
    }
    func_00615DB0(t, 5.0f, (f32 *)((u8 *)t + 0xABC), D_0071CD50);
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

void func_00682B30(Thing *t) {
    FIELD(t, s16, 0x546) = 4;
    FIELD(t, u8, 0xC9E) = 1;
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, FIELD(t, s32, 0xAC8) - FIELD(t, s16, 0x92), 0x800)) {
        t->act[2]++;
    }
    func_00615DB0(t, 5.0f, (f32 *)((u8 *)t + 0xD60), D_007267C8);
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

s32 Npc_GetLifeState(void *n);
void EvFlag_PutAsOurs(s32 id, s32 on);
s32 tick_actor_related_record_retry_sequence_candidate(u8 *a, u8 *b);
void publish_zero_actor_transition_payload_candidate(u8 slot);
s32 pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(u8 *t, s32 a);
void func_006F8410(Thing *t);
void func_00713080(Thing *t);
void func_006F8380(Thing *t);
void func_00712FF0(Thing *t);

void func_006F8380(Thing *t) {
    s32 life = Npc_GetLifeState(t);

    if (life == 0) {
        func_006F8410(t);
        tick_actor_related_record_retry_sequence_candidate((u8 *)t, (u8 *)t + 0x10C0);
    } else {
        if (life == 1) {
            FIELD(t, u8, 0xFEB) = 3;
        } else {
            EvFlag_PutAsOurs(0x50, 1);
            FIELD(t, u8, 0xFEB) = 4;
            FIELD(t, s16, 0x540) = 0;
            publish_zero_actor_transition_payload_candidate(FIELD(t, u8, 0xFD1));
        }
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate((u8 *)t, 0);
    }
}

void func_00712FF0(Thing *t) {
    s32 life = Npc_GetLifeState(t);

    if (life == 0) {
        func_00713080(t);
        tick_actor_related_record_retry_sequence_candidate((u8 *)t, (u8 *)t + 0x10C0);
    } else {
        if (life == 1) {
            FIELD(t, u8, 0xFEB) = 3;
        } else {
            EvFlag_PutAsOurs(0x50, 1);
            FIELD(t, u8, 0xFEB) = 4;
            FIELD(t, s16, 0x540) = 0;
            publish_zero_actor_transition_payload_candidate(FIELD(t, u8, 0xFD1));
        }
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate((u8 *)t, 0);
    }
}

void activate_actor_animation_track_banks(Thing *t);
void func_006D3980(Thing *t);
void func_0058D9D0(Thing *t, s32 motion, f32 start);
void func_0058D2D0(Thing *t);
void func_006DA580(Thing *t);
void func_0058BCD0(Thing *t);
void func_006FE7E0(Thing *t);
void func_00654FD0(Thing *t);
void func_00701FE0(Thing *t);
void func_00658C20(Thing *t);

void func_006DA580(Thing *t) {
    FIELD(t, s16, 0x546) = 0xB;
    t->unk32 = 0xFF;
    FIELD(t, u8, 0xBBD) = 1;
    switch (t->act[2]) {
    case 0:
        if (--t->unkE <= 0) {
            t->act[2]++;
            FIELD(t, u8, 0xB) = 0;
            FIELD(t, u8, 0xC48) = 0;
            func_006D3980(t);
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

void func_0058BCD0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0058D9D0(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->unkE <= 0) {
            func_0058D2D0(t);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

void func_006FE7E0(Thing *t) {
    FIELD(t, s16, 0x546) = 0xB;
    t->unk32 = 0xFF;
    FIELD(t, u8, 0xBBD) = 1;
    switch (t->act[2]) {
    case 0:
        if (--t->unkE <= 0) {
            t->act[2]++;
            FIELD(t, u8, 0xB) = 0;
            FIELD(t, u8, 0xC48) = 0;
            func_00701FE0(t);
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

void func_00654FD0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00659EA0(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->unkE <= 0) {
            func_00658C20(t);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

void f2_func_00657550(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00659EA0(t, 0xE, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_006590A0(t, 4, 0);
        }
        break;
    }
}

void func_005D67B0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005D9DB0(t, 0x10, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_005D9860(t, 1, 5);
        }
        break;
    }
}
