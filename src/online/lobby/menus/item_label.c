// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > menus > item_label.c */
/* NETWK.BIN: the text of an item's label.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "netwk_lobby_screens.h"
#include "online_lobby_chat_decls.h"
#include "item_label_decls.h"

/* The label table: one range of item numbers per group, the records of each group, then the XOR-0xFF names. */

typedef struct {
    u8 unk0[3];
    u8 item;                        /* 0x3: the item's number within its group */
} LabelRecord;


/* lookup_item_label: finds the name of an item, for the lobby's screens.

   In: id, the item's number. Numbers from 10000 up all get one fixed text ("scenario item"). Others are looked up in
   the label file the lobby loaded: the items are in 9 groups, each a range of numbers; the group is found from the
   number (a number past the last group counts as the last group, 9), then the item's record within the group, then
   its name. The name is stored scrambled (every 0 in its bytes turned to 1 and every 1 to 0) and is unscrambled
   into gItemLabel. Out: the name; 0 when the file is not loaded or has no such item.
   Runs when the lobby writes a line of the player's play records that names an item (Result_FormatRecordLines, in
   the game session code, calls it by its address).
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
char *lookup_item_label(u16 id) {
    s32 last;
    s32 item; /* the item's number, as a whole number of its own
                 Code note: kept as an int, as in the original */
    s32 i;
    s32 group;
    u8 *base;
    s32 n;
    LabelRecord *record;

    /* 10000 and up: the fixed "scenario item" text. */
    item = id;
    if (item >= 10000) {
        strcpy(gItemLabel, gStrScenarioItem);
        return gItemLabel;
    }
    /* The label file; not loaded: no name. */
    base = gLabelFile[0];
    if (base == NULL) {
        return 0;
    }
    /* Find the group whose range holds the number. */
    for (group = 0; group < 9; group++) {
        if (item < gLabelGroups[group].first + gLabelGroups[group].count) {
            break;
        }
    }
    if (group >= 9) {
        group = 8;
    }
    /* The item's number within its group, and the group's records: from its first (gLabelGroupFirst) up to the next
       group's first (gLabelGroupEnd: the same list, one place on, under a name of its own). */
    n = item - gLabelGroups[group].first;
    i = gLabelGroupFirst[group];
    last = gLabelGroupEnd[group];
    record = (LabelRecord *)(base + 4);
    record += i;
    for (; i <= last; i++, record++) {
        if (n == record->item) {
            break;
        }
    }
    /* Not found: no name. Found: the names follow the records, 64 bytes each, from byte 0x204 of the file. */
    if (i > last) {
        return 0;
    }
    Text_DecodeInverted((s8 *)(base + i * 0x40 + 0x204), (s8 *)gItemLabel);
    return gItemLabel;
}

