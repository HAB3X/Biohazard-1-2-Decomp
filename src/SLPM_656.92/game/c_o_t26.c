#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

/* Counts the active, unowned, flagged item slots of a group and content. */
s8 func_0058AC30(u8 a, u16 b) {
    s8 n = 0;
    s32 i;
    ItemSlot *it = D_003967D0;

    for (i = 0; i < 0x100; i++, it++) {
        if (it->active != 0 && it->owner == 0 && (it->flags & 1) && *(u8 *)((u8 *)it + 1) == a && it->unk6 == b && it->owner == 0) {
            n++;
        }
    }
    return n;
}
