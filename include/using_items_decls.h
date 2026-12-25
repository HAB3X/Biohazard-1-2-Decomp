/* BOTH GAMES | include > using_items_decls.h */
#ifndef USING_ITEMS_DECLS_H
#define USING_ITEMS_DECLS_H

#include "common.h"
#include "partner_ai.h"

/* George: what his Medical Set (0x195) combines with: Recovery Base, Blue Herb, Blue+Red, Green+Blue,
   Green+Green+Blue, Green+Red+Blue */
extern ItemIds6 D_0083A248;
/* what cures poison, best first: Green+Red+Blue, Green+Green+Blue, Green+Blue, Blue Herb, Blue+Red, Antidote */
extern ItemIds6 D_0083A258;
s16 Char_GetHeldWeaponKind(DrawObjFull *o);
#ifdef VERSION_F2
void load_partner_carried_items(DrawObjFull *obj);
#endif
typedef struct {
    u16 v[5];
} ItemIds5;
typedef struct {
    u16 v[10];
} ItemIds10;
/* five herbs, each put into the item at the same place of D_0083A238: Red, Blue, Green, Red, Red */
extern ItemIds5 D_0083A228;
extern ItemIds5 D_0083A238; /* the items they go into: Green+Blue, Green+Red, Blue+Red, Blue Herb, Green Herb */
extern ItemIds10 D_0083A270; /* the healing items, in order */

#endif
