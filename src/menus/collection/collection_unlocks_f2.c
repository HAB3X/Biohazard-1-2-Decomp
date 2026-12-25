// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | menus > collection > collection_unlocks_f2.c */
/* DEMO.BIN, File 2 only: parts of the COLLECTION's shop (listscreen_f2.c), where the player spends points on extras:
   the texts of its list rows, the unlock marks a bought entry sets, and the list of music the sound player offers. The
   row texts are stored scrambled (every bit flipped, decode_ff_xor_message_string).
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "options.h"
#include "collection.h"
#include "demoui.h"
#include "object.h"
#include "collection_f2.h"
#include "shared_decls.h"
#include "menus_collection_types.h"
#include "src/engine/memory_cards/save_work.h"
#include "menus_collection_decls.h"
#include "menus_title_screen_decls.h"
#include "lobby_rooms_and_floors_f2_decls.h"
#include "menus_collection_f2_decls.h"

/* Copies row i of the second list (its name and its text, unscrambled) into the screen's two text lines (w + 0xB0 and w
   + 0x1B0). Does nothing for a row past the list's end. Runs when the shop's sound player draws (Shop_DrawSoundPlayer).
   Games: File 2 only.
   Versions: Japanese. */
void func_0054D140(u8 *w, u32 i) {
    CollectionRow *r;

    if (i < gCollectionWork->unk2264) {
        r = gCollectionWork->unk2260;
        r += i;
        decode_ff_xor_message_string(r->name, (char *)w + 0xB0);
        decode_ff_xor_message_string(r->text, (char *)w + 0x1B0);
    }
}

/* Marks entry i's picture as unlocked: sets its bit in the picture table D_00311D38 (byte items[0], bit items[1] - 1).
   Runs when the player leaves the shop after buying (Shop_ApplyAndLeave).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Collection_UnlockPicture(u32 i) {
    CollectionEntry *e;

    if (i < gCollectionWork->entryCount) {
        e = gCollectionWork->unk2248;
        e += i;
        D_00311D38[e->items[0]] |= (u8)(1 << (e->items[1] - 1));
    }
}

/* For each item of entry i, finds its file in the unlock file list (D_0035A080, ended by id 999) and sets that file's
   bit in the system save, so it stays unlocked. Runs when the player leaves the shop after buying (Shop_ApplyAndLeave).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionEntry_MarkUnlockedFiles(u32 i) {
    CollectionEntry *e;
    s32 j;
    UnlockFile *f;
    s32 n;
    s32 k;
    u8 *p;
    u8 id;

    if (i < gCollectionWork->entryCount) {
        e = gCollectionWork->unk2248;
        e += i;
        n = e->n;
        p = e->items;
        for (j = 0; j < n; p += 4, j++) {
            id = p[2];
            /* Find the item's file in the list; k is its place there. */
            for (f = D_0035A080, k = 0; f->id != 999; f++, k++) {
                if (f->id == id) {
                    break;
                }
            }
            /* Found: set bit k of the save's unlock words (32 bits a word, from word 4). */
            if (f->id != 999) {
                ((u32 *)gSystemSave)[(k >> 5) + 4] |= 1 << (k % 32);
            }
        }
    }
}

/* Sets bit n of the second unlock byte (D_00311D55). Runs when an entry is unlocked (Collection_UnlockEntry).
   Games: File 2 only.
   Versions: Japanese. */
void func_0054D8C0(s32 n) {
    D_00311D55[0] |= (u8)(1 << n);
}

/* Sets the given bits of the first unlock byte (D_00311D53). Runs when an entry is unlocked (Collection_UnlockEntry).
   Games: File 2 only.
   Versions: Japanese. */
void func_0054D8F0(s32 bits) {
    D_00311D53[0] |= (u8)bits;
}

#pragma push
#pragma optimization_level 4    /* match: at the file's level the bit and the addresses are set up in another order */
/* Sets flag n in both unlock flag tables (D_003130BC and D_00312758; 32 flags to each 4-byte word). Runs when an entry
   is unlocked (Collection_UnlockEntry).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Unlock_SetFlag(s32 n) {
    s32 w = n >> 5;
    u32 bit = 1 << (n % 32);

    D_003130BC[w] |= bit;
    D_00312758[w] |= bit;
}
#pragma pop

/* Copies row i of the first list (the movies) into the screen's two text lines, as func_0054D140 does for the second
   list. Runs when the shop draws its movie list (Shop_DrawMovieList).
   Games: File 2 only.
   Versions: Japanese. */
void func_0054DC70(u8 *w, u32 i) {
    CollectionRow *r;

    if (i < gCollectionWork->unk225C) {
        r = gCollectionWork->unk2258;
        r += i;
        decode_ff_xor_message_string(r->name, (char *)w + 0xB0);
        decode_ff_xor_message_string(r->text, (char *)w + 0x1B0);
    }
}

/* Makes the sound player's list: of the 14 pieces of music (D_00565450), those unlocked (Collection_IsFlagSet(3, ...)),
   with the one picked before (l->sel) still picked. With four or more it keeps the picked one in the four rows shown.
   Runs on the sound player's steps (Shop_SoundPlayerStep).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void UnlockList_Build(ShopWork *l) {
    u16 i;
    u16 n;
    UnlockItem *it;

    l->pick = 0;
    for (n = 0, i = 0; i < 14; i++) {
        it = &D_00565450[i];
        if (Collection_IsFlagSet(3, it->n) != 0) {
            l->shown[n].id = it->id;
            l->shown[n].setting = 0;
            if (i == l->sel) {
                l->pick = n;
            }
            n++;
        }
    }
    l->nShown = n;
    /* Choose the top row shown: 0 for a short list, else so that the picked one shows among the four. */
    if (n < 4) {
        l->pickTop = 0;
    } else if (n - l->pick >= 4) {
        l->pickTop = l->pick;
    } else {
        l->pickTop = n - 4;
    }
}
