// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > using_items.c */
/* SINGLE.BIN, the computer-controlled partners offline: what a partner does with the items it carries. You see a
   partner mix herbs, use a herb or medicine on itself, load its gun and take a weapon in hand.

   How it fits together: item request 2 (inventoryEvents, see picking_up_items.c) runs
   service_inventory_auto_actions, which mixes and joins items, then cures and heals. Goals 8 and 9 (change weapon,
   reload) run moving steps 5 and 6: on screen Partner_StepUseItem and Partner_StepCombineItem play the motions;
   while the partner is in a room off screen, Partner_StepEquipItem and Partner_StepReload do the same at once.

   Items are named by their number in the room's item list (gRoomItems); a partner carries four (obj->items), and Yoko
   has four more in her backpack (extraItems). Health shares are percentages of the maximum health.
   Each character's medicine rules (D_0083A1B0) hold three numbers: the virus level at which it takes a virus
   medicine, the health share at which it heals, and yes-or-no marks (1: look through the poison cures from the last,
   2: the virus medicines from the last, 4: the healing items from the last). The character flag 0x2000000 (the
   "items dropped" mark, which Char_DropHeldItems puts on when a character lets go of everything it carries) and the
   File 2 marks at 0x10BA stop some of this; what puts the File 2 marks on is not known yet.

   Games: Both games.
   Versions: Japanese. */
#include "partner_ai.h"
#include "game_items_inventory_decls.h"
#include "game_partner_ai_decls.h"
#include "game_player_decls.h"
#include "using_items_decls.h"
#include "enums/character.h"
#include "enums/item_id.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"
s32 Item_UseOne(u8 item, DrawObjFull *obj);

void combine_char_specific_items(DrawObjFull *obj);

typedef struct {
#ifdef VERSION_F2
    u16 v[2];
#define HEAL_IDS 2
#else
    u16 v[3];
#define HEAL_IDS 3
#endif
} HealIds;

#ifdef VERSION_F2
/* File 2: the two virus medicines (Antivirus Large 0x13D, Antivirus 0x13C), best first. File 2's assembly has a
   D_0023B990 elsewhere. */
extern HealIds D_0024AB5C;
#define HEAL_LIST D_0024AB5C
#else
/* File 1: the three items that lower the virus (Antivirus Large 0x13D, Antivirus 0x13C, Red Herb 0x12E), best first. */
extern HealIds D_0023B990;
#define HEAL_LIST D_0023B990
#endif

s8 should_stop_item_partner_action(DrawObjFull *obj);

/* Which of the partner's items is of kind id (an item id such as ITEM_GREEN_HERB): answers that item's number in the
   room's item list, or 0 when it carries none. Used by every item rule in this folder.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
u8 find_single_carried_item_id_by_type(DrawObjFull *obj, u16 id) {
    s32 i;
    u8 k;
    u8 r = 0;

    /* Yoko also has her backpack: Char_FindItemSlot looks there too. */
    if (obj->character == CHARACTER_YOKO) {
        r = Char_FindItemSlot(obj, id);
    } else {
        /* Everyone else: the first of the four items of that kind. */
        for (i = 0; i < 4; i++) {
            k = obj->items[i];
            if (k != 0 && id == gRoomItems[k].itemId) {
                r = k;
                break;
            }
        }
    }
    return r;
}

/* Combines two of the partner's items, a and b (Item_Combine), as a player does in the item menu: you see a herb mixed
   into another, or two stacks joined. The one used up leaves the partner (Char_LetGoOfItem). Answers Item_Combine's
   number: 0 nothing, 2 a was used up, 3 b was used up.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 combine_inventory_pair(DrawObjFull *obj, u8 a, u8 b) {
    s32 r;

    /* An item cannot combine with itself. */
    if (a == b) {
        return 0;
    }
    r = (s8)Item_Combine(a, b);
    if (r == 2) {
        Char_LetGoOfItem(obj, a);
    } else if (r == 3) {
        Char_LetGoOfItem(obj, b);
    }
    return r;
}

