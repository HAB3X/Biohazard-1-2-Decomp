// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > picking_up_items.c */
/* SINGLE.BIN, the computer-controlled partners offline: picking up items, changing weapon and reloading. You see a
   partner walk to an item and take it, drop one of its own to make room, take an item from the player, change to a
   better weapon or load the one in hand.

   How it fits together: something sets one of the partner's item requests (inventoryEvents);
   Partner_ServiceInventoryEvents turns it into a goal: 7 pick up (moving step 4), 8 change weapon (step 5), 9 reload
   (step 6). Before a pick-up, classify_item_capacity_or_combine and plan_single_inventory_keep_or_replace decide how
   the item fits and what to give up; apply_inventory_admission does it when the partner gets there.

   Item numbers: flag 0x20000 a large item (two slots), flag 2 or 0xC00 ammunition, flag 4 medicine, flag 1 a weapon.
   Info byte 0x15 above 0: an item the partner must keep; byte 0x16 not 0: an item partners leave on the floor.
   Yoko (CHARACTER_YOKO) has four extra slots, her backpack. Distances are in game units.
   Words used below: a "flag" is one yes-or-no mark in a number (an item's flags say what sort of item it is); an
   item's "info byte" is one byte of its entry in the item info table (ItemSlot_GetInfo); "*at", "*found" and the like
   are answers a function writes back for its caller besides the one it returns. An item's "rank" is how much the
   partner wants it (get_single_inventory_priority_byte; lower is better). The File 2 partner marks at 0x10BA
   (f2_unk10BA) and the character flag 0x2000000 stop some of this. Flag 0x2000000 is the "items dropped" mark:
   Char_DropHeldItems puts it on when a character lets go of everything it carries (as it dies, for example); what
   puts the File 2 marks on is not known yet.

   Games: Both games.
   Versions: Japanese. */
#include "partner_ai.h"
#include "game_items_decls.h"
#include "game_partner_ai_decls.h"
#include "picking_up_items_decls.h"
#include "helping_the_player_f2_decls.h"
#include "options.h"
#include "enums/character.h"

void select_nearby_unclaimed_room_record(DrawObjFull *obj);
s32 test_zone_who_matches(Zone *z, DrawObjFull *obj);
s32 classify_item_capacity_or_combine(DrawObjFull *obj, u8 item, u8 *at);
extern s32 (*D_0083A1D0[])(DrawObjFull *obj, u8 *drop, s32 n);
s32 classify_single_item_combine_or_consume(DrawObjFull *obj, u8 item, u8 *at);

s8 ItemSlot_SwapContents(u8 item, u8 at);
s32 acquire_char6_extra_item(DrawObjFull *obj, u8 item, u8 at);

/* Whether the partner has room for a room item, and how it would take it. Called when the partner looks at an
   item lying in its room (Partner_FindItemInZones, admit_single_inventory_item). Answers:
     1 a free item slot (Char_GetItemRoom; a large item, flag 0x20000, needs two);
     3 Yoko's extra slots (her backpack) have room;
     4 it joins an item she or he carries (the two items' combine kind is 3, "stack together"; the carried item is
       written to *at);
     2 giving up one of its own items would make room (one it need not keep: its must-keep byte, info byte 0x15, is
       0);
     0 no way to take it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 classify_item_capacity_or_combine(DrawObjFull *obj, u8 item, u8 *at) {
    s32 need;
    /* Written this way so it rebuilds the original exactly; the game plays the same. Code note: declared before
       room, as the original's order of working numbers needs. */
    s32 i;
    s32 room;
    s32 extra;
    u8 k;
    u8 *p;

    /* A large item (flag 0x20000) takes two slots. 1: a free slot is enough. */
    need = ItemSlot_TestFlags(item, 0x20000) != 0 ? 2 : 1;
    room = Char_GetItemRoom(obj);
    if (room >= need) {
        return 1;
    }
    /* 3: Yoko's extra slots (her backpack) have room. */
    if (obj->character == CHARACTER_YOKO) {
        extra = Char_ExtraRoomForItem(obj, item);
        if (extra >= need) {
            return 3;
        }
    }
    /* 4: it carries the same kind of item and the two join (combine kind 3). */
    k = find_single_carried_item_id_by_type(obj, gRoomItems[item].itemId);
    if ((s32)k > 0 && (s16)Item_GetCombineKind(item, k) == 3) {
        *at = k;
        return 4;
    }
    /* 2: giving up one of its four items it need not keep (info byte 0x15) would make room. */
    for (i = 0; i < 4; i++) {
        p = &obj->items[i];
        if (*p != 0 && ItemSlot_GetInfo(*p)[0x15] <= 0) {
            s32 n;

            n = ItemSlot_TestFlags(*p, 0x20000) != 0 ? 2 : 1;
            if (n + room >= need) {
                return 2;
            }
        }
    }
    /* 2 also when giving up one of Yoko's extra items would. */
    if (obj->character == CHARACTER_YOKO) {
        for (i = 0; i < 4; i++) {
            if (obj->items[i] != 0 && ItemSlot_GetInfo(obj->extraItems[i + 1])[0x15] <= 0) {
                s32 n;

                n = ItemSlot_TestFlags(obj->extraItems[i + 1], 0x20000) != 0 ? 2 : 1;
                if (n + extra >= need) {
                    return 2;
                }
            }
        }
    }
    return 0;
}

/* match: (kept this way to rebuild the original exactly; the game plays the same) only the compiler's level-4
   setting places this function's own lists where the original has them. */
#pragma push
#pragma optimization_level 4
#ifdef NETFRONT_REGIONAL
#define CARRIED_ITEMS 8
#else
#define CARRIED_ITEMS 9
#endif
/* With no room for an item it wants: which of its own items the partner gives up for it. You see the partner
   drop one item and pick up the new one, or leave the new one where it lies. Called after
   classify_item_capacity_or_combine answers 2.
   It sorts every item (its own and the new one) into "keep" and "could drop". Items it must keep (info byte 0x15)
   go to "keep" first, and so does the new item when it helps now (below). Then its character's rules (the keep-rule
   table D_00839D20, up to five per character) move the rest to "keep" one at a time until its four slots (Yoko:
   eight) are full: rule 1 the best weapon that takes rounds, 2 the best weapon, 3 the best medicine, 4 the best
   ammunition, 5 the best item with any of the item flags 0x218 (not named yet), 0 the best-ranked item left. Answers
   1 when all fit, 2 when exactly one of its own is left over (that item is written to *at), 0 when the new item is
   the one left over or two or more are.
   When the new item helps now: File 1 only for an item a player holds, when classify_single_item_combine_or_consume
   says so (a stack it tops up is kept too, and rule 1 or 2 is skipped once). File 2 for a held scenario item or one it
   must keep, a cure the partner needs (does_cure_help_partner), or rounds for its best weapon (the weapon and the
   stack are kept too, and one of rules 1 and 2 and rule 4 are skipped once).
   @bug: the rules step reads the "helps now" answer even when File 1's classify_single_item_combine_or_consume
   (File 2's find_weapon_taking_ammo) never ran to set it, so a left-over number can skip a rule.
   How the games differ: File 2's rules 5 to 7 differ: 5 the best of the characters' own things (Tourniquet, Lucky
   Coin, Charm), 6 the best item with the item flags 0x218, 7 the best capsule shooter.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 plan_single_inventory_keep_or_replace(DrawObjFull *obj, u8 item, u8 *at) {
    s32 ndrop = 0;
#ifdef VERSION_F2
    s32 done = 0;
#endif
    s32 n;
    s32 k;
    u8 drop[9];
    u8 keep[9];
    u8 best;
    s32 cost;
    s32 room;
    s32 count;
    s32 r;
    s32 j;
    s32 need = 0;
    s32 i;
    u8 rule;
    u8 v;
    u8 items[8];
    u8 worst;
    s32 want = item;
    u8 x;
#ifdef VERSION_F2
    u8 y;
    s32 next;
#endif
    s32 nkeep = 0;

    if (want == 0) {
        return 0;
    }
    /* Room for four items (Yoko eight); list everything it carries. */
