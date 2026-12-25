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
   (flag 0x2000000) its four slots (and Yoko's rucksack) go into the list of items others can take from it
   (Item_AppendOwnedToBank), and the slots are emptied.
   In: a 0: run on o's own machine only; 1: on the others only; else always. Out: how many items went into the list, -1
   when there was nothing (or o is not a player, or this machine skips it). Except in mode 1, o notes it (event
   0x2000).

   How the games differ: File 2 also calls func_00631CE0 on o's own machine, and for a character the computer plays
   lets go of the three items it holds and its extra one (HeldView).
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

/* Closes the status screen and clears gGame.unk1E[0].
   Runs when a door, a shutter or a story event cuts the status screen short.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void ItemMenu_CloseStatus(void) {
    gGame.unk1E[0] = 0;
    close_status_menu();
}

/* Character o uses item with other (as when ammunition fills a weapon): the count moves between them.
   In: mode 0: run on o's own machine only; mode 1: on the others only (NPCs skip the test); holder, who owns the
   items.
   Out: 0 nothing moved; 1 done; 2 item was used up (o lets go of it); 3 other was used up; -1 when this machine skips
   it. Except in mode 1, o notes the use (event 0x1000) for the others.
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

/* Ends the map screen's request for character o: when D_0048BF7E[0] holds o's player number + 1 (1-4) and
   func_006AC490 says it is done, the request is cleared. D_0023BB98 1 skips that.
   When it runs: once a frame for each character this machine runs (Player_Step).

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