/* Writes the partner's items (Yoko's backpack items too) one after another into the list `slots`, with no gaps,
   after first clearing the first `max` entries of that list; answers how many. Used by the item rules here and in
   picking_up_items.c whenever the partner looks through everything it carries (when it looks over its items, picks
   one up or chooses one to bring you).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
#ifdef VERSION_F2   /* File 2 clears the max slots first */
s32 flatten_single_actor_carried_item_ids(DrawObjFull *obj, u8 *slots, s32 max) {
    s32 n = 0;
    s32 i;

    if (max > 0) {
        memset(slots, 0, max);
    }
    /* The four items it carries, skipping empty places. */
    for (i = 0; i < 4; i++) {
        if (obj->items[i] != 0) {
            slots[n++] = obj->items[i];
        }
    }
    /* Yoko's four backpack items. */
    if (obj->character == CHARACTER_YOKO) {
        for (i = 0; i < 4; i++) {
            if (obj->extraItems[i + 1] != 0) {
                slots[n++] = obj->extraItems[i + 1];
            }
        }
    }
    return n;
}
#else
/* File 1's copy of the one above: the same list (into `slots`) and count, with no clearing first. Used by the item
   rules whenever the partner looks through everything it carries.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 flatten_single_actor_carried_item_ids(DrawObjFull *obj, u8 *slots) {
    s32 n = 0;
    s32 i;

    /* The four items it carries, skipping empty places. */
    for (i = 0; i < 4; i++) {
        if (obj->items[i] != 0) {
            slots[n++] = obj->items[i];
        }
    }
    /* Yoko's four backpack items. */
    if (obj->character == CHARACTER_YOKO) {
        for (i = 0; i < 4; i++) {
            if (obj->extraItems[i + 1] != 0) {
                slots[n++] = obj->extraItems[i + 1];
            }
        }
    }
    return n;
}
#endif

/* The partner mixes its herbs and joins its part-full stacks; you see its items change in its item list. Runs when it
   looks over its items (request 2, through service_inventory_combinations).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void combine_preferred_pairs_and_stacks(DrawObjFull *obj) {
    /* Five herb mixes, each a herb (the "from" list D_0083A228) put into another item (the "to" list D_0083A238): Red
       into Green+Blue, Blue into Green+Red, Green into Blue+Red, Red into Blue, Red into Green. */
    ItemIds5 from = D_0083A228;
    ItemIds5 to = D_0083A238;
    u8 slots[8];
    s32 i;
    s32 j;
    s32 n;
    u8 a;
    u8 b;
    s8 r;

    /* Step 1: each mix it has both items for. */
    for (i = 0; i < 5; i++) {
        a = find_single_carried_item_id_by_type(obj, from.v[i]);
        if (a != 0) {
            b = find_single_carried_item_id_by_type(obj, to.v[i]);
            if (b != 0) {
                combine_inventory_pair(obj, a, b);
            }
        }
    }
    /* Step 2: join two stacks that are not full (ammunition, for example) when they join as one stack (their combine
       kind is 3, "stack together"). Each item joins at most one other. */
#ifdef VERSION_F2
    n = flatten_single_actor_carried_item_ids(obj, slots, 8);
#else
    n = flatten_single_actor_carried_item_ids(obj, slots);
#endif
    for (i = 0; i < n; i++) {
        if (slots[i] == 0) {
            continue;
        }
        if (!(gRoomItems[slots[i]].count < (s16)ItemSlot_GetFullCount(slots[i]))) {
            continue;
        }
        for (j = i + 1; j < n; j++) {
            if (slots[j] == 0) {
                continue;
            }
            if (!(gRoomItems[slots[j]].count < (s16)ItemSlot_GetFullCount(slots[j]))) {
                continue;
            }
            if ((s16)Item_GetCombineKind(slots[i], slots[j]) != 3) {
                continue;
            }
            r = combine_inventory_pair(obj, slots[i], slots[j]);
            /* The stack used up is gone from the list. */
            switch (r) {
            case 2:
                slots[i] = 0;
                break;
            case 3:
                slots[j] = 0;
                break;
            }
            break;
        }
    }
}

/* The partner uses the item only its character has: George his Medical Set, David his Junk Parts, Cindy her herb
   bag. You see George make medicine, David mend a broken gun or build a weapon, Cindy mix her herbs. Runs when it
   looks over its items (request 2, through service_inventory_combinations).
     George: the Medical Set (item 0x195, his first extra place) with each carried item on his list (George's list,
       D_0083A248: Recovery Base, Blue Herb, Blue+Red, Green+Blue, Green+Green+Blue, Green+Red+Blue). He keeps the
       Blue Herb while poisoned (status bit 1) and the last three mixes while his health is under half.
     David: the Junk Parts (when he has any left) with a broken gun; then pairs of other items by their combine kind
       (the number for what two items make together): kind 17 always, 5 and 6 with an alcohol bottle, 9 and 10 when
       the first is the lighter or a newspaper bottle. The item in his hand stays out of the pairs.
     Cindy: a Green Herb and a Red Herb from her herb bag mixed, unless place 28 of her bag is in use.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2's David also mends item 0x2974 (a File 2 broken weapon), and first puts the battery
   with the iron pipe, else with the junk parts; for kinds 5 and 6 File 2 looks for the bottle on either side, File 1
   for the bottle or item 0x27A6 as the first.
   Written this way so it rebuilds the original exactly; the game plays the same. Code note: the pair steps count
   with their own counter (k), and File 1 reads the outer item again where it is tested, as the original does; the
   items' numbers are looked up where they are tested.
   Games: Both games.
   Versions: Japanese. */
