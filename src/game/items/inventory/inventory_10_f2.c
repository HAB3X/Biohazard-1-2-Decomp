/* FILE 2 ONLY | game > items > inventory > inventory_10_f2.c */
/* File 2's own copies of the item-use functions: using a weapon or a healing item, the healing itself, whether an item
   can be used, the online item operations, and recording a use in the player's file.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "item.h"
#include "job.h"
#include "actor_step.h"
#include "batch_gameplay_step.h"
#include "game_game_flow_decls.h"
#include "shared_decls.h"
#include "game_setup.h"
#include "game_items_inventory_f2_decls.h"
#include "enums/item_id.h"
#include "enums/actor_type.h"

ItemInfo *ItemSlot_TypeInfo(ItemSlot *e);
s32 ItemSlot_TakeUseCostF2(ItemSlot *it, s32 mode);
s32 Item_ApplyHealing(ItemSlot *it, DrawObjFull *o);
void Char_Heal(DrawObjFull *o, s32 k);
void func_0068FCB0(Actor *o, s32 k);
void Item_LogUseEventF2(ItemSlot *it, s32 mask, DrawObjFull *o);
s32 func_005870D0(ItemSlot *a);
s32 func_005870E0(ItemSlot *a);
s32 func_005871D0(ItemSlot *a);

DrawObjFull *Npc_FindByModel(s32 i);
void Item_UseOnce(DrawObjFull *o, s32 slot);
void RoomItem_RemoveSingleUse(s32 slot);
void Log_EventRecordWithValues();

/* File 2's copy of Item_UseOne: uses one of a carried weapon (an item with flag 1 in its row).

   When the game runs it: each time a character uses a weapon.
   In: slot, the item slot; mode, passed on to the cost check (ItemSlot_TakeUseCostF2). Out: 0 nothing happened (the
   slot is empty or used up: then flag 0x40 goes on); 1 one was used; 2 the last one was used and the item is gone
   (only items with flag 0x40000 go); 3 the cost check answered 3.
   The cost check answers 1 when one should come off the count.
   Name: worked out from what it does (the same name as File 1's copy).

   Games: File 2 only.
   Versions: Japanese. */
s8 Item_UseOne(s32 slot, s32 mode) {
    s32 tf;
    s16 cnt;
    s32 r = 0;
    s8 res = 0;
    ItemSlot *it = &gRoomItems[(u8)slot];

    it->flags &= ~0x40;
    if (it->active == 0 || it->count <= 0) {
        it->flags |= 0x40;
        return 0;
    }
    if (it->owner != 0) {
        tf = ItemSlot_TypeInfo(it)->flags;
        if (tf & 1) {
            r = (s8)ItemSlot_TakeUseCostF2(it, mode);
        }
        cnt = it->count;
        if (cnt > 0) {
            if (r != 0) {
                if ((s8)r == 1) {
                    it->count = cnt - 1;
                }
                res = 1;
                if (it->count <= 0 && (tf & 0x40000)) {
                    ItemSlot_UseUp(slot);
                    res = 2;
                }
            }
        }
        if ((s8)r == 3) {
            res = 3;
        }
    }
    return res;
}

/* File 2's copy of Item_UseOnCharacter: uses an item on a character (a herb or medicine heals, an item with flag
   8 is used in the room).

   What the player sees: the character uses the item, and its count goes down; the last one used is gone.
   When the game runs it: when a player or partner uses an item on itself or another character.
   In: slot, the item slot; o, the character it is used on (it remembers the item's number). Out: 0 nothing happened;
   1 one was used; 2 the item is gone; 3 the effect answered 3.
   When anything happened, the player at this machine starts the scenario's event for the item.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 2 only.
   Versions: Japanese. */
s8 Item_UseOnCharacter(s32 slot, DrawObjFull *o) {
    s32 tf;
    s16 cnt;
    s32 r = 0;
    s8 res = 0;
    ItemSlot *it = &gRoomItems[(u8)slot];

    if (it->active == 0 || it->count <= 0) {
        return 0;
    }
    if (o != NULL) {
        FIELD(o, u16, 0xCBE) = it->itemId;
    }
    if (it->owner != 0) {
        tf = ItemSlot_TypeInfo(it)->flags;
        switch (tf & 0xC) {
        case 4:
            r = (s8)Item_ApplyHealing(it, o);
            break;
        case 8:
            r = (s8)Item_PutDownWithinLimit(it, o);
            break;
        }
        cnt = it->count;
        if (cnt > 0) {
            if (r != 0) {
                if ((s8)r == 1) {
                    it->count = cnt - 1;
                }
                res = 1;
                if (is_locally_controlled_actor(o) == 1) {
                    trigger_scenario_event(it->itemId);
                }
                if (it->count <= 0 && (tf & 0x40000)) {
                    ItemSlot_UseUp(slot);
                    res = 2;
                }
            }
        }
        if ((s8)r == 3) {
            res = 3;
        }
        if ((s8)r == 4) {
            res = 2;
        }
    }
    return res;
}

