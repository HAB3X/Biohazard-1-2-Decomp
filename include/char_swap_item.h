/* BOTH GAMES | include > char_swap_item.h */
#ifndef CHAR_SWAP_ITEM_H
#define CHAR_SWAP_ITEM_H

#include "common.h"
#include "object.h"

/* match: the numbers are declared as bytes here, so they are passed as the original passes them. */
s8 Char_SwapItemWithPlayer(DrawObjFull *o, u8 mode, u8 who, u8 a, u8 b);

#endif
