/* FILE 2 ONLY | game > partner ai > partner_items_f2.c */
/* File 2, offline play: how a computer-run partner handles items. "Capsule shooters" are the four guns that fire
   medicine at a friend (blue, red, green, white). The "lead player" is the human player the partners follow
   (gPlayers[0]).

   Three jobs: scoring a capsule shooter when the partner chooses a weapon, choosing what to load an empty one with, and
   taking an item into the partner's pockets, making room first if it must. File 1's twin of Partner_TakeItem is in
   picking_up_items.c.

   This file is part of SINGLE.BIN, the offline-play program.

   Games: File 2 only.
   Versions: Japanese. */
#include "partner_ai_file2.h"
#include "partner_ai_talking.h"

/* How useful is this capsule shooter right now?

   What the player sees: a partner holding a capsule shooter takes it out only when you need what it fires.
   When the game runs it: when the partner chooses which weapon to hold.
   In: o, the partner; item, the shooter's number in the table of items in play (gRoomItems).
   Out: the shooter's rank; lower is better, and CAPSULE_RANK_NONE (255) says "do not choose it". An empty shooter
   never
   ranks. A loaded one ranks only when the lead player needs it:
        blue   (recovery medicine)  the player's health is at or under 60%
        red    (hemostat)           the player is bleeding
        green  (antidote)           the player is poisoned
        white  (antivirus)          the player's virus is over 30% of what kills that character
   Name: worked out from what it does.
   Written this way so it rebuilds the original exactly; the game plays the same. Code note: the virus count is
   turned into a number with a fraction as one that cannot be below 0, and the item number comes in whole and is cut
   to a byte here, though the caller (weapons.c) hands over a byte; the original does both.

   Games: File 2 only.
   Versions: Japanese. */
u8 Partner_RankCapsuleShooter(DrawObjFull *o, s32 item) {
    f32 health; /* the lead player's health as a share of full health (0 to 1) */
    u8 rank = CAPSULE_RANK_NONE; /* the answer: "do not choose it" until a case below says otherwise */

    /* No capsules left in it: no rank. */
    if (gRoomItems[(u8)item].count <= 0) {
        return rank;
    }
    switch (gRoomItems[(u8)item].itemId) {
    case ITEM_CAPSULE_SHOOTER_BLUE:
        health = (f32)gPlayers[0].hp / (f32)gPlayers[0].maxHp;
        if (health <= D_002492A4) { /* D_002492A4 is 0.6 */
            rank = CAPSULE_RANK_RECOVERY_MEDICINE;
        }
        break;
    case ITEM_CAPSULE_SHOOTER_RED:
        if (gPlayers[0].status & PARTNER_STATUS_HEMOSTAT) {
            rank = CAPSULE_RANK_HEMOSTAT;
        }
        break;
    case ITEM_CAPSULE_SHOOTER_GREEN:
        if (gPlayers[0].status & PARTNER_STATUS_ANTIDOTE) {
            rank = CAPSULE_RANK_ANTIDOTE;
        }
        break;
    case ITEM_CAPSULE_SHOOTER_WHITE:
        /* D_00249154 is 0.3; gVirusMax is the virus count that kills each character */
        if ((f32)(u32)gPlayers[0].virus / (f32)(u32)gVirusMax[gPlayers[0].character] > D_00249154) {
            rank = CAPSULE_RANK_ANTIVIRUS;
        }
        break;
    }
    return rank;
}

/* A partner takes an item.

   What the player sees: the partner picks the item up. If it has no free place it first gets rid of one of its own
   items: the last one in its pockets that it gives a rank above 0 and need not keep (the item's "keep" number, byte
   0x15 of its item info, is 0 or less). That item is used up: it is gone from the game, not dropped on the floor. If
   no item qualifies, it leaves the new one.
   When the game runs it: when the partner's thinking has decided to take an item.
   In: o, the partner; kind, the item's number; place, where the item lay (above 0), or 0 when it lay nowhere.
   Out: 1 when the item was taken, 0 when not.

   Yoko carries more than the others: she has a second set of pockets (extraItems), used when the first is full.

   File 1's twin is in picking_up_items.c.
   Name: worked out from what it does (File 1's twin's name; the same steps and calls).
   Written this way so it rebuilds the original exactly; the game plays the same. Code note: the two free-place
   counts are kept as two-byte numbers and added as such, as the original does. Yoko's extra pockets are counted
   from 1, so her pocket i is extraItems[i + 1].

   Games: File 2 only.
   Versions: Japanese. */
