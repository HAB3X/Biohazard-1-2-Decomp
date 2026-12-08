/* GAME.BIN: setting up a room switch's animation from the zone that works it (both games). */

#include "common.h"
#include "ver.h"
#include "model.h"

/* One of the room's switches (16 of 0x60 bytes in the room's animated textures block). */
typedef struct {
    u8 unk0;
    u8 unk1;   /* 0x01 */
    u8 unk2;
    u8 state;  /* 0x03 */
    u8 unk4;   /* 0x04 */
    u8 unk5;
    u8 model;  /* 0x06: its room model */
    u8 anim;   /* 0x07: its animation */
    u8 step;   /* 0x08: in the animation */
    u8 unk9;   /* 0x09 */
    u8 unkA;   /* 0x0A */
    u8 unkB;
    u8 unkC[0x20 - 0xC];
    Mat44 mtx; /* 0x20 */
} SwitchSlot;

/* The fields of the zone (kind 0 or 2) that works a switch. */
typedef struct {
    u8 unk0[0x30];
    u8 kind; /* 0x30 */
    u8 unk31[0x40 - 0x31];
    s32 id;     /* 0x40 */
    u8 model2;  /* 0x44: (kind 2) */
    u8 unk45[3];
    s32 base2;  /* 0x48: (kind 2) */
    u8 model0;  /* 0x4C: (kind 0) */
    u8 unk4D[0x54 - 0x4D];
    s32 base0;  /* 0x54: (kind 0) */
    u8 type2;   /* 0x58: (kind 2) */
    u8 unk59[0x60 - 0x59];
    u8 type0;   /* 0x60: (kind 0) */
    u8 unk61[0x71 - 0x61];
    u8 dir;     /* 0x71 */
} SwitchZoneView;

extern u8 D_00470090[0x6D40];
extern u8 *D_006ED840[];
extern u8 D_006ED780[][2];
extern u8 D_0023A8F0[];
void *Zone_FindDoor(u8 id);
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 k, Mat44 *m);

/* Starts the animation of switch n for its zone, in state 1, from a base animation plus the zone's direction. */
void start_switch_anim_c(u8 n) {
    SwitchSlot *e;
    SwitchZoneView *z;
    u8 model;
    u8 type;
    u8 base;
    u8 dir;
    u8 *a;

    e = (SwitchSlot *)(D_00470090 + n * 0x60 + VER(0x4730, 0x4F40));
    z = Zone_FindDoor(n);
    if (z == NULL) {
        return;
    }
    switch (z->kind) {
    case 0:
        model = z->model0;
        base = D_0023A8F0[z->base0];
        dir = z->dir;
        type = z->type0;
        break;
    case 2:
        model = z->model2;
        base = D_0023A8F0[z->base2];
        dir = z->dir;
        type = z->type2;
        break;
    }
    switch (type) {
    case 0:
        e->anim = base + (dir * 2 + 0xC);
        break;
    case 1:
        e->anim = 0x18;
        break;
    case 3:
        e->anim = 0x19;
        break;
    }
    bind_model_slot_to_external_pose_and_copy_current_pose(model, &e->mtx);
    e->model = model;
    e->state = 1;
    e->unk4 = 1;
    a = D_006ED840[e->anim];
    e->step = 0;
    e->unkA = a[e->step];
    e->step++;
    e->unk1 = D_006ED780[a[e->step]][0];
    e->unk9 = a[e->step] << 2;
}

/* Starts the animation of switch n for its zone, in state 1, from a base animation plus the zone's direction. */
void start_switch_anim_1d(u8 n) {
    SwitchSlot *e;
    SwitchZoneView *z;
    u8 model;
    u8 type;
    u8 base;
    u8 dir;
    u8 *a;

    e = (SwitchSlot *)(D_00470090 + n * 0x60 + VER(0x4730, 0x4F40));
    z = Zone_FindDoor(n);
    if (z == NULL) {
        return;
    }
    switch (z->kind) {
    case 0:
        model = z->model0;
        base = D_0023A8F0[z->base0];
        dir = z->dir;
        type = z->type0;
        break;
    case 2:
        model = z->model2;
        base = D_0023A8F0[z->base2];
        dir = z->dir;
        type = z->type2;
        break;
    }
    switch (type) {
    case 0:
        e->anim = base + (dir * 2 + 0x1D);
        break;
    case 1:
        e->anim = 0x21;
        break;
    case 3:
        e->anim = 0x22;
        break;
    }
    bind_model_slot_to_external_pose_and_copy_current_pose(model, &e->mtx);
    e->model = model;
    e->state = 1;
    e->unk4 = 1;
    a = D_006ED840[e->anim];
    e->step = 0;
    e->unkA = a[e->step];
    e->step++;
    e->unk1 = D_006ED780[a[e->step]][0];
    e->unk9 = a[e->step] << 2;
}