#ifdef VERSION_F2
    room = obj->character == CHARACTER_YOKO ? 8 : 4;
    count = flatten_single_actor_carried_item_ids(obj, items, CARRIED_ITEMS);
    memset(keep, 0, 9);
#else
    memset(drop, 0, 9);
    memset(keep, 0, 9);
    room = obj->character == CHARACTER_YOKO ? 8 : 4;
    count = flatten_single_actor_carried_item_ids(obj, items);
#endif
    /* Items it must keep (info byte 0x15) go to "keep"; the rest to "could drop". */
    for (i = 0; i < count; i++) {
        u8 *p = &items[i];

        if (*p != 0) {
            if (ItemSlot_GetInfo(*p)[0x15] > 0) {
                need += ItemSlot_TestFlags(keep[nkeep++] = *p, 0x20000) ? 2 : 1;
            } else {
                drop[ndrop++] = *p;
            }
        }
    }
    /* Where the new item goes: "keep" when it belongs with something, else "could drop". */
#ifdef VERSION_F2
    x = 0;
    y = 0;
    if ((u16)gRoomItems[item].owner != 0 &&
        (gRoomItems[item].itemId >= 10000 || ItemSlot_GetInfo(item)[0x15] > 0)) {
        need += ItemSlot_TestFlags(keep[nkeep++] = item, 0x20000) ? 2 : 1;
    } else if ((s8)does_cure_help_partner(obj, item)) {
        need += ItemSlot_TestFlags(keep[nkeep++] = item, 0x20000) ? 2 : 1;
    } else {
        r = (s8)find_weapon_taking_ammo(obj, item, &x, &y);
        if (r == 2) {
            if (x != 0 && y != 0) {
                need += ItemSlot_TestFlags(keep[nkeep] = x, 0x20000) ? 2 : 1;
                next = nkeep + 1;
                nkeep += 2;
                need += ItemSlot_TestFlags(keep[next] = y, 0x20000) ? 2 : 1;
                if (want != y) {
                    drop[ndrop++] = item;
                }
                for (i = 0; i < ndrop; i++) {
                    if (drop[i] == x) {
                        for (j = i; j < ndrop; j++) {
                            drop[j] = drop[j + 1];
                        }
                        ndrop--;
                    } else if (drop[i] == y) {
                        for (j = i; j < ndrop; j++) {
                            drop[j] = drop[j + 1];
                        }
                        ndrop--;
                    }
                }
            }
        } else {
            drop[ndrop++] = item;
        }
    }
#else
    if ((u16)gRoomItems[item].owner != 0) {
        x = 0;
        if (ItemSlot_GetInfo(item)[0x15] > 0) {
            need += ItemSlot_TestFlags(keep[nkeep++] = item, 0x20000) ? 2 : 1;
        } else {
            r = (s8)classify_single_item_combine_or_consume(obj, item, &x);
            if (r != 0) {
                if (r == 2 && x != 0) {
                    for (i = 0; i < ndrop; i++) {
                        if (drop[i] == x) {
                            /* Written this way so it rebuilds the original exactly; the game plays the same. Code
                               note: x is read again from memory here, as the original does. */
                            need += ItemSlot_TestFlags(keep[nkeep++] = *(u8 *)&x, 0x20000) ? 2 : 1;
                            for (; i < ndrop; i++) {
                                drop[i] = drop[i + 1];
                            }
                            ndrop--;
                            break;
                        }
                    }
                }
                need += ItemSlot_TestFlags(keep[nkeep++] = item, 0x20000) ? 2 : 1;
            } else {
                drop[ndrop++] = item;
            }
        }
    } else {
        drop[ndrop++] = item;
    }
#endif
    /* The must-keep items alone overfill it: offer the worst-ranked of them (0 when that is the new item). */
    if (need > room && ndrop == 0) {
        best = 0;
        k = -1;
        for (j = 0; j < nkeep; j++) {
            if (keep[j] != 0) {
                v = get_single_inventory_priority_byte(obj, keep[j]);
                if (v >= best) {
                    best = v;
                    k = j;
                }
            }
        }
        if (k >= 0) {
            if (want == keep[k]) {
                return 0;
            }
            *at = keep[k];
            return 2;
        }
        return 0;
    }
    /* Its character's rules move one item at a time from "could drop" to "keep" until it is full. */
    n = ndrop;
    for (j = 0; ndrop > 0; j++) {
        rule = j < 5 ? D_00839D20[obj->character][j] : 0;
        if (rule != 0) {
#ifdef VERSION_F2
            /* A weapon and its rounds are kept already: skip one weapon rule and one ammunition rule. */
            if (r == 2) {
                if (!(done & 1) && (rule == 1 || rule == 2)) {
                    done |= 1;
                    continue;
                }
                if (!(done & 2) && rule == 4) {
                    done |= 2;
                    continue;
                }
            }
#else
            if (r == 2 && (rule == 1 || rule == 2)) {
                r = 0;
                continue;
            }
#endif
            k = (s8)D_0083A1D0[rule - 1](obj, drop, n);
        /* After the rules (or rule 0): the best-ranked item left (rank 0xFF, "never", counts when nothing better is
           left). */
        } else {
            worst = 0xFF;
            k = -1;
            for (i = 0; i < n; i++) {
                if (drop[i] != 0) {
                    v = get_single_inventory_priority_byte(obj, drop[i]);
                    if (v < worst) {
                        worst = v;
                        k = i;
                    } else if (v == 0xFF && worst == 0xFF) {
                        worst = v;
                        k = i;
                    }
                }
            }
            if (k < 0) {
                break;
            }
        }
        /* Keep it while it still fits. */
        if (k >= 0) {
            cost = ItemSlot_TestFlags(drop[k], 0x20000) ? 2 : 1;
#ifdef VERSION_F2
            if (nkeep < room && need + cost <= room) {
                need += cost;
                keep[nkeep++] = drop[k];
                ndrop--;
                drop[k] = 0;
            }
#else
            if (nkeep >= room || need + cost > room) {
                break;
            }
            need += cost;
            keep[nkeep++] = drop[k];
            ndrop--;
            drop[k] = 0;
#endif
        }
#ifdef VERSION_F2
        if (nkeep >= room && need >= room) {
            break;
        }
#endif
    }
    /* Two or more left over: leave the new item. None: everything fits. One: give that one up (unless it is the new
       one). */
    if (ndrop > 1) {
        return 0;
    }
    if (ndrop == 0) {
        return 1;
    }
    for (i = 0; i < n; i++) {
        if (drop[i] != 0) {
            if (want == drop[i]) {
                return 0;
            }
            *at = drop[i];
            return 2;
        }
    }
    return 0;
}

#pragma pop

