/* FILE 2 ONLY | game > partner ai > using_items_f2.c */
/* SINGLE.BIN, File 2 only, the computer-controlled partners offline: four item choices File 2 added. Which room items
   a partner may pick up, putting burst rounds back in a grenade launcher, which item to bring the player (goal 12),
   and which lockpick Alyssa uses on a lock.

   Games: File 2 only.
   Versions: Japanese. */
#include "partner_ai_file2.h"
#include "game_partner_ai_decls.h"
#include "using_items_f2_decls.h"

/* The parts of a room item (gRoomItems, ItemSlot in item.h) this file reads. */
typedef struct {
    u8 unk0[2];
    u8 unk2;                /* 0x2: its slot (ItemSlot.index; ItemSlot_GetInfo reads its info) */
    s8 unk3;                /* 0x3: it lies in the room (ItemSlot.inRoom) */
    u16 unk4;               /* 0x4: its place (ItemSlot.place) */
    u8 unk6[0x22];
    u16 unk28;              /* 0x28: who holds it (ItemSlot.owner); 0 nobody */
} ItemEnt;

/* Whether a partner may pick up room item e. Answers 0 for an item nobody holds whose "partners leave it" byte (byte
   0x16 of its item info) is set, and, in End of the Road (scenario 6), for an item lying in the room at item place
   84 (0x54, one item spot of that scenario; which one is not named yet); 1 otherwise. Asked for each item on the
   floor when the partner looks for one to take (picking_up_items.c).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 can_partner_use_item_entry(void *o, ItemEnt *e) {
    if (e->unk28 == 0) {
        if (ItemSlot_GetInfo(e->unk2)->unk16 != 0) {
            return 0;
        }
    }
    if (gOptionsScenario[0] == 6) {
        if (e->unk28 == 0 && e->unk3 != 0 && e->unk4 == 0x54) {
            return 0;
        }
    }
    return 1;
}

/* Puts burst rounds back in the partner's grenade launchers: each launcher it carries (not the one in hand) that
   holds flame, acid, extinguisher or gas rounds (items 24 to 27) is combined with the first Burst Grenade rounds it
   carries (item 0x101). Runs when the partner looks over its items (service_inventory_combinations, request 2).
   @bug: the search through the round kinds 0x101 to 0x105 always stops at the first (its counter starts at 0, which
   is always below the count), so only Burst rounds are ever tried.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void load_partner_carried_items(DrawObjFull *o) {
    s32 i;
    u8 it;
    s16 kind;
    s32 j;
    s32 n;
    u8 r;

    for (i = 0; i < 4; i++) {
        it = o->items[i];
        if (it != 0 && it != o->handItem) {
            /* A launcher holding other rounds than burst (0x17). */
            kind = gRoomItems[it].itemId;
            if (kind >= 0x17 && kind < 0x1C && kind != 0x17) {
                n = kind - 0x17;
                for (j = 0; j < 5; j++) {
                    r = find_single_carried_item_id_by_type(o, j + 0x101);
                    if (j < n) {
                        combine_inventory_pair(o, it, r);
                        break;
                    }
                }
            }
        }
    }
}

/* Which item the partner brings the player for goal 12 (Partner_ChooseGoal, by chance). When its level with the
   player is 2 (File 2's inDanger byte, set once at the start from the two characters, choosing_a_goal_f2.c),
   choose_partner_item_for_lead picks first. Otherwise, of its items other than the one in hand and the characters'
   own things (item numbers from 0x190 up), the one with
   the highest rank number (get_single_inventory_priority_byte: a lower rank is better, so the one it needs least;
   the last of equals). Answers its item, or 0 for none.
   Name: worked out from what it does (the item is given to the player, not loaded).
   Games: File 2 only.
   Versions: Japanese. */
u8 choose_partner_item_to_load(DrawObjFull *o) {
    u8 r = 0;
    s32 n;
    u8 it;
    u8 slots[8];
    u8 v;
    s32 i;
    s32 best = -1;
    u8 most = 0;
    s32 j;

    /* Not once its items are dropped (flag 0x2000000, which Char_DropHeldItems puts on) or with the File 2 mark 0x20
       (at 0x10BA; what puts that on is not known yet). */
    if (o->flags & 0x2000000) {
        return 0;
    }
    if (o->f2_unk10BA & 0x20) {
        return 0;
    }
    /* Its items, without the one in hand. */
    n = flatten_single_actor_carried_item_ids(o, slots, 8);
    for (i = 0; i < n; i++) {
        if (slots[i] == o->handItem) {
            slots[i] = 0;
        }
    }
    if (o->inDanger == 2) {
        r = choose_partner_item_for_lead(o, slots, n);
    }
    /* Else the one it ranks lowest. */
    if (r == 0) {
        for (j = 0; j < n; j++) {
            it = slots[j];
            if (it != 0 && gRoomItems[it].itemId < 0x190) {
                v = get_single_inventory_priority_byte(o, it);
                if (v >= most) {
                    most = v;
                    best = j;
                }
            }
        }
        if (best >= 0) {
            r = slots[best];
        }
    }
    return r;
}

/* Which lockpick Alyssa uses on a lock: you see her pick it with that one. Called when she stands in a lock zone
   (zone kind 0xD, Partner_ChooseGoal). The zone's lock number (the two-byte number at byte 0x62 of the zone, 0 to 7)
   picks a column of the lockpick table for the difficulty (D_00725530): four rows, one per lockpick (I, S, W, P:
   items 0x19E to 0x1A1). The row with
   the highest value wins (the first of equals). Answers her item of that lockpick, or 0 when she has none (or no
   zone).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_007EE0E0(DrawObjFull *o, u8 *p) {
    u32 i;
    s32 who;
    s16 *tbl = D_00725530[gGameDifficulty[0] & 3];
    s16 best;
    s32 n;

    if (p == NULL) {
        return 0;
    }
    n = FIELD(p, s16, 0x62);
    best = tbl[n];
    who = 0;
    for (i = 0; i < 4; i++) {
        if (best < tbl[i * 8 + n]) {
            best = tbl[i * 8 + n];
            who = i;
        }
    }
    return Char_FindItemSlot(o, who + 0x19E);
}
