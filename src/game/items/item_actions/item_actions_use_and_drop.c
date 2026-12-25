// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > items > item actions > item_actions_use_and_drop.c */
/* A character letting go of everything it carries, and the use of one item with another.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "doormot.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"
#include "actor_motion_step.h"
#include "collection_f2.h"
#include "inventory_screens_f2.h"
#include "game_items_decls.h"
#include "enums/character.h"
#include "enums/actor_type.h"
s32 ItemSlot_MovePairQuantity(u8 item, u8 other, s16 holder);
s32 Char_LetGoOfItem(DrawObjFull *o, u8 slot);
void Char_TidyItems(DrawObjFull *p);
void func_005C41A0(DrawObjFull *o);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
#ifdef VERSION_F2
#else
#endif

#ifdef VERSION_F2
void func_00631CE0(void);
typedef struct {
    u8 pad0[0x10AC];
    u8 held[3];         /* 0x10AC */
    u8 pad10AF[0x10B6 - 0x10AF];
    u8 extra;           /* 0x10B6 */
} HeldView;
#endif
/* Character o lets go of all its items, as when it goes down: the item in hand is put away, and the first time only
   its four item places (and Yoko's rucksack) go into the list of items others can take from it
   (Item_AppendOwnedToBank), and the places are emptied. The character's flag 0x2000000 ("items already dropped") makes
   sure this happens once.
   In: a 0: run on o's own machine only; 1: on the others only; else always. Out: how many items went into the list, -1
   when there was nothing (or o is not a player, or this machine skips it). Except in mode 1, o sets the note 0x2000
   ("dropped its items") in its item news (itemEvents), which its next update message carries to the other machines.

   How the games differ: File 2 also runs func_00631CE0 (not turned into C yet; what it does is not known) on o's own
   machine, and for a character the computer plays lets go of the three items it holds and its extra one (kept in
   File 2's longer character record at 0x10AC and 0x10B6; HeldView names those two places).
   Runs when a character dies: killed, held down by an enemy, or sinking.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_DropHeldItems(DrawObjFull *o, s32 a) {
#ifdef VERSION_F2
    HeldView *view = (HeldView *)o;
#endif
    s32 n;
    s32 m;

    if (o->type != ACTOR_TYPE_PLAYER) {
        return -1;
    }
    /* Only players, and only on the machine the mode picks. */
    m = (u8)a;
    switch (m) {
    case 0:
        if (o->kind != gGame.playerNo) {
            return -1;
        }
#ifdef VERSION_F2
        func_00631CE0();
#endif
        break;
    case 1:
        if (o->kind == gGame.playerNo) {
            return -1;
        }
        break;
    }
    if (o->handItem != 0) {
        ItemSlot_PutAway(o->handItem);
        o->handItem = 0;
        o->weaponKind = 0;
    }
    /* The rest happens only once per character. */
    if (o->flags & 0x2000000) {
        return -1;
    }
    o->flags |= 0x2000000;
    if (o->items[0] == 0 && o->extraItems[0] == 0) {
        return -1;
    }
    /* The four slots, and Yoko's rucksack, go into the list others can take from. */
    n = (s8)Item_AppendOwnedToBank(o->kind, o->items, 4);
    if (o->character == CHARACTER_YOKO) {
        n = (s8)(n + Item_AppendOwnedToBank(o->kind, o->extraItems,
                0x20));
    }
#ifdef VERSION_F2
    if (o->isNpc != 0) {
        ItemSlot_Release(view->held[0], o->kind);
        ItemSlot_Release(view->held[1], o->kind);
        ItemSlot_Release(view->held[2], o->kind);
        ItemSlot_Release(view->extra, o->kind);
        view->held[0] = 0;
        view->held[1] = 0;
        view->held[2] = 0;
        view->extra = 0;
    }
#endif
    memset(o->items, 0, 4);
    memset(o->extraItems, 0, 0x20);
    if (m == 1) {
        return n;
    }
    o->itemEvents |= 0x2000;
    return n;
}

/* Closes the status screen and clears the "player busy with a screen" mark (gGame.unk1E[0]: while it holds a player's
   number + 1, room scripts treat that player as busy and ask it nothing).
   Runs when a door, a shutter or a story event cuts the status screen short.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void ItemMenu_CloseStatus(void) {
    gGame.unk1E[0] = 0;
    close_status_menu();
}

/* Character o uses item with other (as when ammunition fills a weapon): the count moves between them.
   In: mode 0: run on o's own machine only; mode 1: on the others only (computer-run characters skip the test);
   holder, despite its name, the amount to move (ItemSlot_MovePairQuantity's n; also kept in o->itemHolder for the
   update message).
   Out: 0 nothing moved; 1 done; 3 other was used up (o lets go of it); -1 when this machine skips it. The code also
   handles 2 (item used up), but the move functions never answer 2. Except in mode 1, o sets the note 0x1000 ("used an
   item with another") in its item news (itemEvents), which its next update message carries to the other machines.
   Runs during the loading actions, and when another player's machine reports one.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s8 Char_UseItem(DrawObjFull *o, u8 mode, u8 item, u8 other, s16 holder) {
    s8 r = 0;
    s8 k;

    if (o->type != ACTOR_TYPE_NPC) {
        switch (mode) {
        case 0:
            if (o->kind != gGamePlayerNo[0]) {
                return -1;
            }
            break;
        case 1:
            if (o->kind == gGamePlayerNo[0]) {
                return -1;
            }
            break;
        }
    }
    k = ItemSlot_MovePairQuantity(item, other, holder);
    switch (k) {
    case 0:
        return 0;
    case 1:
        r = 1;
        break;
    case 2:
        r = 2;
        Char_LetGoOfItem(o, item);
        Char_TidyItems(o);
        break;
    case 3:
        r = 3;
        Char_LetGoOfItem(o, other);
        Char_TidyItems(o);
        break;
    }
    if (mode == 1) {
        return r;
    }
    o->itemEvents |= 0x1000;
    o->itemA = item;
    o->itemB = other;
    o->itemHolder = holder;
    return r;
}

/* Lets player o move again once the map screen closes. While a screen keeps a player busy, gGame.unk1E[0] (read
   here as D_0048BF7E[0]) holds that player's number + 1 (1-4); when it is o's and the map screen is no longer up
   (func_006AC490, which other code reads as "map screen up"), the mark is cleared. With the debug switch D_0023BB98
   at 1 nothing happens: that path closes the status screen only for a mark of 0, which cannot be the case there.
   When it runs: once a frame for each character this machine runs (Player_Step).
   @bug: the debug path's close_status_menu can never run (the mark is 1-4 there, never 0).

   Games: File 1 only.
   Versions: Japanese. */
void func_005C41A0(DrawObjFull *o) {
    s32 w;
    s32 k;

    if (o->type != ACTOR_TYPE_PLAYER) {
        return;
    }
    w = D_0048BF7E[0];
    k = o->kind + 1;
    if (k != w) {
        return;
    }
    switch (w) {
    case 1:
    case 2:
    case 3:
    case 4:
        switch (D_0023BB98) {
        case 1:
            goto one;
        default:
            if (k == w && !func_006AC490()) {
                D_0048BF7E[0] = 0;
            }
            return;
        }
        break;
    default:
        break;
    }
    return;
one:
    if (w == 0) {
        close_status_menu();
    }
}
