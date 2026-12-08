// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* GAME.BIN (File 1 only): the item message window: the pickup confirmation step and the 3D model slot set-up. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "model.h"
#include "uiscreen.h"

typedef struct {
    s8 unk0;
    s8 unk1;
    s8 unk2;
    u8 pad3;
    s8 mode;
    u8 pad5[0x18 - 5];
    s32 unk18;
    u8 pad1C[0x30 - 0x1C];
    s8 on[6];
    u16 id;
    u8 pad38[0x40 - 0x38];
    Mat44 bone[6];
    Mat44 base;
    f32 unk200;
    f32 unk204;
    f32 unk208;
    u8 pad20C[0x21C - 0x20C];
    s16 unk21C;
    s16 unk21E;
    s16 unk220;
    u8 pad222[0x22C - 0x222];
    f32 unk22C;
    f32 unk230;
    f32 unk234;
    s16 unk238;
    u8 pad23A[0x23C - 0x23A];
    s32 unk23C;
    u8 pad240[2];
    s16 root;
} ModelSlotObj;

typedef struct {
    u8 pad0[2];
    u16 id;
} ItemRef;

typedef struct {
    u8 pad0[6];
    u16 unk6;
} UiHead;

extern RoomObjModel D_0039A3D0;
extern f32 D_00239D30;
extern f32 D_00239D3C;

f32 get_content_property_zero_scaled_by_one_hundred_candidate(u16 id);
u16 get_content_property_unsigned_half_two_candidate(u16 id);
u16 get_content_property_unsigned_half_four_candidate(u16 id);
f32 get_content_property_signed_half_six_scaled_candidate(u16 id);
void flmatInit(f32 *m);
s16 func_00342450(s16 id);
void scale_all_matrix_components_in_place(f32 s, f32 *m);
void Mtx_RotateXZY(f32 *mtx, f32 x, f32 y, f32 z);
void flmatRotY33(Mat44 *m, f32 a);
void flmatMul33_2(f32 *a, const f32 *b);

/* Sets up the model slot that shows an item: its bone matrices, scale, tilt and turn from the item's properties. */
void func_006B6CA0(ModelSlotObj *o, ItemRef *item, s8 mode) {
    Mat44 m;
    u16 id;
    s32 rx;
    s32 rz;
    f32 scale;
    f32 yoff;
    s16 i;

    id = item->id;
    scale = get_content_property_zero_scaled_by_one_hundred_candidate(id);
    rx = get_content_property_unsigned_half_two_candidate(id) & 0xFFFF;
    rz = get_content_property_unsigned_half_four_candidate(id) & 0xFFFF;
    yoff = get_content_property_signed_half_six_scaled_candidate(id);
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk2 = 8;
    o->id = id;
    o->mode = mode;
    o->unk18 = 0;
    o->unk238 = 0xFF;
    flmatInit((f32 *)&o->base);
    o->root = func_00342450(id);
    o->unk23C = 0;
    for (i = 0; i < D_0039A3D0.count[o->root]; i++) {
        o->on[i] = 1;
        o->bone[i] = D_0039A3D0.world[o->root][i];
    }
    scale_all_matrix_components_in_place(scale, (f32 *)&o->base);
    Mtx_RotateXZY((f32 *)&o->base, (D_00239D30 * (f32)(s32)(u16)rx) / 65536.0f, 0.0f, (D_00239D30 * (f32)(s32)(u16)rz) / 65536.0f);
    flmatInit((f32 *)&m);
    flmatRotY33(&m, (D_00239D30 * (f32)(s32)((UiHead *)D_0023BFBC)->unk6) / 65536.0f);
    flmatMul33_2((f32 *)&o->base, (f32 *)&m);
    o->unk200 = D_00239D3C;
    o->unk204 = -27.0f + yoff;
    o->unk208 = -100.0f;
    o->unk220 = 0;
    o->unk21E = 0;
    o->unk21C = 0;
    o->unk234 = 1.0f;
    o->unk230 = 1.0f;
    o->unk22C = 1.0f;
}

extern u8 D_0048C014[];
extern u8 D_0048C015[];
extern u8 D_00389740[];
extern u16 D_00723EA0[];

void func_005C3950(DrawObjFull *o, s32 a);
void DemoCameraRequest(s32 id, s32 bank);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, s32 a, u8 b);
void route_selected_resource_pickup_or_replacement_through_capacity_and_transfer_helpers_candidate(DrawObjFull *o, u8 item);

/* Runs the item pickup prompt: mode 0 waits for the confirm button and reports whether it was pressed, mode 1 takes
   the chosen extra item through the pickup route and clears the pending state. */
s32 func_006AFA90(DrawObjFull *o, s32 mode) {
    s32 item;
    u8 picked;
    s32 flags;

    switch (mode) {
    case 0:
        func_005C3950(o, 0);
        if (D_0048C014[0] < 2) {
            flags = o->ctrl.pressed;
            if (!(flags & 0x20)) {
                if (flags & 0x10) {
                    clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->unkC7A);
                    return 1;
                }
                return 0;
            }
        }
        if (D_00723EA0[0] & 0x10) {
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->unkC7A);
            return 1;
        }
        break;
    case 1:
        if (D_0048C015[0] == 1) {
            DemoCameraRequest(5, 0);
        } else {
            DemoCameraRequest(8, 0);
        }
        picked = o->unkC84[D_00389740[0]];
        item = picked;
        route_selected_resource_pickup_or_replacement_through_capacity_and_transfer_helpers_candidate(o, picked);
        if (item != 0 && item == o->unkC84[D_00389740[0]]) {
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, item);
        }
        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->unkC7A);
        D_0048C014[0] = 0;
        return 1;
    }
    return 0;
}
