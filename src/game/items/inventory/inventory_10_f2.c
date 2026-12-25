/* FILE 2 ONLY | game > items > inventory > inventory_10_f2.c */
/* Carried items: picking up, swapping, using up, sending to other players. */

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

/* Uses up one of a carried item whose type has flag 1, as ItemSlot_TakeUseCostF2 answers. Returns 0 nothing done, 1 done, 2 the
   last one is gone, 3 for ItemSlot_TakeUseCostF2's answer 3; flag 0x40 marks an empty slot.
   File 2 only. */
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

/* Uses a carried item on a character: healing items (type flag 4) through Item_ApplyHealing, those of flag 8 through
   Item_PutDownWithinLimit, taking one off the count. Returns 0 nothing done, 1 done, 2 the last one is gone, 3 for the
   answer 3.
   File 2 only. */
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

/* Uses a healing item's effect on a character (File 2 only): heals (300, or the item's own amount by table; three
   quarters of it in the mode gRuleBits bit 3 sets), cures what the item's flags say (status bits in unkBA4) and picks
   the notification by the effect's bits.
   match: gRuleBits must be a named symbol (a plain address literal lets the compiler copy the load's lui into the
   delay slot of the branch before it).
   File 2 only. */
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

/* Whether a carried item can be used by the character, as the check for its type answers (type flag 4, 1, 8 or 0x40); 0
   for an empty or used-up slot.
   File 2 only. */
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

/* In an online session, runs the item operation for the player the message names (File 1's
   dispatch_routed_resource_operation, with two more operations).
   File 2 only. */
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

/* Logs the use of our player's item (File 1's Item_LogUseEvent). On somebody
   else the other character and its model are sent together.
   File 2 only. */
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