void combine_char_specific_items(DrawObjFull *obj) {
#ifndef VERSION_F2
    u8 y;
#endif
    ItemIds6 ids;
    s32 j;
    s32 i;
    s32 k;
    u8 x;
    u8 a = 0;
    u8 b = 0;
    s32 ok;
#ifdef VERSION_F2
    s8 r;
#endif
    u8 *e;

    if (obj->character == CHARACTER_GEORGE) {
        /* George: only with the Medical Set in his first extra place. */
        ids = D_0083A248;
        if (gRoomItems[obj->extraItems[0]].itemId != 0x195) {
            return;
        }
        for (i = 0; i < 6; i++) {
            /* Keep the Blue Herb while poisoned. */
            if (i == 1 && (obj->status & 1)) {
                continue;
            }
            /* Keep the three healing mixes while his health is under half. */
            if (i >= 3 && obj->hp < obj->maxHp / 2) {
                continue;
            }
            for (j = 0; j < 4; j++) {
                x = obj->items[j];
                if (x != 0) {
                    b = x;
                    if (gRoomItems[x].itemId == ids.v[i]) {
                        a = obj->extraItems[0];
                        combine_inventory_pair(obj, a, x);
                    }
                }
            }
        }
    } else if (obj->character == CHARACTER_DAVID) {
#ifdef VERSION_F2
        /* David, File 2. Step 1: the Junk Parts mend each broken gun he carries. */
        a = Char_FindItemSlot(obj, ITEM_JUNK_PARTS);
        if (a != 0 && gRoomItems[a].count > 0) {
            for (j = 0; j < 4; j++) {
                b = obj->items[j];
                if (b == 0 || b == a) {
                    continue;
                }
                /* Written this way so it rebuilds the original exactly; the game plays the same. Code note: the two
                   broken guns 0x1C5 and 0x1C6 are tested as one range, as the original has it */
                if (gRoomItems[b].itemId == 0x1C8 || (u32)(gRoomItems[b].itemId - 0x1C5) <= 1
                    || gRoomItems[b].itemId == 0x2974) {
                    combine_inventory_pair(obj, a, b);
                }
            }
        }
        /* Step 2: the battery goes with the iron pipe; when that did nothing, with the junk parts. */
        x = Char_FindItemSlot(obj, ITEM_BATTERY);
        if (x != 0) {
            r = 0;
            b = Char_FindItemSlot(obj, ITEM_IRON_PIPE);
            if (b != 0) {
                r = combine_inventory_pair(obj, x, b);
            }
            if (r == 0) {
                b = Char_FindItemSlot(obj, ITEM_JUNK_PARTS);
                if (b != 0) {
                    combine_inventory_pair(obj, x, b);
                }
            }
        }
        /* Step 3: every pair of other items (not the one in his hand) whose combine kind is on his list. */
        for (j = 0; j < 4; j++) {
            a = obj->items[j];
            if (a == 0 || a == obj->handItem) {
                continue;
            }
            for (k = 0; k < 4; k++) {
                b = obj->items[k];
                if (b == 0 || b == a) {
                    continue;
                }
                ok = 0;
                switch ((s16)Item_GetCombineKind(a, b)) {
                case 0x11:
                    ok = 1;
                    break;
                case 5:
                case 6:
                    /* With an alcohol bottle (0x1C3) on either side. */
                    if (gRoomItems[a].itemId == 0x1C3 || gRoomItems[b].itemId == 0x1C3) {
                        ok = 1;
                    }
                    break;
                case 9:
                case 0xA:
                    /* When the first is the lighter (0x1C2) or a newspaper bottle (0x1C4). */
                    if (gRoomItems[a].itemId == 0x1C2 || gRoomItems[a].itemId == 0x1C4) {
                        ok = 1;
                    }
                    break;
                }
                if (ok) {
                    combine_inventory_pair(obj, a, b);
                }
            }
        }
#else
        /* David, File 1. Step 1: the Junk Parts mend each broken gun he carries (0x1C5, 0x1C8, 0x1C6). */
        a = Char_FindItemSlot(obj, ITEM_JUNK_PARTS);
        if (a != 0 && gRoomItems[a].count > 0) {
            for (i = 0; i < 4; i++) {
                x = obj->items[i];
                if (x != 0) {
                    b = x;
                    if (gRoomItems[x].itemId == 0x1C5 || gRoomItems[x].itemId == 0x1C8
                        || gRoomItems[x].itemId == 0x1C6) {
                        combine_inventory_pair(obj, a, x);
                    }
                }
            }
        }
        /* Step 2: every pair of other items (not the one in his hand) whose combine kind is on his list. */
        for (j = 0; j < 4; j++) {
            y = obj->items[j];
            if (y == 0 || y == obj->handItem) {
                continue;
            }
            a = obj->items[j];
            for (k = 0; k < 4; k++) {
                x = obj->items[k];
                if (x == 0 || x == y) {
                    continue;
                }
                b = x;
                ok = 0;
                switch ((s16)Item_GetCombineKind(a, x)) {
                case 0x11:
                    ok = 1;
                    break;
                case 5:
                case 6:
                    /* When the first is item 0x27A6 or an alcohol bottle (0x1C3). */
                    if (gRoomItems[a].itemId == 0x27A6 || gRoomItems[a].itemId == 0x1C3) {
                        ok = 1;
                    }
                    break;
                case 9:
                case 0xA:
                    /* When the first is the lighter (0x1C2) or a newspaper bottle (0x1C4). */
                    if (gRoomItems[a].itemId == 0x1C2 || gRoomItems[a].itemId == 0x1C4) {
                        ok = 1;
                    }
                    break;
                }
                if (ok) {
                    combine_inventory_pair(obj, a, x);
                }
            }
        }
#endif
    }
    if (obj->character == CHARACTER_CINDY) {
        /* Cindy: not while place 28 of her bag is in use. */
        e = obj->extraItems;
        if (obj->extraItems[0x1C] != 0) {
            return;
        }
        /* The first Green Herb (0x12C) in her bag's places 1 to 9 ... */
        for (i = 0; i < 9; i++) {
            x = e[i + 1];
            if (x != 0 && gRoomItems[x].itemId == 0x12C) {
                a = x;
                break;
            }
        }
        /* ... and the first Red Herb (0x12E) in places 19 to 27. */
        for (i = 0; i < 9; i++) {
            x = e[i + 0x13];
            if (x != 0 && gRoomItems[x].itemId == 0x12E) {
                b = x;
                break;
            }
        }
        /* Mix the two, then put her items in order. */
        if (a != 0 && b != 0) {
            combine_inventory_pair(obj, a, b);
            Char_TidyItems(obj);
        }
    }
}

