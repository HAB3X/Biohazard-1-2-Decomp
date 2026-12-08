#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"

ItemInfo *ItemSlot_TypeInfo(ItemSlot *e);
s32 is_idle(void);
s32 is_locally_controlled_actor(void *o);
void restore_actor_by_mode(void *o, s32 k);
void func_0068FCB0(void *o, s32 k);
void func_0058B220(ItemSlot *it, s32 mask, void *o);
extern s16 D_007183E8[];
extern u8 D_0048C026[];

/* Uses a healing item's effect on a character (File 2 only): heals (300, or the item's own amount by table; three
   quarters of it in the mode D_0048C026 bit 3 sets), cures what the item's flags say (status bits in unkBA4) and picks the
   notification by the effect's bits.
   match: D_0048C026 must be a named symbol (a plain address literal lets the compiler copy the load's lui into the
   delay slot of the branch before it). */
s32 func_00586940(ItemSlot *it, DrawObjFull *o) {
    s32 changed = 0;
    s32 bits = 0;
    s32 res = 0;
    u16 f;
    s16 amount;

    if (o == NULL) {
        return 0;
    }
    if (o->type != 0) {
        return 0;
    }
    if (o->unkBA0 & 0x1E0) {
        return 0;
    }
    f = ItemSlot_TypeInfo(it)->unkA[0];
    if (o->unk546 > o->unk544) {
        if (f & 1) {
            if (o->unkBA0 & 8) {
                amount = 300;
            } else {
                amount = D_007183E8[it->unk6];
            }
            if (D_0048C026[0] & 8) {
                amount = 0.75f * amount;
            }
            o->unk544 += amount;
            changed = 1;
            if (o->unk546 < o->unk544) {
                o->unk544 = o->unk546;
            }
            res |= 1;
        }
    }
    if (f & 0xE) {
        if (f & 2) {
            o->unkBA4 |= 0x20;
        } else if (f & 4) {
            o->unkBA4 |= 8;
        } else if (f & 8) {
            o->unkBA4 |= 0x10;
        }
        changed = 1;
        res |= 2;
    }
    if (f & 0x10) {
        if (o->unkBA0 & 1) {
            bits |= 2;
            changed = 1;
            res |= 4;
        }
    }
    if (f & 0x20) {
        if (o->unkBA0 & 2) {
            bits |= 4;
            changed = 1;
            res |= 8;
        }
    }
    if (changed != 0) {
        switch (bits) {
        case 1: restore_actor_by_mode(o, 1); break;
        case 2: restore_actor_by_mode(o, 2); break;
        case 4: restore_actor_by_mode(o, 3); break;
        case 7: restore_actor_by_mode(o, 4); break;
        case 6: restore_actor_by_mode(o, 5); break;
        case 3: restore_actor_by_mode(o, 6); break;
        case 5: restore_actor_by_mode(o, 7); break;
        case 8: restore_actor_by_mode(o, 8); break;
        case 15: restore_actor_by_mode(o, 9); break;
        }
        if (is_locally_controlled_actor(o) == 1 || is_idle() == 1) {
            if (it->owner - 1 != o->kind) {
                if (bits == 2) {
                    func_0068FCB0(o, 2);
                } else {
                    func_0068FCB0(o, 3);
                }
            }
        }
        func_0058B220(it, res, o);
    }
    return changed;
}
