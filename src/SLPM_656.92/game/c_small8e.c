/* GAME.BIN (File 2): the check of whether a room item still applies. */

#include "common.h"
#include "object.h"
#include "item.h"

ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
s32 func_005870D0(ItemSlot *a);
s32 func_005870E0(ItemSlot *a);
s32 func_005870F0(ItemSlot *a, DrawObjFull *who);
s32 func_005871D0(ItemSlot *a);

/* Whether room item `slot` still applies to the character: 0 for an empty or expired slot, otherwise the answer of
   the check its item type's flags (4, 1, 8 or 0x40) select. */
s32 func_00586FD0(u8 slot, DrawObjFull *who) {
    s32 r;
    ItemSlot *a;
    u32 flags;

    a = &D_003967D0[slot];
    r = 0;

    if (a->active == 0 || a->unk24 <= 0) {
        return 0;
    }
    if (a->owner != 0) {
        flags = ItemSlot_TypeInfo(a)->flags;
        if (flags & 4) {
            r = (s8)func_005870D0(a);
        } else if (flags & 1) {
            r = (s8)func_005870E0(a);
        } else if (flags & 8) {
            r = (s8)func_005870F0(a, who);
        } else if (flags & 0x40) {
            r = (s8)func_005871D0(a);
        }
    }
    return r;
}