/* Looks through the room's item spots for an item the partner wants. Called when the partner is asked to look for
   items (Partner_ServiceInventoryEvents, request 1). It takes the first spot in the list (a zone of kind 0x80, an
   item spot) whose item lies free on the floor, that this partner may take (test_zone_who_matches, Item_CanTake), and
   that it has room for. Answers how it takes it (classify_item_capacity_or_combine's number, or
   plan_single_inventory_keep_or_replace's when it must give one up), and writes the spot to *found; 0 when none.
   Only in the room the game shows.
   Code note: the item's owner is read as a two-byte number, as the original does.
   How the games differ: File 2 does nothing while the partner has flag 0x2000000 or its File 2 mark 2 (at 0x10BA),
   and asks can_partner_use_item_entry instead of the item's "partners leave it" byte (info byte 0x16).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s8 Partner_FindItemInZones(DrawObjFull *obj, Zone **zones, s32 n, Zone **found, u8 *at) {
    s8 r = 0;
    u8 k;
    s32 i;
    Zone *z;
    ItemSlot *it;

#ifdef VERSION_F2
    if (obj->flags & 0x2000000) {
        return 0;
    }
    if (obj->f2_unk10BA & 1) {
        return 0;
    }
#endif
    /* Only in the room the game shows. */
    if (gOptionsRoom[0] != obj->room) {
        return 0;
    }
    *at = 0;
    for (i = 0; i < n; i++) {
        /* An item spot (kind 0x80) whose item is in use and lies free on the floor. */
        z = zones[i];
        if (z == NULL || z->kind != 0x80) {
            continue;
        }
        k = *(u8 *)&z->u;
        it = &gRoomItems[k];
        if (k == 0 || *(s8 *)it == 0 || *(u16 *)&it->owner != 0) {
            continue;
        }
        /* This partner may take it, and the item is open to partners. */
        if (!test_zone_who_matches(z, obj)) {
            continue;
        }
#ifdef VERSION_F2
        if (!(s8)can_partner_use_item_entry(obj, it)) {
            continue;
        }
#else
        if (*(u16 *)&it->owner == 0 && ItemSlot_GetInfo(k)[0x16] != 0) {
            continue;
        }
#endif
        if (!Item_CanTake(obj->kind, k)) {
            continue;
        }
        /* It has room, or can make room by giving one up. */
        r = classify_item_capacity_or_combine(obj, k, at);
        if (r == 0) {
            continue;
        }
        *found = z;
        if (r == 2) {
            r = plan_single_inventory_keep_or_replace(obj, k, at);
        }
        break;
    }
    return r;
}

#ifndef VERSION_F2   /* File 2 has its own (Partner_TakeItem) */
/* Puts an item into the partner's hands: a free item slot (Char_AddItem), or Yoko's extra slots. With neither free,
   it first throws away one of its own it need not keep (the last one with a rank above 0, that is, one it does not
   want most). Answers 1 when it took the item.
   floor above 0 is the floor place the item came from: ItemPlace_Take empties it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Partner_TakeItem(DrawObjFull *obj, u8 item, s16 floor) {
    /* Written this way so it rebuilds the original exactly; the game plays the same. Code note: the two free-place
       counts are kept as full numbers and cut back to two bytes at each use, as the original does. */
    s8 how = 0;
    s8 got;
    s32 room = (s16)Char_GetItemRoom(obj);
    u8 *q;
    u8 drop;
    s32 i;
    u8 *p;
    s32 extra = obj->character == CHARACTER_YOKO ? (s16)Char_ExtraRoomForItem(
            obj, item) : 0;
    s32 j;

    /* No room anywhere: throw away the last item it need not keep (rank above 0), in its slots or Yoko's extra ones. */
    if ((s16)room + (s16)extra <= 0) {
        got = 0;
        drop = 0;
        for (i = 0; i < 4; i++) {
            p = &obj->items[i];
            if (*p != 0 && ItemSlot_GetInfo(*p)[0x15] <= 0 && get_single_inventory_priority_byte(obj, *p) > 0) {
                drop = *p;
                got = 1;
            }
        }
        if (obj->character == CHARACTER_YOKO) {
            for (j = 0; j < 4; j++) {
                q = &(obj->extraItems + 1)[j];
                if (*q != 0 && ItemSlot_GetInfo(*q)[0x15] <= 0 && get_single_inventory_priority_byte(obj, *q) > 0) {
                    drop = *q;
                    got = 2;
                }
            }
        }
        if (got != 0 && !Char_LetGoOfItem(obj, drop)) {
            ItemSlot_UseUp(drop);
            how = got;
        }
    } else if ((s16)room > 0) {
        how = 1;
    } else if ((s16)extra > 0) {
        how = 2;
    }
    /* Put the item in: 1 its own slots, 2 the extra slots. */
    switch (how) {
    case 1:
        Char_AddItem(obj, item);
        break;
    case 2:
        Char_AddExtraItem(obj, item);
        break;
    default:
        return 0;
    }
    /* Empty the floor place it came from. */
    if (floor > 0) {
        ItemPlace_Take(floor);
    }
    return 1;
}
#endif

#ifndef VERSION_F2   /* File 2 asks this elsewhere (does_cure_help_partner, find_weapon_taking_ammo) */
typedef struct {
    s16 v[3];
} ItemIds3;
typedef struct {
    s16 v[10];
} ItemIds10s;
extern ItemIds6 D_0083A200;     /* by condition, in the order classify_single_item_combine_or_consume asks for */
extern ItemIds10s D_0083A210;
extern ItemIds3 D_0023B988;

