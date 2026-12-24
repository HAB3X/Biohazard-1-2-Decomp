/* BOTH GAMES | game > items > item actions > item_actions_4.c */
/* Giving, taking and swapping items between characters and the room. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "savedtarget.h"
#include "enemy_update.h"
#include "engine_sound_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "player_movement.h"
#include "game_items_item_actions_f2_decls.h"

extern s32 D_0023BE94;
extern s16 D_0023BE90;
extern u8 D_00389748[];
s8 Item_UseOnCharacter(s32 slot, DrawObjFull *p);
char *Item_CopyRejectionText(s32 slot);
s32 Char_ItemActionBlocked(DrawObjFull *o, u8 what);
s32 ItemSlot_LacksFlag1(DrawObjFull *o, u8 slot);

/* Uses item slot of o on p from the item screen, remembers it, and shows the message that tells whether it worked.
   Returns the effect's result. In File 2 three items (0x3201, 0x2B02, 0x2CF4) that it cannot use take the "used" mark
   off again.
   Both games. */
s8 ItemScreen_UseOnCharacter(s32 slot, DrawObjFull *o, DrawObjFull *p) {
    s8 r = Item_UseOnCharacter(slot, p);

    o->usedSlot = slot;
    o->useItem = slot;
    o->itemEvents |= 0x10;
    o->itemA = p->kind;
    Char_TouchZones(o, 1, 2);
    switch (r) {
    case 0:
#ifdef VERSION_F2
        switch (gRoomItemId[(u8)slot][0]) {
        case 0x3201:
        case 0x2B02:
        case 0x2CF4:
            o->itemEvents &= ~0x10;
            break;
        }
        D_0023BE94 = (s32)func_005C5A20(slot);
#else
        D_0023BE94 = (s32)Item_CopyRejectionText(slot);
#endif
        D_0023BE90 = 0x78;
        set_item_message((void *)D_0023BE94, 0x78);
        break;
    case 1:
        if (D_00389748[gItemCursor[1]] != 7) {
            D_0023BE94 = (s32)format_selected_item_text();
            D_0023BE90 = 0x78;
            set_item_message((void *)D_0023BE94, 0x78);
        }
        break;
    case 2:
        if (D_00389748[gItemCursor[1]] != 7) {
            D_0023BE94 = (s32)format_selected_item_text();
            D_0023BE90 = 0x78;
            set_item_message((void *)D_0023BE94, 0x78);
        }
        break;
    }
    return r;
}

/* Starts action 1 step 0x2F with the chosen item when the item's type and o's state allow it. Always returns 1.
   Both games. */
s32 Char_StartItemStep2F(DrawObjFull *o, u8 *m) {
    if (Char_ItemActionBlocked(o, 1)) {
        return 1;
    }
    switch ((u8)ItemSlot_LacksFlag1(o, m[0])) {
    case 0:
        if ((o->status & VER(0x1B8, 0x168)) == 0 && o->act[1] != 0x2F) {
            o->useItem = m[0];
            o->itemEvents |= 0x40;
            o->act[0] = 1;
            o->act[1] = 0x2F;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            if (o->handItem != o->useItem) {
                play_bank_sound_default(6, 0);
            }
        }
        break;
    case 1:
    case 2:
        break;
    }
    return 1;
}
