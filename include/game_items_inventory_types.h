/* BOTH GAMES | include > game_items_inventory_types.h */
#ifndef GAME_ITEMS_INVENTORY_TYPES_H
#define GAME_ITEMS_INVENTORY_TYPES_H

#include "common.h"

typedef struct ContentProps {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} ContentProps;

typedef struct {
    s16 with;           /* the other item's id */
    s16 arg;
    s16 kind;           /* how they combine (Item_Combine) */
} ItemCombo;

#endif
