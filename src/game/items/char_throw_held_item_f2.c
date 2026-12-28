// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > items > char_throw_held_item_f2.c */
/* How File 2's characters throw what they hold. */

#include "common.h"
#include "char_throw_held_item_f2.h"

/* Lets the held item go: where it leaves the hand, how fast and turned how, by the kind of item and the aim. Puts it
   away.
   File 2 only. */
s32 Char_ThrowHeldItem(ItemThrower *o, s32 how) {
    ThrowTurn turn;
    u8 *item = &o->inHand;
    Vec3 v = o->speed;
    s32 mode;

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
    if (gRoomItems[*item].v == 0 || gRoomItemCount[*item].v <= 0) {
        Char_TakeOutItem((DrawObjFull*)o, *item);
        *item = 0;
        o->weaponKind = Char_GetHeldWeaponKind(o);
        Char_TidyItems(o);
        return 0;
    }
    mode = (u8)how;
    if (mode == 1 && o->room != D_00476FB2[D_4912BD[0]].v) {
        switch ((s8)Item_UseOne(*item, o)) {
        case 0:
            break;
        case 1:
        case 3:
            *item = 0;
            o->weaponKind = Char_GetHeldWeaponKind(o);
            break;
        case 2:
            Char_TakeOutItem((DrawObjFull*)o, *item);
            *item = 0;
            o->weaponKind = Char_GetHeldWeaponKind(o);
            Char_TidyItems(o);
            break;
        }
        return 1;
    }
    if (flAbs(o->aim) <= 0xAAB) {
        o->height = 1;
    } else if (o->aim > 0) {
        o->height = 0;
    } else {
        o->height = 2;
    }
    turn = D_007282C0[D_00726F99[o->weaponKind].v].v;
    v.x *= D_007282B0[D_00726F99[o->weaponKind].v].v;
    v.y *= D_007282B0[D_00726F99[o->weaponKind].v].v;
    v.z *= D_007282B0[D_00726F99[o->weaponKind].v].v;
    ((f32 *)&v)[1] = D_007282B4[D_00726F99[o->weaponKind].v].v[o->height];
    if (D_003967EC[o->inHand].v != NULL) {
        Vec3 by = {0.0f, 0.0f, 0.0f};

        if (o->unkBB1 == 0) {
            by.x = 20.0f;
        } else {
            by.x = 10.0f;
        }
        flvecRotY((f32 *)&by, kGpTwoPi * (f32)(s32)(u16)o->rotY / 65536.0f);
        D_003967EC[o->inHand].v->x += by.x;
        D_003967EC[o->inHand].v->y += ((f32 *)&by)[1];
        D_003967EC[o->inHand].v->z += ((f32 *)&by)[2];
    }
    switch ((s8)use_up_item_charge(*item, &v, &turn)) {
    case 0:
        break;
    case 1:
        Shot_Fire(o, &o->mtx, &v, *item);
        request_actor_sound_or_class1_remap(o, 0);
        Char_TakeOutItem((DrawObjFull*)o, *item);
        *item = 0;
        o->weaponKind = Char_GetHeldWeaponKind(o);
        Char_TidyItems(o);
        break;
    case 2:
        Shot_Fire(o, &o->mtx, &v, *item);
        request_actor_sound_or_class1_remap(o, 0);
        o->thrown = *item;
        *item = 0;
        o->weaponKind = Char_GetHeldWeaponKind(o);
        break;
    }
    if (mode == 1) {
        return 0;
    }
    if (is_locally_controlled_actor(o) == 1) {
        D_38AE15[0] = 1;
        D_38ADE4[0]++;
    }
    o->flags |= 0x200;
    return 0;
}
