// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > using_items.c */
/* SINGLE.BIN, the computer-controlled partner: what it does with the items it carries: healing itself, combining and
   reloading them, and taking one in hand. */
#include "partner_ai.h"
#include "game_items_inventory_decls.h"
#include "game_partner_ai_decls.h"
#include "game_player_decls.h"
#include "using_items_decls.h"
#include "enums/character.h"
#include "enums/item_id.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"
s32 func_00581A00(u8 item, DrawObjFull *obj);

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
extern HealIds D_0024AB5C;      /* what heals (File 2: one fewer; File 2's asm has D_0023B990 elsewhere) */
#define HEAL_LIST D_0024AB5C
#else
extern HealIds D_0023B990;      /* what heals */
#define HEAL_LIST D_0023B990
#endif

s8 should_stop_item_partner_action(DrawObjFull *obj);

/* The item slot (in the character's four, 0xC84) holding item id; character 6 asks
   Char_FindItemSlot. 0: none.
   Both games. */
u8 find_single_carried_item_id_by_type(DrawObjFull *obj, u16 id) {
    s32 i;
    u8 k;
    u8 r = 0;

    if (obj->character == CHARACTER_YOKO) {
        r = Char_FindItemSlot(obj, id);
    } else {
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

/* Combines item slots a and b (Item_Combine): 2 used a up, 3 used b up (then dropped from
   the partner, Char_LetGoOfItem).
   Both games. */
s32 combine_inventory_pair(DrawObjFull *obj, u8 a, u8 b) {
    s32 r;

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

/* The partner's item slots in use into slots (character 6's four extra ones, 0xC89, too); how many.
   File 2 only. */
#ifdef VERSION_F2   /* File 2 clears the max slots first */
s32 flatten_single_actor_carried_item_ids(DrawObjFull *obj, u8 *slots, s32 max) {
    s32 n = 0;
    s32 i;

    if (max > 0) {
        memset(slots, 0, max);
    }
    for (i = 0; i < 4; i++) {
        if (obj->items[i] != 0) {
            slots[n++] = obj->items[i];
        }
    }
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
/* Copies the actor's non-empty carried item ids into the list (character 6 also adds its extra items) and returns
   how many.
   File 1 only. */
s32 flatten_single_actor_carried_item_ids(DrawObjFull *obj, u8 *slots) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (obj->items[i] != 0) {
            slots[n++] = obj->items[i];
        }
    }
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

/* The partner tidies its items: refills each of D_0083A238's from D_0083A228's, then merges
   pairs of part-full stacks that combine (Item_GetCombineKind 3).
   Both games. */
void combine_preferred_pairs_and_stacks(DrawObjFull *obj) {
    ItemIds5 from = D_0083A228;
    ItemIds5 to = D_0083A238;
    u8 slots[8];
    s32 i;
    s32 j;
    s32 n;
    u8 a;
    u8 b;
    s8 r;

    for (i = 0; i < 5; i++) {
        a = find_single_carried_item_id_by_type(obj, from.v[i]);
        if (a != 0) {
            b = find_single_carried_item_id_by_type(obj, to.v[i]);
            if (b != 0) {
                combine_inventory_pair(obj, a, b);
            }
        }
    }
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

/* The partner combines items its character knows how to: character 3's 0x195 (with
   D_0083A248's, some only hurt or ...), character 4's 0x19A and pairs Item_GetCombineKind rates,
   character 7's 0x12C with 0x12E (in her extra slots).
   Both games. */
#ifdef NON_MATCHING   /* not matching yet: registers and loop layout. 2026-12-24 (nm-4): a declaration climb on both
                         games' sum: File 1 161 -> 131 aligned, File 2 238 -> 181 (File 1 alone reaches 77 with
                         y, a, b, ids, j, i, x, ok, id, but File 2 then 254; File 2 has 35 more instructions); the
                         extra-slot loops as `i <= 8`: 127 and 177
   2026-12-24 (fb-demo2): File 2's own second half written (its David part differs: the junk parts loop skips the
   parts themselves and takes 0x2974 too, a new step joins the battery with the iron pipe or the junk parts, and the
   pair loops read the slots straight into a and b). Both games: b is set before the id test in George's loop,
   David's first test is an if, Cindy's slots go through a base pointer set after the first test, loops test i < 9.
   File 1 123 -> 13 aligned and the right length (269), File 2 180 -> 8 and the right length (304). Left, both games,
   one pair of saved registers in David's pair loops: the inner counter is in s6 in the original; ours takes the
   lower register (File 2: s3, and the id pointer s6; File 1: s1, and y s6; File 1 also passes a where ours passes x,
   its copy). No change: every declaration order (declclimb), a third counter at every place, every i / j assignment
   over the loops, the id pointer set before the loop or in its init, declared in the block, x and y as wider types. */
void combine_char_specific_items(DrawObjFull *obj) {
    u16 *id;
#ifndef VERSION_F2
    u8 y;
#endif
    ItemIds6 ids;
    s32 j;
    s32 i;
    u8 x;
    u8 a = 0;
    u8 b = 0;
    s32 ok;
#ifdef VERSION_F2
    s8 r;
#endif
    u8 *e;

    if (obj->character == CHARACTER_GEORGE) {
        ids = D_0083A248;
        if (gRoomItems[obj->extraItems[0]].itemId != 0x195) {
            return;
        }
        for (i = 0; i < 6; i++) {
            if (i == 1 && (obj->status & 1)) {
                continue;
            }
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
        a = Char_FindItemSlot(obj, ITEM_JUNK_PARTS);
        if (a != 0 && gRoomItems[a].count > 0) {
            for (j = 0; j < 4; j++) {
                b = obj->items[j];
                if (b == 0 || b == a) {
                    continue;
                }
                /* match: 0x1C5 and 0x1C6 as one unsigned range test, as the original has it */
                if (gRoomItems[b].itemId == 0x1C8 || (u32)(gRoomItems[b].itemId - 0x1C5) <= 1
                    || gRoomItems[b].itemId == 0x2974) {
                    combine_inventory_pair(obj, a, b);
                }
            }
        }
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
        for (j = 0; j < 4; j++) {
            a = obj->items[j];
            if (a == 0 || a == obj->handItem) {
                continue;
            }
            for (i = 0, id = &gRoomItems[a].itemId; i < 4; i++) {
                b = obj->items[i];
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
                    if (*id == 0x1C3 || gRoomItems[b].itemId == 0x1C3) {
                        ok = 1;
                    }
                    break;
                case 9:
                case 0xA:
                    if (*id == 0x1C2 || *id == 0x1C4) {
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
        for (j = 0; j < 4; j++) {
            x = obj->items[j];
            if (x == 0 || x == obj->handItem) {
                continue;
            }
            id = &gRoomItems[x].itemId;
            a = x;
            for (i = 0; i < 4; i++) {
                y = obj->items[i];
                if (y == 0 || y == x) {
                    continue;
                }
                b = y;
                ok = 0;
                switch ((s16)Item_GetCombineKind(a, y)) {
                case 0x11:
                    ok = 1;
                    break;
                case 5:
                case 6:
                    if (*id == 0x27A6 || *id == 0x1C3) {
                        ok = 1;
                    }
                    break;
                case 9:
                case 0xA:
                    if (*id == 0x1C2 || *id == 0x1C4) {
                        ok = 1;
                    }
                    break;
                }
                if (ok) {
                    combine_inventory_pair(obj, a, y);
                }
            }
        }
#endif
    }
    if (obj->character == CHARACTER_CINDY) {
        e = obj->extraItems;
        if (obj->extraItems[0x1C] != 0) {
            return;
        }
        for (i = 0; i < 9; i++) {
            x = e[i + 1];
            if (x != 0 && gRoomItems[x].itemId == 0x12C) {
                a = x;
                break;
            }
        }
        for (i = 0; i < 9; i++) {
            x = e[i + 0x13];
            if (x != 0 && gRoomItems[x].itemId == 0x12E) {
                b = x;
                break;
            }
        }
        if (a != 0 && b != 0) {
            combine_inventory_pair(obj, a, b);
            Char_TidyItems(obj);
        }
    }
}
#endif

/* Combines the partner's items by preferred pair, by stack and by character (File 2 also reloads what it carries).
   Both games. */
void service_inventory_combinations(DrawObjFull *obj) {
    if (obj != NULL) {
        combine_preferred_pairs_and_stacks(obj);
        combine_char_specific_items(obj);
#ifdef VERSION_F2
        load_partner_carried_items(obj);
#endif
    }
}

/* Request 2's second pass: the partner uses item 0x137 when bleeding, a cure when poisoned
   (0xBA0 & 1), item 0x138 or (unhurt otherwise and its health low) a healing item.
   Both games. */
void use_status_recovery_items(DrawObjFull *obj) {
    u8 k;
    s32 i;
    ItemIds6 cure;
    HealIds heal;

    if (obj->status & 2) {
        k = find_single_carried_item_id_by_type(obj, ITEM_HEMOSTAT);
        if (k != 0 && Item_UseOnCharacter(k, obj) == 2) {
            Char_TakeOutItem(obj, k);
        }
    }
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
    if (obj->flags & 0x1000) {
        goto end;
    }
#ifndef VERSION_F2   /* File 2 has no item 0x138 */
    k = find_single_carried_item_id_by_type(obj, ITEM_DAYLIGHT);
    if (k != 0) {
        if (Item_UseOnCharacter(k, obj) == 2) {
            Char_TakeOutItem(obj, k);
        }
        goto end;
    }
#endif
    if (obj->virusHold1 != 0 || obj->virusHold2 != 0 || obj->virusHold3 != 0) {
        goto end;
    }
    if (Player_GetVirusPercent() < D_0083A1B0[obj->character].hp) {
        goto end;
    }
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

/* Request 2's third pass: while its health is under its character's share, the partner uses
   healing items (0 from Item_UseOnCharacter stops it).
   Both games. */
void use_percent_recovery_items(DrawObjFull *obj) {
    ItemIds10 ids = D_0083A270;
    f32 limit = (f32)obj->maxHp * D_0083A1B0[obj->character].pct / 100.0f;
    s32 i;
    u8 k;
    s8 r;

    while (obj->hp <= limit) {
        for (i = 0; i < 10; i++) {
#ifdef VERSION_F2   /* File 2 always tries them in order */
            k = find_single_carried_item_id_by_type(obj, ids.v[i]);
#else
            k = find_single_carried_item_id_by_type(obj, ids.v[D_0083A1B0[obj->character].flags & 4 ? 9 - i : i]);
#endif
            if (k != 0) {
                r = Item_UseOnCharacter(k, obj);
                switch (r) {
                case 0:
                    return;
                case 2:
                    Char_TakeOutItem(obj, k);
                }
                break;
            }
        }
        if (i >= 10) {
            return;
        }
    }
}

/* Tidies the partner's items.
   File 1 only. */
void single_inventory_refresh_main_thunk(DrawObjFull *obj) {
    Char_TidyItems(obj);
}

/* Request 2: the partner looks over its items (four passes).
   Both games. */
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

/* Thinking step: the same with Char_StartUseItem and motion 0x17, without apply_actor_steering_flags.
   Both games. */
void Partner_StepUseItem(DrawObjFull *obj) {
    switch (obj->moveSubStep[0]) {
    case 0:
        if (Char_StartUseItem(obj, obj->wantItem) != 0) {
            Partner_SetAction(obj, 0);
            return;
        }
        if (obj->motionKind == 0x17) {
            obj->moveSubStep[0]++;
        }
        break;
    case 1:
        if (obj->motionKind != 0x17) {
            Partner_SetAction(obj, 0);
        }
        break;
    }
}

#ifdef VERSION_F2
s32 func_0063D680(DrawObjFull *obj);

/* File 2: as Partner_StepUseItem, for weapon 0x3F.
   File 2 only. */
void func_007DB970(DrawObjFull *obj) {
    switch (obj->moveSubStep[0]) {
    case 0:
        if (func_0063D680(obj) != 0) {
            Partner_SetAction(obj, 0);
            return;
        }
        if (obj->motionKind == 0x3F) {
            obj->moveSubStep[0]++;
        }
        break;
    case 1:
        if (obj->motionKind != 0x3F) {
            Partner_SetAction(obj, 0);
        }
        break;
    }
}
#endif

/* Moving step: combines item wantItem with the one at itemPlace (combine_items; action 0x1C), pressing button 0x10
   once should_stop_item_partner_action agrees.
   Both games. */
void Partner_StepCombineItem(DrawObjFull *obj) {
    switch (obj->moveSubStep[0]) {
    case 0:
        if (combine_items(obj, obj->wantItem, obj->itemPlace)) {
            Partner_SetAction(obj, 0);
        } else if (obj->motionKind == 0x1C) {
            obj->moveSubStep[0]++;
        }
        break;
    case 1:
        if (obj->motionKind != 0x1C) {
            Partner_SetAction(obj, 0);
        }
        if (should_stop_item_partner_action(obj)) {
            obj->ctrl.pressed |= CTRL_RUN;
            obj->ctrl.prev[0] &= ~0x10;
            Partner_SetAction(obj, 0);
        }
        break;
    }
}

/* Moving step: takes unk1090 in hand, then step 0.
   Both games. */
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

/* Moving step: apply_item_partner_operation with unk1090, then step 0.
   Both games. */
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

/* Takes item in hand: puts the old one back, makes the new one ours and loads its weapon.
   Both games. */
void change_single_actor_current_item(DrawObjFull *obj, u8 item) {
    u8 old = obj->handItem;

#ifdef VERSION_F2   /* File 2: nothing changes hands with flag 0x2000000 */
    if (obj->flags & 0x2000000) {
        return;
    }
#endif
    obj->useItem = item;
    if (obj->handItem != 0) {
        ItemSlot_PutAway(obj->handItem);
        obj->handItem = 0;
        obj->weaponKind = 0;
    }
    if (item != 0 && old != item) {
        obj->handItem = obj->useItem;
        gRoomItems[obj->handItem].owner = obj->type == ACTOR_TYPE_PLAYER ? obj->kind + 1 : obj->npcModel + 5;
        ItemSlot_ShowInHand(obj->handItem);
        obj->weaponKind = Char_GetHeldWeaponKind(obj);
    }
}

/* Whether to switch weapons: nothing usable in hand, or the enemy within the character's range.
   Both games. */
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
    /* match: the original masks the u8 result again */
    if (!(u8)(s32)Partner_FindReloadItem(obj, obj->handItem)) {
        return 1;
    }
    if ((u8)obj->dangerEnemy == 0xFF) {
        return 0;
    }
    far = 1;
    if (gPlayerRelations[obj->kind][(u8)obj->dangerEnemy].dist <= gPartnerKeepRange[obj->character]) {
        far = 0;
    }
    return far ^ 1;
}

/* ItemSlot_MovePairQuantity of the item in hand with item; 3 also runs Char_LetGoOfItem. 1 when it did something.
   Both games. */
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

/* match: done = 1 written plainly loads the constant into done's register; the original extends the
   switch's compare constant as an s8
   Both games. */
static inline s8 DoneVal(s8 v) {
    return v;
}

/* Runs func_00581A00 on the item in hand up to n times (2: the item is used up); 1 when it did anything.
   File 2: nothing while flag 0x2000000 is set, and a finished item of kind 0x1C2 is dropped.
   Both games. */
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
        r = (s8)func_00581A00(obj->handItem, obj);
        switch (r) {
        case 0:
            break;
        case 1:
            done = DoneVal(1);
            break;
        case 2:
            done = 1;
            Char_TakeOutItem(obj, obj->handItem);
            obj->handItem = 0;
            obj->weaponKind = Char_GetHeldWeaponKind(obj);
            Char_TidyItems(obj);
            break;
        case 3:
            done = 1;
#ifdef VERSION_F2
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

/* Combines item with at (ItemSlot_CombinePair; 2: its owner gives it up first); 1 when it did, noted in unkD92.
   Both games. */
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
