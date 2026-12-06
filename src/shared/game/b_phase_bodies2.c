/* GAME.BIN: the first phase bodies of the phase dispatchers (second pass) */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern u8 D_0023BF7C;
extern f32 D_006FC1EC[];

void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_00679370(Thing *t, s32 motion, s8 mode);
void func_006CCC10(Thing *t, s32 a, s32 b);
void activate_actor_animation_track_banks(Thing *t);
void func_006BBF30(Thing *t, s32 motion);
u16 func_001ADEF0(s32 n);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(Thing *t, s32 a);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group);

void func_006BB330(Thing *t) {
    t->act[2]++;
}

void func_006BBAC0(Thing *t) {
    t->visible = 0;
    t->unk32 = 0xFF;
}

void func_006CCBE0(Thing *t) {
    t->visible = 0;
    t->unk54A = 5;
    FIELD(t, u8, VER(0xBA5, 0xBBD)) = 1;
    t->unk32 = 0xFF;
    FIELD(t, s32, VER(0xC94, 0xCB0)) |= 9;
}

void func_006CC9E0(Thing *t) {
    if (--t->unkE <= 0) {
        func_006CCC10(t, 2, 0);
    }
}

void func_0066D550(Thing *t) {
    t->act[2]++;
    func_00679370(t, VER(0x73, 0x1B), 0);
    FIELD(t, u8, 0x115) &= 0xFE;
}

void func_00666B20(Thing *t) {
    t->act[2]++;
    func_00678E60(t, VER(0x46, 0x22), 0);
    activate_actor_animation_track_banks(t);
    FIELD(t, u8, VER(0xBA3, 0xBBB)) = 1;
}

void func_00669DD0(Thing *t) {
    t->act[2]++;
    FIELD(t, u8, VER(0xBA3, 0xBBB)) = 1;
    func_00678E60(t, VER(0x33, 0x13), 0);
    activate_actor_animation_track_banks(t);
}

void func_00669710(Thing *t) {
    t->act[2]++;
    func_00678E60(t, VER(0x46, 0x22), 0);
    activate_actor_animation_track_banks(t);
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 0);
}

void func_006665D0(Thing *t) {
    t->act[2]++;
    FIELD(t, f32, VER(0xC40, 0xC5C)) = 3.0f;
    t->unkE = 3;
    func_00678E60(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
}

void func_00669170(Thing *t) {
    t->act[2]++;
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 0, FIELD(t, s8, VER(0xB9D, 0xBB5)));
    func_00678E60(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
}

void func_00669EE0(Thing *t) {
    t->act[2]++;
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 0);
    func_00678E60(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
    FIELD(t, u8, VER(0xC37, 0xC55)) = 0;
}

void func_00674D70(Thing *t) {
    t->act[2]++;
    t->unkE = 0x78 / D_0023BF7C;
    func_00678E60(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

void func_0066C1B0(Thing *t) {
    t->act[2]++;
    FIELD(t, u8, VER(0xBA3, 0xBBB)) = 1;
    func_00678E60(t, VER(0x47, 0x23), 0);
    FIELD(t, u8, VER(0xB1E, 0xB36)) = 0;
    FIELD(t, u8, 0x115) &= 0xFE;
    FIELD(t, s32, VER(0xC94, 0xCB0)) &= ~0x20;
}

void func_006BB1C0(Thing *t) {
    t->act[2]++;
    FIELD(t, s16, 0x10) = 0x1E;
    func_006BBF30(t, func_001ADEF0(1) % 3);
    activate_actor_animation_track_banks(t);
}

void func_006BBAF0(Thing *t) {
    t->unk32 = 0xFF;
    FIELD(t, s32, VER(0xC94, 0xCB0)) |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        func_006BBF30(t, 0);
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    }
}

void func_00697380(Thing *t) {
    t->unk54A = 5;
    FIELD(t, u8, VER(0xBA5, 0xBBD)) = 1;
    t->unk32 = 0xFF;
    FIELD(t, s32, VER(0xC94, 0xCB0)) |= 0x209;
    t->visible = 1;
    FIELD(t, u8, VER(0xBA3, 0xBBB)) = 3;
    FIELD(t, u8, VER(0xCCD, 0xCE5)) = 0xFF;
    FIELD(t, u8, VER(0xCCE, 0xCE6)) = 0xFF;
    FIELD(t, u8, VER(0xCCC, 0xCE4)) = 0xFF;
    FIELD(t, u8, VER(0xCCF, 0xCE7)) = 0xFF;
    t->pos[1] = 400.0f + D_006FC1EC[0];
    t->act[0] = 1;
    t->act[1] = 0xD;
    t->act[2] = 0;
    t->act[3] = 0;
}
