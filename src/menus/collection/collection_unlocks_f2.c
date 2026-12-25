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

/* Copies piece of music i of the sound player's list (its title and its text, unscrambled) into the window's title
   line and text line. Does nothing past the list's end. Runs each frame the sound player's window draws
   (Shop_DrawSoundPlayer); you see the picked piece's title and text.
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

/* Unlocks the costume shop entry i gives: the entry names a character and a costume number, and this switches on that
   costume's mark in the save (save byte 8 + the character, the same marks build_row_entry_lists reads to list a
   character's costumes). Runs when the player leaves the shop after buying (Shop_ApplyAndLeave); the costume can then
   be picked on the select screen.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Collection_UnlockCostume(u32 i) {
    CollectionEntry *e;

    if (i < gCollectionWork->entryCount) {
        e = gCollectionWork->unk2248;
        e += i;
        D_00311D38[e->items[0]] |= (u8)(1 << (e->items[1] - 1));
    }
}

/* For each thing shop entry i gives, finds it in the list of unlockable files (ended by id 999) and switches on its
   mark in the save, so it stays unlocked. Runs when the player leaves the shop after buying (Shop_ApplyAndLeave).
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
            /* Found: switch on mark k in the save. The marks start at save byte 16, 32 marks to each 4 bytes. */
            if (f->id != 999) {
                ((u32 *)gSystemSave)[(k >> 5) + 4] |= 1 << (k % 32);
            }
        }
    }
}

/* Switches on mark n of the save's second unlock byte (save byte 0x25; one mark per bit, 8 to the byte). What these
   marks unlock on screen is not known yet. Runs when the player leaves the shop with bonus entry 0 or 1 bought
   (Collection_UnlockEntry gives n = 2 or 3).
   Games: File 2 only.
   Versions: Japanese. */
void func_0054D8C0(s32 n) {
    D_00311D55[0] |= (u8)(1 << n);
}

/* Switches on marks of the save's first unlock byte (save byte 0x23; one mark per bit). The select screen reads three
   of them (build_select_listsF2): mark 0, mark 2 (one more place on the character wheels) and mark 3. Runs when the
   player leaves the shop with bonus entry 2, 3 or 4 bought (Collection_UnlockEntry gives the marks worth 4, 1 and 8).
   Games: File 2 only.
   Versions: Japanese. */
void func_0054D8F0(s32 bits) {
    D_00311D53[0] |= (u8)bits;
}

#pragma push
/* match: built at the compiler's level 4 (the line below); at the file's own level the code comes out in
   another order. */
#pragma optimization_level 4    /* match: at the file's level the bit and the addresses are set up in another order */
/* Switches on unlock mark n in two tables of marks kept in the save (32 marks to each 4 bytes). What the marks unlock
   on screen is not known yet. Runs when the player leaves the shop with bonus entry 5 to 10 bought
   (Collection_UnlockEntry gives marks 6 to 11).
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

/* Copies movie i of the movie list (its title and its text, unscrambled) into the window's title line and text line,
   as the function above does for the music. Runs each frame the movies window draws (Shop_DrawMovieList); you see
   the picked movie's title and text.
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

/* Makes the sound player's list: of the game's 14 pieces of music, those bought in the shop (marked in the shop's
   music row), with the one picked before still picked. With four or more it keeps the picked one in the four rows
   shown.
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