/* Whether a room item helps the partner right now. Called by plan_single_inventory_keep_or_replace.
     - Ammunition (item flag 2): answers 2 when it carries a stack of the same rounds that is not full (that stack is
       written to *at), so the new rounds top it up.
     - Medicine (item flag 4): answers 1 when it cures what ails the partner, in this order: the Hemostat while it
       bleeds (status bit 2); a poison cure while poisoned (status bit 1; the poison-cure list D_0083A200); a virus
       medicine (the virus-medicine list D_0023B988) when its virus level is at or above its character's line (the
       character's medicine rules, D_0083A1B0) and no virus hold is on; a healing item (the healing list D_0083A210)
       when its health is at or under its character's percent.
     The character's medicine rules also say, for each list, whether to look through it from the last item back.
   Answers 0 otherwise.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 classify_single_item_combine_or_consume(DrawObjFull *obj, u8 item, u8 *at) {
    u8 slots[8];
    s32 i;
    u8 best;
    s16 count;
    s32 n;
    PartnerHeal *h;

    /* Ammunition: find its fullest stack of the same rounds; answer 2 when that stack is not full. */
    if (ItemSlot_TestFlags(item, 2)) {
        best = 0;
        count = -1;
        n = flatten_single_actor_carried_item_ids(obj, slots);
        for (i = 0; i < n; i++) {
            u8 *p = &slots[i];

            if (*p != 0 && (s16)Item_GetCombineKind(item, *p) == 2 && count < gRoomItems[*p].count) {
                count = gRoomItems[*p].count;
                best = *p;
            }
        }
        if (best == 0) {
            return 0;
        }
        if (count < (s16)ItemSlot_GetFullCount(best)) {
            *at = best;
            return 2;
        }
    /* Medicine. The Hemostat while it bleeds. */
    } else if (ItemSlot_TestFlags(item, 4)) {
        if ((obj->status & 2) && gRoomItems[item].itemId == 0x137) {
            return 1;
        }
        /* A poison cure while poisoned. */
        if (obj->status & 1) {
            ItemIds6 cure = D_0083A200;

            for (i = 0; i < 6; i++) {
                if (gRoomItems[item].itemId == cure.v[D_0083A1B0[obj->character].flags & 1 ? 5 - i : i]) {
                    return 1;
                }
            }
        }
        /* A virus medicine when its virus level is at or above its character's line, unless it has flag 0x1000 (what
           that flag marks is not known yet). */
        if (!(obj->flags & 0x1000) && obj->virusHold1 == 0 && obj->virusHold2 == 0 && obj->virusHold3 == 0) {
            h = &D_0083A1B0[obj->character];
            if (!(Player_GetVirusPercent() < h->hp)) {
                ItemIds3 heal = D_0023B988;

                for (i = 0; i < 3; i++) {
                    if (gRoomItems[item].itemId == heal.v[h->flags & 2 ? 2 - i : i]) {
                        return 1;
                    }
                }
            }
        }
        /* A healing item when its health is at or under its character's percent. */
        if (100.0f * ((f32)obj->hp / (f32)obj->maxHp) <= D_0083A1B0[obj->character].pct) {
            ItemIds10s rest = D_0083A210;

            for (i = 0; i < 10; i++) {
                if (gRoomItems[item].itemId == rest.v[D_0083A1B0[obj->character].flags & 4 ? 9 - i : i]) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
#else
/* File 2 splits classify_single_item_combine_or_consume in two: does_cure_help_partner the cures,
   find_weapon_taking_ammo the ammunition. */
typedef struct {
    s16 v[2];
} ItemIds2;
typedef struct {
    s16 v[10];
} ItemIds10s;
extern ItemIds6 D_007EFF40;     /* by condition, in the order asked for */
extern ItemIds10s D_007EFF50;
extern ItemIds2 D_0024AB58;

/* File 2's medicine half of File 1's classify_single_item_combine_or_consume: answers 1 when a medicine (item flag 4,
   a medicine) cures what ails the partner (the Hemostat while it bleeds; a poison cure while poisoned; a virus
   medicine when its virus level is at its character's line; a healing item when its health is at or under its
   character's percent, both from the character's medicine rules, D_0083A1B0), else 0.
   plan_single_inventory_keep_or_replace asks it when the partner weighs a new item.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 does_cure_help_partner(DrawObjFull *obj, u8 item) {
    s32 i;
    PartnerHeal *h;

    if (ItemSlot_TestFlags(item, 4)) {
        /* The Hemostat while it bleeds. */
        if ((obj->status & 2) && gRoomItems[item].itemId == 0x137) {
            return 1;
        }
        /* A poison cure while poisoned. */
        if (obj->status & 1) {
            ItemIds6 cure = D_007EFF40;

            for (i = 0; i < 6; i++) {
                if (gRoomItems[item].itemId == cure.v[D_0083A1B0[obj->character].flags & 1 ? 5 - i : i]) {
                    return 1;
                }
            }
        }
        /* A virus medicine when its virus level is at or above its character's line. */
        if (!(obj->flags & 0x1000) && obj->virusHold1 == 0 && obj->virusHold2 == 0 && obj->virusHold3 == 0) {
            h = &D_0083A1B0[obj->character];
            if (!(Player_GetVirusPercent() < h->hp)) {
                ItemIds2 heal = D_0024AB58;

                for (i = 0; i < 2; i++) {
                    if (gRoomItems[item].itemId == heal.v[h->flags & 2 ? 1 - i : i]) {
                        return 1;
                    }
                }
            }
        }
        /* A healing item when its health is at or under its character's percent. */
        if (100.0f * ((f32)obj->hp / (f32)obj->maxHp) <= D_0083A1B0[obj->character].pct) {
            ItemIds10s rest = D_007EFF50;

            for (i = 0; i < 10; i++) {
                if (gRoomItems[item].itemId == rest.v[D_0083A1B0[obj->character].flags & 4 ? 9 - i : i]) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* File 2's ammunition half of File 1's classify_single_item_combine_or_consume. For ammunition (any of item flags 2,
   0x400 and 0x800, the ammunition marks): when the partner's best weapon (select_index_by_compat_priority) takes
   rounds (weapon flag 0x10), it looks at the new item and the partner's items for rounds that weapon takes (the
   pairs whose combine kind is 1, 7, 12 or 22, the "load into" kinds). Answers 2 and writes the weapon to *ammo and
   the fullest such stack to *at; else 0. plan_single_inventory_keep_or_replace asks it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 find_weapon_taking_ammo(DrawObjFull *obj, u8 item, u8 *ammo, u8 *at) {
    u8 slots[8];
    s32 t;
    u8 best;
    u8 weapon;
    s32 i;
    s32 n;
    s16 count;

    if (ItemSlot_TestFlags(item, 0xC02)) {
        best = 0;
        /* Its best weapon, when that weapon takes rounds (weapon flag 0x10). */
        n = flatten_single_actor_carried_item_ids(obj, slots, 8);
        weapon = slots[(s8)select_index_by_compat_priority(obj, slots, n)];
        if (weapon > 0) {
            t = ItemSlot_GetWeapon(weapon);
            count = -1;
            if (t > 0 && (gWeapons[t].flags & 0x10)) {
                /* The fullest stack of rounds for it, counting the new item. */
                slots[n] = item;
                for (i = 0; i < n + 1; i++) {
                    u8 *p = &slots[i];

                    switch ((s16)Item_GetCombineKind(weapon, *p)) {
                    case 1:
                    case 7:
                    case 0xC:
                    case 0x16:
                        if (count < gRoomItems[*p].count) {
                            count = gRoomItems[*p].count;
                            best = *p;
                        }
                        break;
                    }
                }
                if (best > 0) {
                    *ammo = weapon;
                    *at = best;
                    return 2;
                }
            }
        }
    }
    return 0;
}
#endif

/* Gives back the number it is given. It does nothing in the game: it is here only so the item's owner is read at
   the same moment as in the original (acquire_or_replace_single_inventory_item uses it).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline u16 Identity_U16(u16 v) { return v; }

/* Who did it, as the event log's third value: the character, and in File 2 the character's model with it. */
#ifdef VERSION_F2
#define LOG_WHO(o) ((u16)((((o)->character & 0xF) << 12) | ((o)->npcModel & 0xFFF)))
#else
#define LOG_WHO(o) ((o)->character)
#endif

/* The partner takes an item: picks it up (at 0), or swaps it for its own item at. You see the partner pick the item up
   off the floor or take it from the player. Called by apply_inventory_admission. Answers 1 when it took the item.
   When someone held it, that player lets go of it, the partner's item-event marks (itemEvents: 1 taken, 4 swapped)
   note it for the other players online, and the event log counts it.
   Written this way so it rebuilds the original exactly; the game plays the same. Code note: the answer is a
   one-byte number, the owner is read first through Identity_U16, and the log is handed a two-byte number, as in the
   original.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s8 acquire_or_replace_single_inventory_item(DrawObjFull *obj, u8 item, u8 at) {
    s8 r = 0;
    u16 own = Identity_U16(gRoomItems[item].owner);
    DrawObjFull *p;
    u8 k;

    /* Pick it up. When a player held it, that player lets go; this machine logs it (event 10, taken). */
    if (at == 0) {
        if ((s8)ItemSlot_PickUp(item, obj->kind) == 1) {
            Char_AddItem(obj, item);
            if (own != 0) {
                p = &gPlayers[own - 1];
                Char_LetGoOfItem(p, item);
                Char_TidyItems(p);
                if (is_locally_controlled_actor(p) == 1) {
                    gItemsTakenCount[0]++;
                    Log_EventRecordWithValues(10, gRoomItems[item].itemId, LOG_WHO(obj));
                }
            }
            r = 1;
            obj->itemEvents |= 1;
            obj->itemA = item;
            obj->itemB = own;
        }
    /* Swap: put away its own item at (empty-handed when that was in hand). */
    } else {
        if (obj->handItem == at) {
            obj->handItem = 0;
            obj->weaponKind = 0;
        }
        ItemSlot_PutAway(at);
        /* From the floor: at goes down, the new item goes where at was (Yoko: her slots or her backpack). */
        if (own == 0) {
            if ((s8)Item_SwapHeldWithRoomItem(item, at) == 1) {
                if (obj->character == CHARACTER_YOKO) {
                    k = Char_GetItemPlace(obj, at);
                    Char_LetGoOfItem(obj, at);
                    if (k & 0x80) {
                        Char_AddExtraItem(obj, item);
                    } else {
                        Char_AddItem(obj, item);
                    }
                } else {
                    Char_LetGoOfItem(obj, at);
                    Char_AddItem(obj, item);
                }
                r = 1;
            }
        /* From a player: the two swap hands, logged as taken (10) and given (11). */
        } else if ((s8)ItemSlot_SwapContents(item, at) == 1) {
            r = 1;
            obj->itemEvents |= 4;
            obj->itemA = item;
            obj->itemB = at;
            obj->itemHolder = own;
            if (is_locally_controlled_actor(&gPlayers[own - 1]) == 1) {
                gItemsTakenCount[0]++;
                Log_EventRecordWithValues(10, gRoomItems[at].itemId, LOG_WHO(obj));
                gItemsGivenCount[0]++;
                Log_EventRecordWithValues(11, gRoomItems[item].itemId, LOG_WHO(obj));
            }
        }
    }
    return r;
}

/* Carries out the way of taking an item that was chosen before. Runs once when the partner reaches the item (moving
   step 4). The way (`how`, the number classify_item_capacity_or_combine chose): 1 pick it up; 2 swap it for its own
   item `at`; 3 put it into Yoko's extra slots; 4 combine it with item `at`. Then both items are freed for others to
   take, and the partner's items are tidied when it got one. Answers 1 when it took the item.
   How the games differ: File 2 does nothing while the partner has flag 0x2000000.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 apply_inventory_admission(DrawObjFull *obj, u8 item, u8 at, s8 how) {
    s32 r = 0;

#ifdef VERSION_F2   /* File 2: not with flag 0x2000000 */
    if (obj->flags & 0x2000000) {
        return 0;
    }
#endif
    if (item == 0) {
        return 0;
    }
    /* Take it the way that was chosen. */
    switch (how) {
    case 1:
        r = (s8)acquire_or_replace_single_inventory_item(obj, item, 0);
        break;
    case 2:
        r = (s8)acquire_or_replace_single_inventory_item(obj, item, at);
        break;
    case 3:
        r = (s8)acquire_char6_extra_item(obj, item, at);
        break;
    case 4:
        r = (s8)combine_item_with_partner(obj, item, at);
        break;
    }
    /* Free both items for others to claim again (0xFF: no one). */
    if (item != 0) {
        ItemSlot_Release(item, 0xFF);
    }
    if (at != 0) {
        ItemSlot_Release(at, 0xFF);
    }
    /* It got one: tidy its items. */
    if ((s8)r != 0) {
#ifdef VERSION_F2
        Char_TidyItems(obj);
#else
        single_inventory_refresh_main_thunk(obj);
#endif
    }
    return r;
}

/* Whether the partner should load the weapon in its hand now. You see the partner reload. Called by
   Partner_ServiceInventoryEvents (request 8). With no dangerous enemy, it loads when it carries rounds for the weapon
   (Partner_FindReloadItem). With one, only when the rounds left are at or under its character's number
   (gPartnerReloadBelow) and the enemy is farther than its character's keep-away distance (gPartnerKeepRange, 200 to
   500 game units). Answers 1 and writes the weapon to *item and the rounds to *at; else 0.
   How the games differ: File 2 does nothing while the partner has flag 0x2000000 or its File 2 mark 8 (at 0x10BA),
   and first loads with the rounds already given in *at when they fit the weapon.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 select_item_partner_action(DrawObjFull *obj, u8 *item, u8 *at) {
    s32 r = 0;
    u8 a;

#ifdef VERSION_F2
    if (obj->flags & 0x2000000) {
        return 0;
    }
    if (obj->f2_unk10BA & 8) {
        return 0;
    }
    if (*at != 0 && Item_GetCombineKind(obj->handItem, *at)) {
        *item = obj->handItem;
        return 1;
    }
#endif
    /* No dangerous enemy (0xFF): load whenever it has rounds for the weapon in hand. */
    if ((u8)obj->dangerEnemy == 0xFF) {
        if (obj->handItem != 0) {
            a = Partner_FindReloadItem(obj, obj->handItem);
            if (a != 0) {
                r = 1;
                *item = obj->handItem;
                *at = a;
            }
        }
    /* An enemy near: load only when few rounds are left and the enemy is beyond its keep-away distance. */
    } else {
        if (obj->handItem == 0) {
            return 0;
        }
        a = Partner_FindReloadItem(obj, obj->handItem);
        if (a != 0 && gRoomItems[obj->handItem].count <= gPartnerReloadBelow[obj->character]) {
            if (!(gPlayerRelations[obj->kind][(u8)obj->dangerEnemy].dist <= gPartnerKeepRange[obj->character])) {
                *item = obj->handItem;
                r = 1;
                *at = a;
            }
        }
    }
    return r;
}

#ifdef VERSION_F2
/* The partner's item requests: whether to pick up, change weapon, reload or look over its items now. You see the
   partner start one of those goals. Called by the goals and fight plans that set requests (inventoryEvents, a number
   whose yes-or-no bits are the requests) when the partner should think about its items. Each request is taken once,
   in this order:
     0x20 an item of its own (the item kept at f2_unk10B6) to deal with: func_007E74C0 (the item judge below) says
          what, which becomes request 4, 8 or 0x10 and an ad-lib (situation 15 when nothing, else 137);
     4    change weapon (goal 8): at once after request 0x20, which also starts a wait of 100 to 130 seconds (the
          weapon-change wait at f2_unk10B8); otherwise only once that wait is over and Partner_ChooseWeapon picks one;
     8    load the weapon in hand (goal 9) when select_item_partner_action says so;
     1    pick up an item (goal 7): from the room's item spots, or, off screen, where it waits;
     2    look over its items (service_inventory_auto_actions: heal, cure);
     0x10 use the item File 2's goal 16 plays (run_partner_step_0b).
   The goal requests need the partner in its normal action (action 1: not hurt, held or dying) and not dying (status
   bit 8). Answers 1 when a goal started; nothing while Partner_IsBusy (it clears every request).
   Name: worked out from what it does.
   How the games differ: File 1 has no requests 0x10 and 0x20 or the wait, and takes them in the order 1, 2, 4, 8.
   Games: File 2 only.
   Versions: Japanese. */
s32 Partner_ServiceInventoryEvents(DrawObjFull *obj) {
    s32 busy = 0;
    u8 with = 0;
    u32 say = 0;
    Zone *found;

    if (Partner_IsBusy(obj)) {
        busy = 1;
    }
    if (busy) {
        obj->inventoryEvents = 0;
        return 0;
    }
    /* Request 0x40 keeps itemPlace for this frame; without it itemPlace is cleared. */
    if (obj->inventoryEvents & 0x40) {
        obj->inventoryEvents &= ~0x40;
    } else {
        obj->itemPlace = 0;
    }
    /* Request 0x20: what to do with its own item. */
    if (obj->inventoryEvents & 0x20) {
        if (Char_GetItemPlace(obj, obj->f2_unk10B6) != 0xFF) {
            switch ((s8)func_007E74C0(obj, obj->f2_unk10B6, &with)) {
            case 0:
            default:
                obj->inventoryEvents &= ~0x20;
                say = 0xF;
                break;
            case 1:
                obj->inventoryEvents &= ~0x20;
                say = 0x89;
                break;
            case 2:
                obj->inventoryEvents |= 4;
                say = 0x89;
                obj->wantItem = obj->f2_unk10B6;
                break;
            case 3:
                obj->inventoryEvents = 8;
                say = 0x89;
                obj->wantItem = with;
                obj->itemPlace = obj->f2_unk10B6;
                break;
            case 4:
                obj->inventoryEvents &= ~0x20;
                say = 0x89;
                break;
            case 5:
                obj->inventoryEvents = 0x10;
                say = 0x89;
                obj->wantItem = obj->f2_unk10B6;
                break;
            case 6:
                obj->inventoryEvents = 0x6C;
                say = 0x89;
                obj->wantItem = with;
                obj->itemPlace = obj->f2_unk10B6;
                break;
            }
        }
        Partner_QueueAdLib(obj, say);
    }
    /* Request 4: change weapon. The wait is in 60ths of a second (halved at half rate): 6000 to 7799, 100 to 130
       seconds. */
    if (obj->inventoryEvents & 4) {
        obj->inventoryEvents &= ~4;
        if (!(obj->status & 8) && obj->act[0] == 1) {
            if (obj->inventoryEvents & 0x20) {
                obj->inventoryEvents &= ~0x20;
                obj->f2_unk10B8 = gOptions.halfRate ? (s32)((u16)random_number(1) % 0x708 + 0x1770) / 2
                                                    : (u16)random_number(1) % 0x708 + 0x1770;
                Partner_SetGoal(obj, 8);
                return 1;
            }
            if (obj->f2_unk10B8 == 0 && (s8)Partner_ChooseWeapon(obj, &obj->wantItem)) {
                obj->inventoryEvents &= ~0x20;
                Partner_SetGoal(obj, 8);
                return 1;
            }
        }
    }
    /* Request 8: load the weapon in hand. */
    if (obj->inventoryEvents & 8) {
        obj->inventoryEvents &= ~8;
        if (!(obj->status & 8) && obj->act[0] == 1 && (s8)select_item_partner_action(obj, &obj->wantItem,
                &obj->itemPlace)) {
            Partner_SetGoal(obj, 9);
            return 1;
        }
    }
    /* Request 1: pick up an item, in the room on screen or off screen (the off-screen mark unk105B). */
    if (obj->inventoryEvents & 1) {
        obj->inventoryEvents &= ~1;
        if (!(obj->status & 8) && obj->act[0] == 1) {
            if (obj->unk105B == 0) {
                obj->itemFound = Partner_FindItemInZones(obj, D_0084E0A0, D_0023C264, &found,
                        &obj->itemPlace);
                if (obj->itemFound) {
                    obj->wantItem = found->u.id;
                    Partner_SetGoal(obj, 7);
                    return 1;
                }
            } else {
                select_nearby_unclaimed_room_record(obj);
                if (obj->itemFound) {
                    Partner_SetGoal(obj, 7);
                    return 1;
                }
            }
        }
    }
    /* Request 2: look over its items. */
    if (obj->inventoryEvents & 2) {
        obj->inventoryEvents &= ~2;
        if (obj->act[0] == 1) {
            service_inventory_auto_actions(obj);
        }
    }
    /* Request 0x10: goal 16. */
    if (obj->inventoryEvents & 0x10) {
        obj->inventoryEvents &= ~0x10;
        if (!(obj->status & 8) && obj->act[0] == 1) {
            Partner_SetGoal(obj, 0x10);
            return 1;
        }
    }
    return 0;
}
#else
/* The partner's item requests: whether to pick up, look over its items, change weapon or reload now. You see the
   partner start one of those goals. Called by the goals and fight plans that set requests (inventoryEvents). Each
   request bit is taken once, in this order: 1 pick up an item (goal 7), 2 look over its items
   (service_inventory_auto_actions), 4 change weapon (goal 8, when Partner_ChooseWeapon picks one), 8 load the weapon
   in hand (goal 9, when select_item_partner_action says so). The goal requests need the partner in its normal
   action (action 1: not hurt, held or dying) and not dying (status bit 8). Answers 1 when a goal started; nothing
   while Partner_IsBusy (it clears every request).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Partner_ServiceInventoryEvents(DrawObjFull *obj) {
    s32 busy = 0;
    Zone *found;

    if (Partner_IsBusy(obj)) {
        busy = 1;
    }
    if (busy) {
        obj->inventoryEvents = 0;
        return 0;
    }
    /* Request 1: pick up an item, in the room on screen or off screen (the off-screen mark unk105B). */
    if (obj->inventoryEvents & 1) {
        obj->inventoryEvents &= ~1;
        if (!(obj->status & 8) && obj->act[0] == 1) {
            if (obj->unk105B == 0) {
                obj->itemFound = Partner_FindItemInZones(obj, D_0084E0A0, D_0023C264, &found,
                        &obj->itemPlace);
                if (obj->itemFound) {
                    obj->wantItem = found->u.id;
                    Partner_SetGoal(obj, 7);
                    return 1;
                }
            } else {
                select_nearby_unclaimed_room_record(obj);
                if (obj->itemFound) {
                    Partner_SetGoal(obj, 7);
                    return 1;
                }
            }
        }
    }
    /* Request 2: look over its items. */
    if (obj->inventoryEvents & 2) {
        obj->inventoryEvents &= ~2;
        if (obj->act[0] == 1) {
            service_inventory_auto_actions(obj);
        }
    }
    /* Request 4: change weapon. */
    if (obj->inventoryEvents & 4) {
        obj->inventoryEvents &= ~4;
        if (!(obj->status & 8) && obj->act[0] == 1 && (s8)Partner_ChooseWeapon(obj,
                (u8 *)&obj->wantItem)) {
            Partner_SetGoal(obj, 8);
            return 1;
        }
    }
    /* Request 8: load the weapon in hand. */
    if (obj->inventoryEvents & 8) {
        obj->inventoryEvents &= ~8;
        if (!(obj->status & 8) && obj->act[0] == 1 && (s8)select_item_partner_action(obj, (u8 *)&obj->wantItem,
                &obj->itemPlace)) {
            Partner_SetGoal(obj, 9);
            return 1;
        }
    }
    return 0;
}
#endif

