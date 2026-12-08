#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
void ItemSlot_UseUp(u8 i);
typedef struct ContentProps {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} ContentProps;
extern u8 D_00716510[600];
extern ContentProps D_00716100[];

s32 func_00588340(ItemSlot *dst, ItemSlot *src, s16 amount);
u16 func_00589890(u16 id);
u16 func_00589920(u16 id);

/* Moves up to a given amount from one item slot to another within the second slot's capacity; returns 0, 1, or 3
   when the source is used up. */
s32 func_00588340(ItemSlot *dst, ItemSlot *src, s16 amount) {
    s32 r = 0;
    s16 amt = amount;
    s32 cur;
    s32 max;
    s32 space;

    max = ItemSlot_TypeInfo(dst)->max;
    cur = dst->unk24;
    space = max - cur;
    if (space < amt) {
        amt = space;
    }
    if (cur < max) {
        if (amt > 0 && src != NULL && src->unk24 > 0) {
            if (amt <= src->unk24) {
                dst->unk24 += amt;
                src->unk24 -= amt;
            } else {
                dst->unk24 += src->unk24;
                src->unk24 = 0;
            }
            r = 1;
            if (src->unk24 <= 0) {
                ItemSlot_UseUp(src->index);
                r = 3;
            }
        }
    }
    return r;
}

u16 func_00589890(u16 id) {
    u16 r = 0;
    s16 key;
    s16 type;
    s16 inner;

    if (id >= 10000) {
        inner = id % 100 + 500;
    } else {
        inner = id;
    }
    key = inner;
    if (key >= 0 && key < 600) {
        type = D_00716510[key];
        r = D_00716100[type].unk2;
    }
    return r;
}

u16 func_00589920(u16 id) {
    u16 r = 0;
    s16 key;
    s16 type;
    s16 inner;

    if (id >= 10000) {
        inner = id % 100 + 500;
    } else {
        inner = id;
    }
    key = inner;
    if (key >= 0 && key < 600) {
        type = D_00716510[key];
        r = D_00716100[type].unk4;
    }
    return r;
}
