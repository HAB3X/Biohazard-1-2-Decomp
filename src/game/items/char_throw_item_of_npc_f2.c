// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > items > char_throw_item_of_npc_f2.c */
/* How File 2 throws item 0x198. */

#include "common.h"
#include "char_throw_item_of_npc_f2.h"
#include "enums/item_id.h"

/* Takes one of item 0x198 from the character and lets it fly, as Char_ThrowHeldItem does with the held one.
   File 2 only. */
s32 Char_ThrowItem198(Item198Thrower *o, s32 how) {
    Item198Turn turn;
    Vec3 v = o->speed;
    u8 item;

    item = Char_FindItemSlot(o, ITEM_WRENCH);
    if (item == 0) {
        return 0;
    }
    if (o->type != 1) {
        switch ((u8)how) {
        case 0:
            if (o->kind != D_4912BD[0]) {
                return -1;
            }
            break;
        case 1:
            if (o->kind == D_4912BD[0]) {
                return -1;
            }
            break;
        }
    }
    if (gRoomItems[item].v == 0 || gRoomItemCount[item].v <= 0) {
        Char_TakeOutItem(o, item);
        Char_TidyItems(o);
        return 0;
    }
    if ((u8)how == 1 && o->room != D_00476FB2[D_4912BD[0]].v) {
        switch ((s8)Item_UseOne(item, o)) {
        case 0:
        case 1:
        case 3:
            break;
        case 2:
            Char_TakeOutItem(o, item);
            Char_TidyItems(o);
            break;
        }
        return 1;
    }
    ItemSlot_RemakeHandModel(item);
    if (o->shown != 0) {
        func_00636CB0(o, item, 0xF);
    }
    if (D_003967EC[item].v != NULL) {
        D_003967EC[item].v->y += 10.0f;
    }
    if (flAbs(o->aim) <= 0xAAB) {
        o->height = 1;
    } else if (o->aim > 0) {
        o->height = 0;
    } else {
        o->height = 2;
    }
    turn = D_007282C0[D_00726F99[ItemSlot_GetWeapon(item)].v].v;
    v.x *= D_007282B0[D_00726F99[ItemSlot_GetWeapon(item)].v].v;
    v.y *= D_007282B0[D_00726F99[ItemSlot_GetWeapon(item)].v].v;
    v.z *= D_007282B0[D_00726F99[ItemSlot_GetWeapon(item)].v].v;
    ((f32 *)&v)[1] = D_007282B4[D_00726F99[ItemSlot_GetWeapon(item)].v].v[o->height];
    switch ((s8)use_up_item_charge(item, &v, &turn)) {
    case 0:
        break;
    case 1:
        Shot_Fire(o, &o->mtx, &v, item);
        request_class0_actor_sound(o, 0x10);
        Char_TakeOutItem(o, item);
        Char_TidyItems(o);
        break;
    case 2:
        Shot_Fire(o, &o->mtx, &v, item);
        request_class0_actor_sound(o, 0x10);
        break;
    }
    if ((u8)how == 1) {
        return 0;
    }
    if (is_locally_controlled_actor(o) == 1) {
        D_38AE15[0] = 1;
        D_38ADE4[0]++;
    }
    o->flags |= 0x400;
    return 0;
}
