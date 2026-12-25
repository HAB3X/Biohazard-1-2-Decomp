// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > items > inventory > item_pair_action.c */
/* GAME.BIN: what comes of combining two items, when it takes an action of the character's to do it. */

#include "common.h"
#include "object.h"
#include "item.h"
#include "item_pair_action.h"

/* What an item is, when two are combined. */
enum {
    PAIR_NEITHER,
    PAIR_WEAPON,
    PAIR_KIND_3 = 3,
    PAIR_KIND_4,
    PAIR_KIND_5
};

/* Sets kind to what an item is, when two are combined (PAIR_), by way of k.
   Both games. */
#define FIND_KIND(kind, item, k)                                                              \
    k = ItemSlot_GetInfo(item)->loadKind == 2 || ItemSlot_GetInfo(item)->loadKind == 6;           \
    k = ItemSlot_TestFlags(item, 2) ? PAIR_KIND_5 : k;                                        \
    k = ItemSlot_TestFlags(item, 0x400) ? PAIR_KIND_3 : k;                                    \
    k = ItemSlot_TestFlags(item, 0x800) ? PAIR_KIND_4 : k;                                    \
    kind = gRoomItems[item].itemId == 0x138 ? PAIR_KIND_5 : k

/* Fills item `to` up from another of which there are `more`: the action for it, or 0xFF when it is full or there is
   nothing to fill it with.
   Both games. */
#define FILL(to, has, more, action) \
    (((has) < ItemSlot_GetInfo(to)->max) ? ((more) ? (action) : 0xFF) : 0xFF)

/* Trades the two slots.
   Both games. */
#define SWAP_ITEMS()     \
    t = *first;          \
    *first = *second;    \
    *second = t

/* What comes of combining the items in two slots, when it takes an action of the character's: 0 nothing, 0xFF it can't
   be done now (the item to fill is full, nothing is left to fill it with, or the character is busy), 1 and 3 one
   weapon item taking the other's count, 5 to 9 loading a weapon (by its kind), 10 and 11 filling a loader. Puts the
   item that is filled first.
   Both games. */
u8 Item_FindPairAction(DrawObjFull *o, u8 *first, u8 *second) {
    u8 r;
    u8 kindFirst;
    u8 kindSecond = 0;      /* match: set here though both uses set it first */
    u8 countFirst;
    u8 countSecond;
    u8 weaponFirst;
    u8 weaponSecond;
    u8 t;

    r = 0;
    if (*first == 0xFF || *second == 0xFF) {
        return 0;
    }
    FIND_KIND(kindFirst, *first, kindSecond);
    FIND_KIND(kindSecond, *second, kindSecond);
    countFirst = gRoomItems[*first].count;
    countSecond = gRoomItems[*second].count;
    if (kindFirst == PAIR_NEITHER) {
        return 0;
    }
    if (Char_ItemActionBlocked(o, 3)) {
        return 0xFF;
    }
    switch (kindFirst) {
    case PAIR_WEAPON:
        switch (kindSecond) {
        case PAIR_WEAPON:
            return 0;
        case PAIR_KIND_3:
            r = VER(countFirst < countSecond ? 1 : 0xFF, 1);
            break;
        case PAIR_KIND_4:
            r = VER(countFirst < countSecond ? 3 : 0xFF, 3);
            break;
        case PAIR_KIND_5:
            r = FILL(*first, countFirst, countSecond, 5);
            break;
        }
        break;
    case PAIR_KIND_3:
        switch (kindSecond) {
        case PAIR_WEAPON:
            r = VER(countSecond < countFirst ? 1 : 0xFF, 1);
            break;
        case PAIR_KIND_3:
            return 0;
        case PAIR_KIND_4:
            return 0;
        case PAIR_KIND_5:
#ifdef VERSION_F2
            return 0;
#else
            r = FILL(*first, countFirst, countSecond, 10);
            break;
#endif
        }
        switch (r) {
        case 1:
            SWAP_ITEMS();
            break;
        }
        break;
    case PAIR_KIND_4:
        switch (kindSecond) {
        case PAIR_WEAPON:
            r = VER(countSecond < countFirst ? 3 : 0xFF, 3);
            break;
        case PAIR_KIND_3:
            return 0;
        case PAIR_KIND_4:
            return 0;
        case PAIR_KIND_5:
#ifdef VERSION_F2
            return 0;
#else
            r = FILL(*first, countFirst, countSecond, 11);
            break;
#endif
        }
        switch (r) {
        case 3:
            SWAP_ITEMS();
            break;
        }
        break;
    case PAIR_KIND_5:
        switch (kindSecond) {
        case PAIR_WEAPON:
            r = FILL(*second, countSecond, countFirst, 5);
            break;
        case PAIR_KIND_3:
#ifdef VERSION_F2
            return 0;
#else
            r = FILL(*second, countSecond, countFirst, 10);
            break;
#endif
        case PAIR_KIND_4:
#ifdef VERSION_F2
            return 0;
#else
            r = FILL(*second, countSecond, countFirst, 11);
            break;
#endif
        case PAIR_KIND_5:
            return 0;
        }
        switch (r) {
        case 5:
        case 10:
        case 11:
            SWAP_ITEMS();
            break;
        }
        break;
    }
    weaponFirst = ItemSlot_GetWeapon(gRoomItems[*first].index);
    weaponSecond = ItemSlot_GetWeapon(gRoomItems[*second].index);
    switch (r) {
    case 1:
        if (!(gWeapons[weaponFirst].flags & 0x20)) {
            return 0;
        }
        break;
    case 2:
        if (!(gWeapons[weaponSecond].flags & 0x20)) {
            return 0;
        }
        break;
    case 3:
        if (!(gWeapons[weaponFirst].flags & 0x40)) {
            return 0;
        }
        break;
    case 4:
        if (!(gWeapons[weaponSecond].flags & 0x40)) {
            return 0;
        }
        break;
    case 5:
        r = gWeapons[weaponFirst].flags & 0x20 ? 5 : 0;
        r = gWeapons[weaponFirst].flags & 0x40 ? 6 : r;
        r = gWeapons[weaponFirst].flags & 0x80 ? 7 : r;
        r = gWeapons[weaponFirst].flags & 0x100 ? 8 : r;
        r = gWeapons[weaponFirst].flags & 0x200 ? 9 : r;
        break;
    case 10:
        break;
    case 11:
        break;
    }
    return r;
}