/* The first pass of the partner looking over its items: herb mixes and stacks, then its character's own item. You
   see its items change in its item list. service_inventory_auto_actions runs it (item request 2).
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 then also loads the guns it carries (load_partner_carried_items).
   Games: Both games.
   Versions: Japanese. */
void service_inventory_combinations(DrawObjFull *obj) {
    if (obj != NULL) {
        combine_preferred_pairs_and_stacks(obj);
        combine_char_specific_items(obj);
#ifdef VERSION_F2
        load_partner_carried_items(obj);
#endif
    }
}

/* The second pass: the partner cures itself. You see it use a Hemostat when bleeding, a poison cure when poisoned,
   then a virus medicine when the virus is high. Each item used up leaves the partner. In order:
     - bleeding (status bit 2): the Hemostat;
     - poisoned (status bit 1): the first it has of the poison-cure list D_0083A258 (Green+Red+Blue,
       Green+Green+Blue, Green+Blue, Blue Herb, Blue+Red, Antidote); characters whose medicine rules have mark 1 look
       through the list from the last;
     - not when infected for good (character flag 0x1000): nothing more;
     - when no medicine already holds the virus back (the three medicine timers, virusHold1 to 3, all 0) and the
       virus gauge read by Player_GetVirusPercent (the player at this machine's, per cent) is at or over the
       character's level (its medicine rules' first number: Kevin 70, Mark 60, Jim 0 in File 1 and 25 in File 2,
       George 50, David 90, Alyssa 25, Yoko 90, Cindy 60): the first virus medicine it has (HEAL_LIST above; mark 2
       looks through the list from the last).
   Item request 2 runs it (service_inventory_auto_actions).
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 1 first uses a Daylight (0x138) when it has one, and then nothing more; File 2 has no
   Daylight, and its virus list has no Red Herb.
   Games: Both games.
   Versions: Japanese. */