/* Goal 7: pick up an item. You see the partner walk to an item and pick it up. Runs every frame while the goal is on.
   The first frame starts moving step 4 (pick up). When that step ends, the partner looks at its requests again
   (Partner_ServiceInventoryEvents) and, with none to start, ends the goal. Answers 1 when a request started a new goal.
   The name is older than what the code shows: it picks up, it does not use.
   How the games differ: File 2 also queues ad-lib 0x10 when the step ends.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_GoalUseItemA(DrawObjFull *obj) {
    if (obj->thinkStep[0] == 0) {
        obj->thinkStep[0]++;
        Partner_SetAction(obj, 4);
    }
    /* The moving step has ended: start another request, or end the goal. */
    if (obj->aiStep == 0) {
#ifdef VERSION_F2
        Partner_QueueAdLib(obj, 0x10);
#endif
        if (obj->inventoryEvents != 0 && Partner_ServiceInventoryEvents(obj) != 0) {
            return 1;
        }
        Partner_SetGoal(obj, 0);
    }
    return 0;
}

/* Goal 8: change to the weapon Partner_ChooseWeapon picked. The same as goal 7 (Partner_GoalUseItemA) but it starts
   moving step 5 (use the item; using a weapon takes it in hand). Runs every frame while the goal is on.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 run_single_actor_goal_eight_action_five(DrawObjFull *obj) {
    if (obj->thinkStep[0] == 0) {
        obj->thinkStep[0]++;
        Partner_SetAction(obj, 5);
    }
    if (obj->aiStep == 0) {
        if (obj->inventoryEvents != 0 && Partner_ServiceInventoryEvents(obj) != 0) {
            return 1;
        }
        Partner_SetGoal(obj, 0);
    }
    return 0;
}

/* Goal 9: load the weapon in hand. The same as goal 7 (Partner_GoalUseItemA) but it starts moving step 6 (combine
   the rounds with the weapon). Runs every frame while the goal is on.
   How the games differ: File 2 also queues ad-lib 0x11 when the step ends.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 run_single_actor_goal_nine_action_six(DrawObjFull *obj) {
    if (obj->thinkStep[0] == 0) {
        obj->thinkStep[0]++;
        Partner_SetAction(obj, 6);
    }
    if (obj->aiStep == 0) {
#ifdef VERSION_F2
        Partner_QueueAdLib(obj, 0x11);
#endif
        if (obj->inventoryEvents != 0 && Partner_ServiceInventoryEvents(obj) != 0) {
            return 1;
        }
        Partner_SetGoal(obj, 0);
    }
    return 0;
}

/* Moving step 4 in the room on screen: pick up the item. You see the partner bend down and take it. Runs every
   frame while step 4 is on.
     part 0: ask the partner to start picking up wantItem (Char_StartPickUp) every frame until it does (motion kind 9);
             when it cannot (the item is gone, or it is too busy), the step ends;
     part 1: wait until the pick-up motion ends, then end the step.
   Every frame it also turns the step's wishes into stick and buttons (apply_actor_steering_flags).
   Name: worked out from what it does (first given by a fan's label list; its number, 669340, is left over from that
   list and is no address in either game).
   Games: Both games.
   Versions: Japanese. */