s32 Partner_TakeItem(DrawObjFull *o, s32 kind, s16 place) {
    s8 how = 0; /* where the item will go: 0 nowhere, else the first pockets or Yoko's extra ones */
    s16 room; /* free places in the first pockets */
    s16 extra; /* free places in Yoko's extra pockets (0 for everyone else) */
    s8 from; /* which pockets the item to throw away is in */
    u8 drop; /* the item to throw away */
    s32 i;

    room = Char_GetItemRoom(o);
    extra = o->character == CHARACTER_YOKO
            ? (s16)Char_ExtraRoomForItem(o, (u8)kind) : 0;
    /* Item number 0 is "no item": nothing to take. */
    if ((u8)kind == 0) {
        return 0;
    }
    /* No free place anywhere: look for something to throw away. An item qualifies when the partner need not keep it
       (its "keep" number, byte 0x15 of its item info, is 0 or less) and its rank for it is above 0. The search does
       not stop at the first one, so the
       last that qualifies is chosen. */
    if (room + extra <= 0) {
        from = 0;
        drop = 0;
        for (i = 0; i < CARRIED_ITEM_COUNT; i++) {
            if (o->items[i] != 0 && ItemSlot_GetInfo(o->items[i])->unk15 <= 0 &&
                get_single_inventory_priority_byte(o, o->items[i]) > 0) {
                drop = o->items[i];
                from = TAKE_FROM_ITEMS;
            }
        }
        /* Yoko: the same search through four of her extra places (extraItems[1] to [4], as many as
           CARRIED_ITEM_COUNT); a find there replaces the first. */
        if (o->character == CHARACTER_YOKO) {
            for (i = 0; i < CARRIED_ITEM_COUNT; i++) {
                if (o->extraItems[i + 1] != 0 && ItemSlot_GetInfo(o->extraItems[i + 1])->unk15 <= 0 &&
                    get_single_inventory_priority_byte(o, o->extraItems[i + 1]) > 0) {
                    drop = o->extraItems[i + 1];
                    from = TAKE_FROM_EXTRA_ITEMS;
                }
            }
        }
        /* Found one, and the partner can let go of it: it is used up (gone), and the new item goes where it was. */
        if (from != 0 && Char_LetGoOfItem(o, drop) == 0) {
            ItemSlot_UseUp(drop);
            how = from;
        }
    /* There was a free place: the first pockets if they have one, otherwise Yoko's extra ones. */
    } else if (room > 0) {
        how = TAKE_FROM_ITEMS;
    } else if (extra > 0) {
        how = TAKE_FROM_EXTRA_ITEMS;
    }
    /* Put the item in. With nowhere to put it, give up. */
    switch (how) {
    case TAKE_FROM_ITEMS:
        Char_AddItem(o, kind);
        break;
    case TAKE_FROM_EXTRA_ITEMS:
        Char_AddExtraItem(o, kind);
        break;
    default:
        return 0;
    }
    /* If the item lay somewhere, mark that place as emptied. */
    if (place > 0) {
        ItemPlace_Take(place);
    }
    return 1;
}

/* What should the partner load an empty capsule shooter with?

   What the player sees: a partner with an empty capsule shooter loads it with the medicine you need most.
   When the game runs it: when the partner's thinking looks at a capsule shooter it holds.
   In: o, the partner; item, the shooter's number in the table of items in play (gRoomItems).
   Out: which of the partner's pockets holds the medicine to load, or 0 when it has none, the lead player needs nothing,
   or the shooter still has a capsule in it.

   The order: a hemostat if the player is bleeding; if not, recovery medicine if the player's health is at or under 60%;
   if not, an antidote if the player is poisoned. Its caller, Partner_FindReloadItem (weapons.c), answers it as the
   item that reloads the shooter.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
u8 Partner_ChooseCapsuleMedicine(DrawObjFull *o, u8 item) {
    f32 health; /* the lead player's health as a share of full health */
    s32 status; /* the lead player's status flags (bleeding, poisoned and so on) */
    u8 slot = 0; /* the answer: no pocket until one is found */

    /* The shooter is not empty: nothing to load. */
    if (gRoomItems[item].count > 0) {
        return 0;
    }
    health = (f32)gPlayers[0].hp / (f32)gPlayers[0].maxHp;
    status = gPlayers[0].status;
    if (status & PARTNER_STATUS_HEMOSTAT) {
        slot = Char_FindItemSlot(o, ITEM_HEMOSTAT);
    } else if (health <= D_002492A4) {
        slot = Char_FindItemSlot(o, ITEM_RECOVERY_MEDICINE);
    } else if (status & PARTNER_STATUS_ANTIDOTE) {
        slot = Char_FindItemSlot(o, ITEM_ANTIDOTE);
    }
    return slot;
}
