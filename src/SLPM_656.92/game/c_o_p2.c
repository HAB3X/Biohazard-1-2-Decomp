#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"

ItemInfo *ItemSlot_TypeInfo(ItemSlot *e);
void ItemSlot_UseUp(s32 slot);
s32 func_00586CC0(ItemSlot *it, s32 mode);
s32 func_00586940(ItemSlot *it, void *o);
s32 func_00586DD0(ItemSlot *it, void *o);
s32 is_locally_controlled_actor_candidate(void *o);
void func_0034B330(u16 id);

s8 apply_owned_resource_quantity_policy_and_classify_depletion_candidate(s32 slot, s32 mode) {
    s32 tf;
    s16 cnt;
    s32 r = 0;
    s8 res = 0;
    ItemSlot *it = &D_003967D0[(u8)slot];

    it->flags &= ~0x40;
    if (it->active == 0 || it->unk24 <= 0) {
        it->flags |= 0x40;
        return 0;
    }
    if (it->owner != 0) {
        tf = ItemSlot_TypeInfo(it)->flags;
        if (tf & 1) {
            r = (s8)func_00586CC0(it, mode);
        }
        cnt = it->unk24;
        if (cnt > 0) {
            if (r != 0) {
                if ((s8)r == 1) {
                    it->unk24 = cnt - 1;
                }
                res = 1;
                if (it->unk24 <= 0 && (tf & 0x40000)) {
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

s8 apply_owned_resource_effect_by_exact_template_mask_candidate(s32 slot, void *o) {
    s32 tf;
    s16 cnt;
    s32 r = 0;
    s8 res = 0;
    ItemSlot *it = &D_003967D0[(u8)slot];

    if (it->active == 0 || it->unk24 <= 0) {
        return 0;
    }
    if (o != NULL) {
        *(u16 *)((u8 *)o + 0xCBE) = it->unk6;
    }
    if (it->owner != 0) {
        tf = ItemSlot_TypeInfo(it)->flags;
        switch (tf & 0xC) {
        case 4:
            r = (s8)func_00586940(it, o);
            break;
        case 8:
            r = (s8)func_00586DD0(it, o);
            break;
        }
        cnt = it->unk24;
        if (cnt > 0) {
            if (r != 0) {
                if ((s8)r == 1) {
                    it->unk24 = cnt - 1;
                }
                res = 1;
                if (is_locally_controlled_actor_candidate(o) == 1) {
                    func_0034B330(it->unk6);
                }
                if (it->unk24 <= 0 && (tf & 0x40000)) {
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