void use_status_recovery_items(DrawObjFull *obj) {
    u8 k;
    s32 i;
    ItemIds6 cure;
    HealIds heal;

    /* Bleeding: the Hemostat. */
    if (obj->status & 2) {
        k = find_single_carried_item_id_by_type(obj, ITEM_HEMOSTAT);
        if (k != 0 && Item_UseOnCharacter(k, obj) == 2) {
            Char_TakeOutItem(obj, k);
        }
    }
    /* Poisoned: the first poison cure it carries. */
    if (obj->status & 1) {
        cure = D_0083A258;
        for (i = 0; i < 6; i++) {
            k = find_single_carried_item_id_by_type(obj, cure.v[D_0083A1B0[obj->character].flags & 1 ? 5 - i : i]);
            if (k != 0) {
                if (Item_UseOnCharacter(k, obj) == 2) {
                    Char_TakeOutItem(obj, k);
                }
                break;
            }
        }
    }
    /* Infected for good: no virus medicine helps. */
    if (obj->flags & 0x1000) {
        goto end;
    }
#ifndef VERSION_F2   /* File 2 has no item 0x138 */
    /* File 1: the Daylight first; nothing else after it. */
    k = find_single_carried_item_id_by_type(obj, ITEM_DAYLIGHT);
    if (k != 0) {
        if (Item_UseOnCharacter(k, obj) == 2) {
            Char_TakeOutItem(obj, k);
        }
        goto end;
    }
#endif
    /* A medicine already holds the virus back: wait. */
    if (obj->virusHold1 != 0 || obj->virusHold2 != 0 || obj->virusHold3 != 0) {
        goto end;
    }
    /* The virus is still under the character's level. */
    if (Player_GetVirusPercent() < D_0083A1B0[obj->character].hp) {
        goto end;
    }
    /* The first virus medicine it carries. */
    heal = HEAL_LIST;
    for (i = 0; i < HEAL_IDS; i++) {
        k = find_single_carried_item_id_by_type(obj, heal.v[D_0083A1B0[obj->character].flags & 2 ? HEAL_IDS - 1 - i
                : i]);
        if (k != 0) {
            if (Item_UseOnCharacter(k, obj) == 2) {
                Char_TakeOutItem(obj, k);
            }
            goto end;
        }
    }
end:
    return;
}

/* The third pass: the partner heals itself while its health is at or under its character's share of the maximum
   (its medicine rules' second number, per cent: Kevin 35, Mark 35, Jim 75, George 50, David 25, Alyssa 55, Yoko 50,
   Cindy 50). You see it use herbs or sprays one after another. Item request 2 runs it. Each round it uses the first
   it carries of the healing list D_0083A270
   (Green+Red+Blue, First Aid Spray, Green+Red, Recovery Medicine Large, Green+Green+Green, Green+Green+Blue,
   Green+Green, Green+Blue, Green Herb, Recovery Medicine); it stops when it has none, or an item does nothing (0).
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: in File 1, characters whose medicine rules have mark 4 look through the list from the
   last; File 2 always tries it in order.
   Games: Both games.
   Versions: Japanese. */
void use_percent_recovery_items(DrawObjFull *obj) {
    ItemIds10 ids = D_0083A270;
    f32 limit = (f32)obj->maxHp * D_0083A1B0[obj->character].pct / 100.0f;
    s32 i;
    u8 k;
    s8 r;

    while (obj->hp <= limit) {
        /* The first healing item it carries. */
        for (i = 0; i < 10; i++) {
#ifdef VERSION_F2   /* File 2 always tries them in order */
            k = find_single_carried_item_id_by_type(obj, ids.v[i]);
#else
            k = find_single_carried_item_id_by_type(obj, ids.v[D_0083A1B0[obj->character].flags & 4 ? 9 - i : i]);
#endif
            if (k != 0) {
                r = Item_UseOnCharacter(k, obj);
                /* 0: it did nothing, stop. 2: used up, it leaves the partner. */
                switch (r) {
                case 0:
                    return;
                case 2:
                    Char_TakeOutItem(obj, k);
                }
                break;
            }
        }
        /* None left. */
        if (i >= 10) {
            return;
        }
    }
}