void run_single_actor_request_669340(DrawObjFull *obj) {
    switch (obj->moveSubStep[0]) {
    case 0:
        if (Char_StartPickUp(obj, obj->wantItem) != 0) {
            Partner_SetAction(obj, 0);
            return;
        }
        if (obj->motionKind == 9) {
            obj->moveSubStep[0]++;
        }
        break;
    case 1:
        if (obj->motionKind != 9) {
            Partner_SetAction(obj, 0);
        }
        break;
    }
    apply_actor_steering_flags(obj, -1);
}

/* Moving step 4 while the partner is in a room off screen: it takes the item at once (apply_inventory_admission), and
   the step ends on the next frame. No one sees it.
   Name: worked out from what it does (first given by a fan's label list; its number, 824120, is left over from that
   list and is no address in either game).
   Games: Both games.
   Versions: Japanese. */
void run_single_off_room_request_824120(DrawObjFull *obj) {
    switch (obj->moveSubStep[0]) {
    case 0:
        obj->moveSubStep[0]++;
        apply_inventory_admission(obj, obj->wantItem, obj->itemPlace, obj->itemFound);
        break;
    case 1:
        Partner_SetAction(obj, 0);
        break;
    }
}

/* Finds an item lying where the partner waits, for a partner in a room off screen (it has no real position there, so
   it uses its waiting place, waitPlace). The item must be on the floor of that room, free, within 50 game units across
   and from 180 game units below to 20 above the place's height. It notes the first one found (wantItem) and how it
   would take it (the way in itemFound and the slot in itemPlace, from admit_single_inventory_item); itemFound stays
   0 when there is none.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void select_nearby_unclaimed_room_record(DrawObjFull *obj) {
    Vec3 pos;
    Vec3 stand;
    Vec3 at;
    f32 dy;
    s32 i;
    ItemSlot *s = gRoomItems;

    copy_single_room_node_xyz(&pos.x, obj->room, obj->waitPlace);
    stand = pos;
    stand.y = 0;
    obj->itemFound = 0;
    for (i = 0; i < 256; i++, s++) {
        /* An item of that room that is in use, can be taken (its "takeable" mark, 1) and free; within 50 across and
           the height band. */
        if (s->active != 0 && (u8)s->room == obj->room && (s->flags & 1) && (u16)s->owner == 0) {
            at = *(Vec3 *)s->pos;
            at.y = 0;
            if (flvecCalcDistance(&stand.x, &at.x) <= 50.0f) {
                dy = 20.0f + (pos.y - s->pos[1]);
                if (dy <= 200.0f && dy >= 0.0f) {
                    obj->wantItem = s->index;
                    obj->itemFound = admit_single_inventory_item(obj, (u8)obj->wantItem, &obj->itemPlace);
                    break;
                }
            }
        }
    }
}

