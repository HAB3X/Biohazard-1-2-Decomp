/* FILE 1 ONLY | game > items > char_throw_items_f1.c */
/* How File 1's characters throw an item: the one they hold, or a wrench out of the bag. File 2's copies are
   char_throw_held_item_f2.c and char_throw_item_of_npc_f2.c. */

#include "char_throw_items_f1.h"

/* The gun's elevation, with what the aim adds to it. */
#define AIM_PITCH(o) ((o)->aimPitchAdd + (o)->aimPitch)

/* Gives weapon k's row in the table of throws (D_006E6A90).
   match: it gives a byte back; a whole word loads the table in another order.
   Games: File 1 only.
   Versions: Japanese. */
static inline u8 Weapon_ThrowRow(s32 k) {
    return D_006E5948[k][1];
}

/* match: gives v back. The original adds two of the three numbers in the other order, and only a call that is copied in
   gives that.
   Games: File 1 only.
   Versions: Japanese. */
static inline f32 IdF32(f32 v) {
    return v;
}

/* Lets the held item go: where it leaves the hand, how fast and turned how, by the kind of item and the aim. Puts it
   away when none are left. mode 0: our player throws, 1: another player's throw is copied. Returns -1 when it is not
   ours to do.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Char_ThrowHeldItem(DrawObjFull *o, u8 mode) {
    ThrowAngles ang;
    union { Vec3 v; f32 a[3]; struct { f32 x0, y1, z0; }; } pos;
    u8 *hand;

    pos.v = *(Vec3 *)o->forward;
    hand = &o->handItem;
    if (o->type != ACTOR_TYPE_NPC) {
        switch (mode) {
        case 0:
            if (o->kind != gGame.playerNo) {
                return -1;
            }
            break;
        case 1:
            if (o->kind == gGame.playerNo) {
                return -1;
            }
            break;
        }
    }
    if (gRoomItems[*hand].active == 0 || gRoomItems[*hand].count <= 0) {
        Char_TakeOutItem(o, *hand);
        *hand = 0;
        o->weaponKind = Char_GetHeldWeaponKind(o);
        Char_TidyItems(o);
        return 0;
    }
    if (mode == 1 && o->room != gPlayers[gGame.playerNo].room) {
        switch (Item_UseOne(*hand, o)) {
        case 0:
            goto done1;
        case 1:
        case 3:
            *hand = 0;
            o->weaponKind = Char_GetHeldWeaponKind(o);
            break;
        case 2:
            Char_TakeOutItem(o, *hand);
            *hand = 0;
            o->weaponKind = Char_GetHeldWeaponKind(o);
            Char_TidyItems(o);
            break;
        }
    done1:
        return 1;
    }
    if (flAbs(AIM_PITCH(o)) <= 0xAAB) {
        o->aimHeight = 1;
    } else if (AIM_PITCH(o) > 0) {
        o->aimHeight = 0;
    } else {
        o->aimHeight = 2;
    }
    ang = D_006E6A90[Weapon_ThrowRow((u16)o->weaponKind)].ang;
    pos.a[0] *= D_006E6A90[Weapon_ThrowRow((u16)o->weaponKind)].speed;
    pos.a[1] *= D_006E6A90[Weapon_ThrowRow((u16)o->weaponKind)].speed;
    pos.a[2] *= D_006E6A90[Weapon_ThrowRow((u16)o->weaponKind)].speed;
    pos.y1 = D_006E6A90[Weapon_ThrowRow((u16)o->weaponKind)].height[o->aimHeight];
    if (D_003967EC[o->handItem].obj != NULL) {
        f32 off[3] = {0.0f, 0.0f, 0.0f};
        if ((u8)o->motionGroup == 0) {
            off[0] = 20.0f;
        } else {
            off[0] = 10.0f;
        }
        flvecRotY(off, D_00239D30 * (s32)(u16)o->rot[1] / 65536.0f);
        D_003967EC[o->handItem].obj->pos[0] += off[0];
        D_003967EC[o->handItem].obj->pos[1] = IdF32(off[1]) + D_003967EC[o->handItem].obj->pos[1];
        D_003967EC[o->handItem].obj->pos[2] = IdF32(off[2]) + D_003967EC[o->handItem].obj->pos[2];
    }
    switch ((s8)ItemSlot_SpendAndLetGo(*hand, &pos, &ang)) {
    case 0:
        break;
    case 1:
        Shot_Fire(o, o->mtx, pos.a, *hand);
        request_actor_sound_or_class1_remap(o, 0);
        Char_TakeOutItem(o, *hand);
        *hand = 0;
        o->weaponKind = Char_GetHeldWeaponKind(o);
        Char_TidyItems(o);
        break;
    case 2:
        Shot_Fire(o, o->mtx, pos.a, *hand);
        request_actor_sound_or_class1_remap(o, 0);
        *hand = 0;
        o->weaponKind = Char_GetHeldWeaponKind(o);
        break;
    }
    if (mode == 1) {
        return 0;
    }
    if (is_locally_controlled_actor(o) == 1) {
        D_00389695[0] = 1;
        D_00389664[0]++;
    }
    o->itemEvents |= 0x200;
    return 0;
}

/* Takes one wrench (item 0x198) from the character's bag and lets it fly, as Char_ThrowHeldItem does with the held
   item. Returns -1 when it is not ours to do.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Char_ThrowItem198(DrawObjFull *o, u8 mode) {
    ThrowAngles ang;
    union { Vec3 v; f32 a[3]; struct { f32 x0, y1, z0; }; } pos;
    u8 slot;

    pos.v = *(Vec3 *)o->forward;
    slot = Char_FindItemSlot(o, ITEM_WRENCH);
    if (slot == 0) {
        return 0;
    }
    if (o->type != ACTOR_TYPE_NPC) {
        switch (mode) {
        case 0:
            if (o->kind != gGame.playerNo) {
                return -1;
            }
            break;
        case 1:
            if (o->kind == gGame.playerNo) {
                return -1;
            }
            break;
        }
    }
    if (gRoomItems[slot].active == 0 || gRoomItems[slot].count <= 0) {
        Char_TakeOutItem(o, slot);
        Char_TidyItems(o);
        return 0;
    }
    if (mode == 1 && o->room != gPlayers[gGame.playerNo].room) {
        switch (Item_UseOne(slot, o)) {
        case 0:
        case 1:
            break;
        case 3:
            goto done1;
        case 2:
            Char_TakeOutItem(o, slot);
            Char_TidyItems(o);
            break;
        }
    done1:
        return 1;
    }
    ItemSlot_RemakeHandModel(slot);
    if (o->visible != 0) {
        Char_PlaceHandItem(o, slot, 0xF);
    }
    if (D_003967EC[slot].obj != NULL) {
        D_003967EC[slot].obj->pos[1] += 10.0f;
    }
    if (flAbs(AIM_PITCH(o)) <= 0xAAB) {
        o->aimHeight = 1;
    } else if (AIM_PITCH(o) > 0) {
        o->aimHeight = 0;
    } else {
        o->aimHeight = 2;
    }
    ang = D_006E6A90[Weapon_ThrowRow((s8)ItemSlot_GetWeapon(slot))].ang;
    pos.a[0] *= D_006E6A90[Weapon_ThrowRow((s8)ItemSlot_GetWeapon(slot))].speed;
    pos.a[1] *= D_006E6A90[Weapon_ThrowRow((s8)ItemSlot_GetWeapon(slot))].speed;
    pos.a[2] *= D_006E6A90[Weapon_ThrowRow((s8)ItemSlot_GetWeapon(slot))].speed;
    pos.y1 = D_006E6A90[Weapon_ThrowRow((s8)ItemSlot_GetWeapon(slot))].height[o->aimHeight];
    /* match: the cast on slot; without it one instruction differs. */
    switch ((s8)ItemSlot_SpendAndLetGo((s32)slot, &pos, &ang)) {
    case 0:
        break;
    case 1:
        Shot_Fire(o, o->mtx, pos.a, slot);
        request_class0_actor_sound(o, 0x10);
        Char_TakeOutItem(o, slot);
        Char_TidyItems(o);
        break;
    case 2:
        Shot_Fire(o, o->mtx, pos.a, slot);
        request_class0_actor_sound(o, 0x10);
        break;
    }
    if (mode == 1) {
        return 0;
    }
    if (is_locally_controlled_actor(o) == 1) {
        D_00389695[0] = 1;
        D_00389664[0]++;
    }
    o->itemEvents |= 0x400;
    return 0;
}
