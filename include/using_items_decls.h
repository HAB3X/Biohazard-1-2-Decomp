/* BOTH GAMES | include > using_items_decls.h */
#ifndef USING_ITEMS_DECLS_H
#define USING_ITEMS_DECLS_H

#include "common.h"
#include "partner_ai.h"

extern ItemIds6 D_0083A248; /* (character 3) what goes with her item 0x195 */
extern ItemIds6 D_0083A258; /* what cures poison, in order */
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
extern ItemIds5 D_0083A228; /* items that refill ... */
extern ItemIds5 D_0083A238; /* ... these */
extern ItemIds10 D_0083A270; /* the healing items, in order */

#endif