/* Puts the partner's items in order (Char_TidyItems): the last pass of looking over its items (item request 2).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void single_inventory_refresh_main_thunk(DrawObjFull *obj) {
    Char_TidyItems(obj);
}

/* Item request 2: the partner looks over its items. Four passes: mix and join (service_inventory_combinations),
   cure (use_status_recovery_items), heal (use_percent_recovery_items), then put its items in order. Runs when the
   request waits and the partner is free (picking_up_items.c), and when it arrives in a room off screen
   (going_to_other_rooms.c).
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 skips it all with character flag 0x2000000 or its File 2 mark 2 (at 0x10BA).
   Games: Both games.
   Versions: Japanese. */
void service_inventory_auto_actions(DrawObjFull *obj) {
#ifdef VERSION_F2   /* File 2: not with flag 0x2000000 or unk10BA 2 */
    if (!(obj->flags & 0x2000000) && !(obj->f2_unk10BA & 2)) {
        service_inventory_combinations(obj);
        use_status_recovery_items(obj);
        use_percent_recovery_items(obj);
        Char_TidyItems(obj);
    }
#else
    service_inventory_combinations(obj);
    use_status_recovery_items(obj);
    use_percent_recovery_items(obj);
    single_inventory_refresh_main_thunk(obj);
#endif
}

/* Moving step 5 on screen (goal 8, change weapon): the partner takes its chosen weapon (wantItem) in hand. You see it
   play the taking-in-hand motion (Char_StartUseItem, which starts the character's "use item" step: normal action 1,
   step 0x2F, shown to others as motion kind 0x17). Runs every frame while
   the step is on; ends with moving step 0 (stand).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Partner_StepUseItem(DrawObjFull *obj) {
    switch (obj->moveSubStep[0]) {
    case 0:
        /* Part 0: start the motion; when it cannot (the item is gone, or the partner is busy), give up. */
        if (Char_StartUseItem(obj, obj->wantItem) != 0) {
            Partner_SetAction(obj, 0);
            return;
        }
        if (obj->motionKind == 0x17) {
            obj->moveSubStep[0]++;
        }
        break;
    case 1:
        /* Part 1: wait for the motion to end. */
        if (obj->motionKind != 0x17) {
            Partner_SetAction(obj, 0);
        }
        break;
    }
}

#ifdef VERSION_F2
s32 func_0063D680(DrawObjFull *obj);

/* File 2's moving step 11 (goal 16): the same as Partner_StepUseItem for another item action File 2 added
   (func_0063D680, in player_30_f2.c, starts it: normal action 1, step 0xB8, which plays an item motion with a sound,
   shown to others as motion kind 0x3F; 0x3F is a motion kind, not a weapon). You see the partner play the item's
   motion. Runs every frame while the step is on.
   Games: File 2 only.
   Versions: Japanese. */
void func_007DB970(DrawObjFull *obj) {
    switch (obj->moveSubStep[0]) {
    case 0:
        /* Part 0: start the action; when it cannot, give up. */
        if (func_0063D680(obj) != 0) {
            Partner_SetAction(obj, 0);
            return;
        }
        if (obj->motionKind == 0x3F) {
            obj->moveSubStep[0]++;
        }
        break;
    case 1:
        /* Part 1: wait for the motion to end. */
        if (obj->motionKind != 0x3F) {
            Partner_SetAction(obj, 0);
        }
        break;
    }
}
#endif

/* Moving step 6 on screen (goal 9, reload): the partner loads its weapon from the rounds at itemPlace (combine_items
   with wantItem). You see it play the loading motion (shown to others as motion kind 0x1C). It breaks off when
   should_stop_item_partner_action says so (an enemy comes within its keep range, for example). Runs every frame while
   the step is on; ends with moving step 0 (stand).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Partner_StepCombineItem(DrawObjFull *obj) {
    switch (obj->moveSubStep[0]) {
    case 0:
        /* Part 0: start loading. combine_items answers 1 when nothing more waits (done at once, or not possible). */
        if (combine_items(obj, obj->wantItem, obj->itemPlace)) {
            Partner_SetAction(obj, 0);
        } else if (obj->motionKind == 0x1C) {
            obj->moveSubStep[0]++;
        }
        break;
    case 1:
        /* Part 1: wait for the loading motion to end. */
        if (obj->motionKind != 0x1C) {
            Partner_SetAction(obj, 0);
        }
        /* Break off: press the run button (CTRL_RUN) as a fresh press (not held last frame) and stand. */
        if (should_stop_item_partner_action(obj)) {
            obj->ctrl.pressed |= CTRL_RUN;
            obj->ctrl.prev[0] &= ~0x10;
            Partner_SetAction(obj, 0);
        }
        break;
    }
}