/* File 2's copy of Item_ApplyHealthEffects: heals and cures a player's character with a herb or medicine.

   What the player sees: health goes up and ailments go away. When the item was used on someone else, that character
   reacts (func_0068FCB0 with 2 after a cure of status bit 1, else 3; what it shows is not known yet).
   When the game runs it: from Item_UseOnCharacter, for items with flag 4.
   In: it, the item slot; o, the character. Out: 1 when anything happened, 0 when not (no character, not a player's
   character, or one whose status has any of the bits 0x1E0).

   Pieces: as in File 1's Item_ApplyHealthEffects (item_swap_and_health_effects.c): heal (300 under status bit 8, else
   the item's amount in D_007183E8; three quarters of that when the rule switch gRuleBits 8 is on), set one of three
   marks, cure status bit 1 or 2, then Char_Heal for the mix cured and record the use.

   Name: worked out from what it does.
   How the games differ: File 2 has no Daylight case, heals players' characters only, can heal less under a rule, and
   shows the reaction.

   Written this way so it rebuilds the original exactly; the game plays the same. match: gRuleBits must be a named
   symbol (a plain address literal lets the compiler copy the load's lui into the delay slot of the branch before it).

   Games: File 2 only.
   Versions: Japanese. */
s32 Item_ApplyHealing(ItemSlot *it, DrawObjFull *o) {
    s32 changed = 0;
    s32 bits = 0;
    s32 res = 0;
    u16 f;
    s16 amount;

    if (o == NULL) {
        return 0;
    }
    if (o->type != ACTOR_TYPE_PLAYER) {
        return 0;
    }
    if (o->status & 0x1E0) {
        return 0;
    }
    f = ItemSlot_TypeInfo(it)->unkA[0];
    if (o->maxHp > o->hp) {
        if (f & 1) {
            if (o->status & 8) {
                amount = 300;
            } else {
                amount = D_007183E8[it->itemId];
            }
            if (gRuleBits[0] & 8) {
                amount = 0.75f * amount;
            }
            o->hp += amount;
            changed = 1;
            if (o->maxHp < o->hp) {
                o->hp = o->maxHp;
            }
            res |= 1;
        }
    }
    if (f & 0xE) {
        if (f & 2) {
            o->flags |= 0x20;
        } else if (f & 4) {
            o->flags |= 8;
        } else if (f & 8) {
            o->flags |= 0x10;
        }
        changed = 1;
        res |= 2;
    }
    if (f & 0x10) {
        if (o->status & 1) {
            bits |= 2;
            changed = 1;
            res |= 4;
        }
    }
    if (f & 0x20) {
        if (o->status & 2) {
            bits |= 4;
            changed = 1;
            res |= 8;
        }
    }
    if (changed != 0) {
        switch (bits) {
        case 1:
            Char_Heal(o, 1);
            break;
        case 2:
            Char_Heal(o, 2);
            break;
        case 4:
            Char_Heal(o, 3);
            break;
        case 7:
            Char_Heal(o, 4);
            break;
        case 6:
            Char_Heal(o, 5);
            break;
        case 3:
            Char_Heal(o, 6);
            break;
        case 5:
            Char_Heal(o, 7);
            break;
        case 8:
            Char_Heal(o, 8);
            break;
        case 15:
            Char_Heal(o, 9);
            break;
        }
        if (is_locally_controlled_actor(o) == 1 || is_session_offline() == 1) {
            if (it->owner - 1 != o->kind) {
                if (bits == 2) {
                    func_0068FCB0(&o->actor, 2);
                } else {
                    func_0068FCB0(&o->actor, 3);
                }
            }
        }
        Item_LogUseEventF2(it, res, o);
    }
    return changed;
}