/* Whether the partner can take one room item, and how. The item must be in use and can be taken (its "takeable"
   mark, 1); a free one must lie in the partner's room and not be closed to partners (its "partners leave it" byte,
   info byte 0x16); one that someone holds needs the partner in the room the game shows. Then the answer is
   classify_item_capacity_or_combine's (when that is 2, "give one up", plan_single_inventory_keep_or_replace's); where
   it goes is written to *at. 0 when it cannot. Called when the partner looks at an item it could take.
   How the games differ: File 2 does nothing while the partner has flag 0x2000000 or its File 2 mark 2 (at 0x10BA).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 admit_single_inventory_item(DrawObjFull *obj, u8 item, u8 *at) {
    ItemSlot *it;
    s32 r;

    *at = 0;
#ifdef VERSION_F2
    if (obj->flags & 0x2000000) {
        return 0;
    }
    if (obj->f2_unk10BA & 1) {
        return 0;
    }
#endif
    if (item == 0) {
        return 0;
    }
    /* In use and takeable; a free one in its room and open to partners; a held one only in the room on screen. */
    it = &gRoomItems[item];
    if (!it->active || !(it->flags & 1)) {
        return 0;
    }
    if ((u16)it->owner == 0) {
        if ((u8)it->room != (u8)obj->room) {
            return 0;
        }
        if (((u8 *)ItemSlot_GetInfo(item))[0x16] != 0) {
            return 0;
        }
    } else if (obj->room != gOptions.room) {
        return 0;
    }
    if (!Item_CanTake(obj->kind, item)) {
        return 0;
    }
    /* How it fits; 2, "give one up", asks which one. */
    r = (s8)classify_item_capacity_or_combine(obj, item, at);
    if (r != 0 && r == 2) {
        r = (s8)plan_single_inventory_keep_or_replace(obj, item, at);
    }
    return r;
}