/* Moving step 5 off screen (goal 8, change weapon, while the partner is in another room): takes its chosen weapon
   (wantItem) in hand at once, with no motion, then stands (moving step 0) on the next frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Partner_StepEquipItem(DrawObjFull *obj) {
    switch (obj->moveSubStep[0]) {
    case 0:
        obj->moveSubStep[0]++;
        change_single_actor_current_item(obj, obj->wantItem);
        break;
    case 1:
        Partner_SetAction(obj, 0);
        break;
    }
}

/* Moving step 6 off screen (goal 9, reload, while the partner is in another room): loads the weapon in hand at once
   (apply_item_partner_operation), with no motion, then stands (moving step 0) on the next frame.
   Name: worked out from what it does.
   How the games differ: File 1 loads from wantItem, File 2 from itemPlace (where the on-screen step 6 takes the
   rounds).
   Games: Both games.
   Versions: Japanese. */
void Partner_StepReload(DrawObjFull *obj) {
    switch (obj->moveSubStep[0]) {
    case 0:
        obj->moveSubStep[0]++;
#ifdef VERSION_F2
        apply_item_partner_operation(obj, obj->itemPlace);
#else
        apply_item_partner_operation(obj, obj->wantItem);
#endif
        break;
    case 1:
        Partner_SetAction(obj, 0);
        break;
    }
}

/* Takes item in hand at once: puts the old one away, then shows the new one in the partner's hand, marks the partner
   as its owner and sets the weapon kind it fights with. item 0, or the one already in hand, leaves the hand empty.
   Used off screen (Partner_StepEquipItem, and arriving in a room in going_to_other_rooms.c).
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 changes nothing with character flag 0x2000000.
   Games: Both games.
   Versions: Japanese. */
void change_single_actor_current_item(DrawObjFull *obj, u8 item) {
    u8 old = obj->handItem;

#ifdef VERSION_F2   /* File 2: nothing changes hands with flag 0x2000000 */
    if (obj->flags & 0x2000000) {
        return;
    }
#endif
    obj->useItem = item;
    /* Put the old item away: empty hands, no weapon. */
    if (obj->handItem != 0) {
        ItemSlot_PutAway(obj->handItem);
        obj->handItem = 0;
        obj->weaponKind = 0;
    }
    /* Take the new one. Its owner: a player's number + 1, a partner's model number + 5. */
    if (item != 0 && old != item) {
        obj->handItem = obj->useItem;
        gRoomItems[obj->handItem].owner = obj->type == ACTOR_TYPE_PLAYER ? obj->kind + 1 : obj->npcModel + 5;
        ItemSlot_ShowInHand(obj->handItem);
        obj->weaponKind = Char_GetHeldWeaponKind(obj);
    }
}

/* Whether the partner should stop loading its weapon (Partner_StepCombineItem asks every frame of the loading
   motion). Answers 1 when it has nothing in hand, has no rounds for it (Partner_FindReloadItem), or the most dangerous
   enemy (dangerEnemy) is within its character's keep range (gPartnerKeepRange, game units); 0 otherwise, and also
   when there is no dangerous enemy (0xFF).
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 also answers 1 with character flag 0x2000000.
   Games: Both games.
   Versions: Japanese. */
s8 should_stop_item_partner_action(DrawObjFull *obj) {
    s32 far;

#ifdef VERSION_F2
    if (obj->flags & 0x2000000) {
        return 1;
    }
#endif
    if (obj->handItem == 0) {
        return 1;
    }
    /* No rounds for the weapon in hand. Written this way so it rebuilds the original exactly; the game plays the
       same. Code note: the one-byte answer is cut to a byte again, as the original does */
    if (!(u8)(s32)Partner_FindReloadItem(obj, obj->handItem)) {
        return 1;
    }
    if ((u8)obj->dangerEnemy == 0xFF) {
        return 0;
    }
    /* The enemy's distance from the partner against its keep range. */
    far = 1;
    if (gPlayerRelations[obj->kind][(u8)obj->dangerEnemy].dist <= gPartnerKeepRange[obj->character]) {
        far = 0;
    }
    return far ^ 1;
}

/* Loads the weapon in hand from item at once (ItemSlot_MovePairQuantity moves as many rounds as fit); when the rounds
   are used up (ItemSlot_MovePairQuantity answers 3), they leave the partner. Answers 1 when anything moved. Used off
   screen (Partner_StepReload, and arriving in a room in going_to_other_rooms.c).
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 does nothing with character flag 0x2000000.
   Games: Both games.
   Versions: Japanese. */