/* File 2's copy of ItemSlot_CanUseByTypeFlag: says whether a character can use a carried item now, by the test for the
   first of these flags its row has: 4 (healing), 1 (weapon), 8 (used in the room: Item_CanUseInRoom), 0x40.

   In: slot, the item slot; who, the character. Out: nonzero when it can be used; 0 when not, or when the slot is empty,
   used up or not carried.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Item_CanUse(u8 slot, DrawObjFull *who) {
    s32 r;
    ItemSlot *a;
    u32 flags;

    a = &gRoomItems[slot];
    r = 0;

    if (a->active == 0 || a->count <= 0) {
        return 0;
    }
    if (a->owner != 0) {
        flags = ItemSlot_TypeInfo(a)->flags;
        if (flags & 4) {
            r = (s8)func_005870D0(a);
        } else if (flags & 1) {
            r = (s8)func_005870E0(a);
        } else if (flags & 8) {
            r = (s8)Item_CanUseInRoom(a, who);
        } else if (flags & 0x40) {
            r = (s8)func_005871D0(a);
        }
    }
    return r;
}

/* Online: does on this machine an item operation another player's machine reported (File 2's own copy of
   File 1's Item_RunRemoteOperation in inventory.c, with two more operations).

   In: slot, the item slot; who, the character (0-3 a player, from 4 a computer-run one); op, the operation; pos, the
   place (for operation 3). Out: nothing.
   The operations: 0 use one, 1 use it once (Item_UseOnce), 2 take it out and close the gap, 3 put a placed item down, 4
   remove a single-use item (RoomItem_RemoveSingleUse), 5 turn it into its next item, 6 TimeBomb_GoOff (not known
   yet), 7 an item burns out (TimeBomb_End).
   Name: worked out from what it does; File 1's copy in inventory.c has the same name.

   Games: File 2 only.
   Versions: Japanese. */
void Item_RunRemoteOperation(s32 slot, u8 who, u8 op, f32 *pos) {
    DrawObjFull *o;

    if (is_session_submode_1_or_2()) {
        if (who < 4) {
            o = &gPlayers[who];
        } else {
            o = Npc_FindByModel(who - 4);
        }
        switch (op) {
        case 0:
            ItemSlot_UseOne(o, slot);
            break;
        case 1:
            Item_UseOnce(o, slot);
            break;
        case 2:
            ItemSlot_UseUpAndCloseGapF2(o, slot);
            break;
        case 3:
            Item_PutDownPlaced(o, slot, pos);
            break;
        case 4:
            RoomItem_RemoveSingleUse(slot);
            break;
        case 5:
            ItemSlot_TurnIntoNextItem(o, slot);
            break;
        case 6:
            TimeBomb_GoOff(slot);
            break;
        case 7:
            TimeBomb_End(o, slot);
            break;
        }
    }
}

/* Records an item use in the player's file (File 2's copy of File 1's Item_LogUseEvent).

   When the game runs it: after a healing item worked.
   In: it, the item slot; mode, what happened (Item_ApplyHealing's bits: 1 healed, 2 a mark set, 4 status bit 1 cured,
   8 status bit 2 cured); p, the character it was used on. Out: nothing.
   Only the holder's own machine records. Used on someone else: event 0x1F with that character and model. Otherwise
   event 4 (status bit 2 cured), 3 (status bit 1 cured), 2 (an anti-virus), or 1 (healing).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Item_LogUseEventF2(ItemSlot *it, s32 mode, DrawObjFull *p) {
    s32 id;

    if (is_locally_controlled_actor(&gPlayers[it->owner - 1])) {
        if (it->owner - 1 != p->kind) {
            Log_EventRecordWithValues(0x1F, (u16)((p->character & 0xF) << 12 | (p->npcModel & 0xFFF)), 0);
            return;
        }
        if (mode & 8) {
            Log_EventRecordWithValues(4, it->itemId, 0);
        } else if (mode & 4) {
            Log_EventRecordWithValues(3, it->itemId, 0);
        } else {
            if (mode & 2) {
                id = it->itemId;
                if (id == ITEM_ANTIVIRUS || id == ITEM_ANTIVIRUS_LARGE) {
                    Log_EventRecordWithValues(2, id, 0);
                    return;
                }
            }
            if (mode & 3) {
                Log_EventRecordWithValues(1, it->itemId, 0);
            }
        }
    }
}

/* Uses up `shots` of what is left in a weapon that keeps count; empty, it is marked so. Returns 1 when some were used.
   File 2 only. */
s8 ItemSlot_UseUpShots(s32 slot, DrawObjFull *o, s16 shots) {
    s8 weapon;
    s32 spent = 0;
    s16 left;
    s8 done = 0;
    ItemSlot *it = &gRoomItems[(u8)slot];

    it->flags &= ~0x40;
    if (it->active == 0 || it->count <= 0) {
        it->flags |= 0x40;
        return 0;
    }
    if (shots <= 0) {
        return 0;
    }
    if (it->owner != 0) {
        weapon = ItemSlot_GetWeapon(slot);
        if (weapon <= 0 || !(gWeapons[weapon].flags & 8)) {
            return 0;
        }
        if (ItemSlot_TypeInfo(it)->flags & 1) {
            spent = (s8)ItemSlot_SpendCount(it, shots);
        }
        left = it->count;
        if (left > 0 && spent != 0) {
            if ((s8)spent == 1) {
                it->count = left - 1;
            }
            done = 1;
        }
    }
    return done;
}
