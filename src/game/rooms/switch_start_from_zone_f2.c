// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > switch_start_from_zone_f2.c */
/* How a switch of File 2 starts to move. */

#include "common.h"
#include "switch_start_from_zone_f2.h"

/* Starts the switch of a zone: which way it moves, by its kind and its side, and which model.
   File 2 only. */
void Switch_StartFromZone(u8 n) {
    RoomSwitch *e;
    SwitchStartZone *z;
    u8 model;
    u8 base;
    u8 *a;
    u8 type;
    u8 dir;

    if (!(gWorldState.rooms[gOptions.room][2] & (1 << (u32)n))) {
        return;
    }
    e = ((RoomSwitch *)(D_00470090 + n * 0x60 + VER(0x4730, 0x4F40)));
    z = Zone_FindDoor(n);
    if (z == NULL) {
        return;
    }
    switch (z->kind) {
    case 0:
        model = z->model0;
        type = z->type0;
        dir = z->dir;
        base = D_0023A8F0[z->base0];
        break;
    case 2:
        model = z->model2;
        type = z->type2;
        dir = z->dir;
        base = D_0023A8F0[z->base2];
        break;
    }
    switch (type) {
    case 0:
        e->anim = base + (dir * 2 + 0x12);
        break;
    case 1:
        e->anim = 0x1A;
        break;
    case 2:
        e->anim = 0x11;
        break;
    case 3:
        e->anim = 0x1B;
        break;
    default:
        return;
    }
    bind_model_slot_to_pose(model, &e->mtx);
    e->model = model;
    e->state = 2;
    e->runStep = 0;
    a = D_006ED840[e->anim];
    e->step = 0;
    e->moveKind = a[e->step];
    e->step++;
    e->part = D_006ED780[a[e->step]][0];
    e->curve = a[e->step] << 2;
    set_door_slot_pose_from_first_key(e, a);
}