/* Yoko takes an item into her extra slots (her backpack). When a player held it, that player lets go of it; the
   partner's item-event mark 1 ("taken", in itemEvents) notes it for the others online, and the event log counts it.
   Called by acquire_or_replace_single_inventory_item. Answers 1 when she took it;
   0 for any other character or when the pick-up fails.
   How the games differ: File 2's event log notes the character and its model together.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 acquire_char6_extra_item(DrawObjFull *obj, u8 item, u8 at) {
    s32 r = 0;
    u16 own;
    DrawObjFull *p;
    s32 kind;

    if (obj->character != CHARACTER_YOKO) {
        return 0;
    }
    own = gRoomItems[item].owner;
    /* Written this way so it rebuilds the original exactly; the game plays the same. Code note: the character's
       number is read before the call and `own` is used again for the last call, as the original does. */
    kind = obj->kind;
    /* Pick it up into the backpack; a player who held it lets go (logged as event 10 on that player's machine). */
    if ((s8)ItemSlot_PickUp(item, kind) == 1) {
        Char_AddExtraItem(obj, item);
        if (own != 0) {
            p = &gPlayers[own - 1];
            Char_LetGoOfItem(p, item);
            Char_TidyItems(p);
            obj->itemEvents |= 1;
            obj->itemA = item;
            obj->itemB = own;
            if (is_locally_controlled_actor(p) == 1) {
                gItemsTakenCount[0]++;
#ifdef VERSION_F2   /* File 2 notes the character and model */
                Log_EventRecordWithValues(10, gRoomItems[item].itemId,
                        (u16)((obj->character & 0xF) << 12 | (obj->npcModel
                        & 0xFFF)));
#else
                own = obj->character;
                Log_EventRecordWithValues(10, gRoomItems[item].itemId, own);
#endif
            }
        }
        r = 1;
    }
    return r;
}

#ifdef VERSION_F2
/* Written this way so it rebuilds the original exactly; the game plays the same. Code note: this file hands the
   item over as a byte, uncut, as the original's calls do; the function's own definition (inventory_10_f2.c) takes a
   full number. A lead ruling allows this one mismatch. */
s8 Item_UseOnCharacter(u8 slot, DrawObjFull *o);

/* What the partner does with one of its own items (f2_unk10B6) when request 0x20 asks about it. Called by File 2's
   Partner_ServiceInventoryEvents, which turns the answer into a new request and an ad-lib. The other item is
   written to *out. Answers:
     0 nothing;    1 it used the item, or combined it with another of its own, there and then;
     2 it takes the weapon in hand;    3 it should combine the item with *out, which is in its hand;
     4 an item with item flag 0x10;    5 it used a scenario item (item numbers 0xA0, 0x2B02, 0x2CF4: items the
       scenario gives) on itself;
     6 it should combine the item with *out, which it carries but does not hold.
   Nothing while the partner has flag 0x2000000 or its File 2 mark 0x80 (at 0x10BA).
   Games: File 2 only.
   Versions: Japanese. */
s8 func_007E74C0(DrawObjFull *o, u8 item, u8 *out) {
    s8 r = 0;
    s8 found = 0;
    u8 pick = 0;
    u8 slots[8];
    s16 count;
    u16 id;
    s32 n;
    s32 i;
    s16 kind;
    s16 best;
    s16 best2;
    s16 low;
    s16 low2;

    if (o->flags & 0x2000000) {
        return 0;
    }
    if (o->unk10BA & 0x80) {
        return 0;
    }
    if (item == 0) {
        return 0;
    }
    count = gRoomItems[item].count;
    id = gRoomItems[item].itemId;
    /* Rounds: top up a stack it carries (combine kinds 2 and 23: combine it later, answer 3 or 6), or else join one
       there and then (combine kind 14, answer 1). */
    if (ItemSlot_TestFlags(item, 2)) {
        ItemSlot *e;
        u8 *p;

        best = -1;
        best2 = -1;
        n = flatten_single_actor_carried_item_ids(o, slots, 8);
        for (i = 0; i < n; i++) {
            if (slots[i] != 0 && slots[i] != item) {
                /* Written this way so it rebuilds the original exactly; the game plays the same. Code note: set only
                   once the slot is known to hold another item, as the original does. */
                p = &slots[i];
                e = &gRoomItems[*p];
                if (e != NULL && e->active != 0 && ItemSlot_TestFlags(*p, 0xC01)) {
                    if (e->count < (s16)ItemSlot_GetFullCount(*p)) {
                        kind = Item_GetCombineKind(item, *p);
                        if ((kind == 2 || kind == 0x17) && e->count > best) {
                            *out = *p;
                            best = e->count;
                            if (o->handItem != *p) {
                                r = 6;
                            } else {
                                r = 3;
                            }
                            found = 1;
                        } else if (found == 0 && kind == 0xE && best2 < e->count) {
                            best2 = e->count;
                            r = 1;
                            pick = *p;
                        }
                    }
                }
            }
        }
        if (r == 1) {
            combine_inventory_pair(o, item, pick);
        }
    /* Items with item flags 0x400 or 0x800 (ammunition marks): join it with the one of its items (item flag 1 or 2:
       a weapon or ammunition) with the fewest left (combine kind 13, answer 1), or else combine later (combine kind
       11, answer 3 or 6). */
    } else if (ItemSlot_TestFlags(item, 0xC00)) {
        u8 *p;
        ItemSlot *e;

        low = 0x100;
        low2 = 0x100;
        n = flatten_single_actor_carried_item_ids(o, slots, 8);
        for (i = 0; i < n; i++) {
            p = &slots[i];
            if (*p != 0 && *p != item) {
                e = &gRoomItems[*p];
                if (e != NULL && e->active != 0 && ItemSlot_TestFlags(*p, 3)) {
                    kind = Item_GetCombineKind(item, *p);
                    if (kind == 0xD && count < (s16)ItemSlot_GetFullCount(item) && e->count < low) {
                        r = 1;
                        low = e->count;
                        found = 1;
                        pick = *p;
                    } else if (found == 0 && kind == 0xB && e->count < low2) {
                        *out = *p;
                        low2 = e->count;
                        if (o->handItem != *p) {
                            r = 6;
                        } else {
                            r = 3;
                        }
                    }
                }
            }
        }
        if (r == 1) {
            combine_inventory_pair(o, item, pick);
        }
    /* A scenario item: use it (0x2CF4 only once the room's world flag, number room + 0x40, is set). */
    } else if (id == 0x2CF4 || id == 0x2B02 || id == 0xA0) {
        if (id == 0x2CF4 && !(gWorldState.flags[(o->room + 0x40) >> 5] & (1 << ((o->room + 0x40) & 0x1F)))) {
            return 0;
        }
        if (Item_UseOnCharacter(item, o) == 2) {
            r = 5;
            Char_TakeOutItem(o, item);
        }
    /* Recovery Medicine, Hemostat, Antidote, Antivirus: combine with what pick_partner_item_for_request picks, or else
       use it. */
    } else if ((u32)(id - 0x136) <= 1 || id == 0x13A || id == 0x13C) {
        if ((u8)pick_partner_item_for_request(o, item, &pick) == 0) {
            switch (Item_UseOnCharacter(item, o)) {
            case 1:
            case 3:
                r = 1;
                break;
            case 2:
                r = 1;
                Char_TakeOutItem(o, item);
                break;
            }
        } else {
            *out = pick;
            if (o->handItem != pick) {
                r = 6;
            } else {
                r = 3;
            }
        }
    /* Not a weapon (or the First Aid Spray, the Lighter): use it. */
    } else if ((s8)ItemSlot_GetWeapon(item) == 0 || id == 0x135 || id == 0x1C2) {
        switch (Item_UseOnCharacter(item, o)) {
        case 1:
        case 3:
            r = 1;
            break;
        case 2:
            r = 1;
            Char_TakeOutItem(o, item);
            break;
        }
    /* A weapon with rounds left: take it in hand (2), but never the Mine Detector or the Detonator Switch. */
    } else if (ItemSlot_TestFlags(item, 1) && count > 0) {
        if (id == 0x13) {
            return 0;
        }
        if (id == 0x6C) {
            return 0;
        }
        if (o->handItem != item) {
            r = 2;
        }
    } else if (ItemSlot_TestFlags(item, 0x10)) {
        r = 4;
    }
    Char_TidyItems(o);
    return r;
}
#endif
