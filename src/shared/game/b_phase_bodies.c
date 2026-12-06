/* GAME.BIN: the first-phase bodies and motion starts that the phase dispatchers jump to */

#include "common.h"
#include "ver.h"
#include "thing.h"

void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_00679280(Thing *t, s32 motion, s8 mode, f32 frame);
void activate_actor_animation_track_banks(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, u8 sound, s32 a);

extern u8 D_0071A071[];
extern u8 D_0023BF7C;
extern void (*jtbl_006E5690[])(Thing *t);

void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group);
void func_006BBF30(Thing *t, s32 motion);

void func_006693C0(Thing *t) {
    t->act[2]++;
    func_00678E60(t, VER(0x33, 0x13), 0);
    activate_actor_animation_track_banks(t);
}

void func_00669530(Thing *t) {
    t->act[2]++;
    func_00678E60(t, VER(0xA, 6), 0);
    activate_actor_animation_track_banks(t);
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 0, FIELD(t, s8, VER(0xB9D, 0xBB5)));
}

void func_006BB420(Thing *t) {
    t->act[2]++;
    t->visible = 1;
    t->unk32 = 0xFF;
    func_006BBF30(t, 9);
}

void func_0066BF20(Thing *t) {
    t->act[2]++;
    FIELD(t, u8, 0x115) &= 0xFE;
    func_00678E60(t, VER(0x3C, 0x19), 0);
    FIELD(t, s16, 0x10) = FIELD(t, s16, VER(0xBD8, 0xBF4)) + t->rot[1];
    FIELD(t, s32, VER(0xC94, 0xCB0)) &= ~0x20;
}

void func_0066D3C0(Thing *t) {
    u8 phase = t->act[2];

    t->act[2] = phase + 1;
    t->unkD0 = -12.0f;
    func_00679280(t, VER(0x24, 0x35), 0, 50.0f);
    FIELD(t, u8, 0x115) &= 0xFE;
    attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x53, 1);
}

void func_00666FB0(Thing *t) {
    u8 row;

    t->act[2]++;
    row = FIELD(t, u8, VER(0xB98, 0xBB0));
    t->unkE = (s16)D_0071A071[row * 0x60] * 0x3C / D_0023BF7C;
    func_00678E60(t, t->act[3], 0);
    activate_actor_animation_track_banks(t);
    FIELD(t, s8, VER(0xC37, 0xC55)) = 0;
}

void func_00673C50(Thing *t) {
    t->act[2]++;
    FIELD(t, s8, VER(0xC82, 0xC9E)) = 1;
    func_00678E60(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
    FIELD(t, s8, VER(0xC37, 0xC55)) = 0;
}

void func_00673C30(Thing *t) {
    jtbl_006E5690[t->act[2]](t);
}

void func_0066C2C0(Thing *t) {
    s16 yaw;

    FIELD(t, s16, 0x10) = FIELD(t, s16, VER(0xBD8, 0xBF4)) + t->rot[1];
    yaw = FIELD(t, s16, VER(0xBD8, 0xBF4));
    if (yaw >= 0x5000 || yaw < -0x4FFF) {
        t->act[2]++;
        func_00678E60(t, VER(0x71, 0x40), 0);
    } else {
        t->act[2] += 3;
        func_00678E60(t, VER(0x3D, 0x1C), 0);
    }
    FIELD(t, s8, VER(0xB1E, 0xB36)) = 0;
    FIELD(t, u8, 0x115) &= 0xFE;
    FIELD(t, s8, VER(0xC37, 0xC55)) = 1;
    FIELD(t, s32, VER(0xC94, 0xCB0)) &= ~0x20;
}