s32 apply_item_partner_operation(DrawObjFull *obj, u8 item) {
    s8 r;

#ifdef VERSION_F2
    if (obj->flags & 0x2000000) {
        return 0;
    }
#endif
    if (obj->handItem == 0 || item == 0) {
        return 0;
    }
    r = ItemSlot_MovePairQuantity(obj->handItem, item, 0xFF);
    if (r == 3) {
        Char_LetGoOfItem(obj, item);
    }
    return r != 0;
}

/* Gives back v unchanged. It does nothing in the game: repeat_item_operation_bounded sets its "something was used"
   answer to 1 through it, only so the code builds as the original's.
   Name: worked out from what it does.
   Written this way so it rebuilds the original exactly; the game plays the same. Code note: a plain "done = 1"
   builds that step another way.
   Games: Both games.
   Versions: Japanese. */
static inline s8 DoneVal(s8 v) {
    return v;
}

/* Spends up to n rounds of the weapon in hand (Item_UseOne, one shot each), as if the partner had fought while in a
   room off screen (apply_room_transition_effects, on arriving). Each use answers 1 (one round used), 2 (the last
   round), 3 (File 2: the lighter) or anything else (nothing used, stop). When the last round is gone, the weapon
   leaves the partner's hand and items. Answers 1 when anything was used.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 does nothing with character flag 0x2000000, and puts the lighter (0x1C2) away when a
   use answers 3.
   Games: Both games.
   Versions: Japanese. */
s8 repeat_item_operation_bounded(DrawObjFull *obj, s32 n) {
    s8 done = 0;
    s32 r;
    s32 i;

#ifdef VERSION_F2
    if (obj->flags & 0x2000000) {
        return 0;
    }
#endif
    if (obj->handItem == 0) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        r = (s8)Item_UseOne(obj->handItem, obj);
        switch (r) {
        case 0:
            /* Nothing used. */
            break;
        case 1:
            /* One round used. */
            done = DoneVal(1);
            break;
        case 2:
            /* The last one: the weapon is gone from its hand and items. */
            done = 1;
            Char_TakeOutItem(obj, obj->handItem);
            obj->handItem = 0;
            obj->weaponKind = Char_GetHeldWeaponKind(obj);
            Char_TidyItems(obj);
            break;
        case 3:
            done = 1;
#ifdef VERSION_F2
            /* File 2: the lighter goes back in its items. */
            if (gRoomItems[obj->handItem].itemId == 0x1C2) {
                ItemSlot_PutAway(obj->handItem);
                obj->handItem = 0;
                obj->weaponKind = Char_GetHeldWeaponKind(obj);
                Char_TidyItems(obj);
            }
#endif
            break;
        }
        if ((s8)r != 1) {
            break;
        }
    }
    return done;
}

/* Joins a room item to one of the partner's own (ItemSlot_CombinePair), for an item that tops up a stack it carries:
   you see the item vanish into the partner's items. When item came from someone else (2), they let go of it, and
   the player at this machine counts it as an item taken (gItemsTakenCount; Log_EventRecordWithValues event 10).
   Answers 1 when the two joined, and notes it for the update sent to the other players (the item-event mark 0x100,
   "joined", in itemEvents, with both items and the giver). Used by apply_inventory_admission (picking_up_items.c)
   for answer 4 of
   classify_item_capacity_or_combine.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2's event record holds the character and the model number together in one number
   (the character in its highest part); File 1's only the character.
   Games: Both games.
   Versions: Japanese. */
s32 combine_item_with_partner(DrawObjFull *obj, u8 item, u8 at) {
    s32 r = 0;
    u16 own;
    DrawObjFull *p;
    s32 k;

    if (at == 0) {
        return 0;
    }
    own = gRoomItems[item].owner;
    k = (s8)ItemSlot_CombinePair(at, item);
    if (k != 0) {
        /* 2: the one it came from (owner, gPlayers[owner - 1]) gives it up. */
        if (k == 2 && own > 0) {
            p = &gPlayers[own - 1];
            Char_LetGoOfItem(p, item);
            Char_TidyItems(p);
            if (is_locally_controlled_actor(p) == 1) {
                gItemsTakenCount[0]++;
#ifdef VERSION_F2   /* File 2 notes the character and model */
                Log_EventRecordWithValues(10, gRoomItems[item].itemId,
                        (u16)((obj->character & 0xF) << 12 | (obj->npcModel
                        & 0xFFF)));
#else
                Log_EventRecordWithValues(10, gRoomItems[item].itemId, obj->character);
#endif
            }
        }
        r = 1;
        obj->itemEvents |= 0x100;
        obj->itemA = item;
        obj->itemB = at;
        obj->itemHolder = own;
    }
    return r;
}
