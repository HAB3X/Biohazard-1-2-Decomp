// cc: mwcps2-3.0b38-030307 -O3 -str readonly
#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "model.h"
#include "gamedecl.h"

static ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);

/* Returns the type record of an item slot, or the empty record for an unused slot. */
static ItemInfo *ItemSlot_TypeInfo(ItemSlot *e) {
    if (e == NULL || e->active == 0) {
        return &D_00716980[0x80];
    }
    if (e->type == 0xFF) {
        return &D_00716980[0x80];
    }
    return &D_00716980[e->type];
}
