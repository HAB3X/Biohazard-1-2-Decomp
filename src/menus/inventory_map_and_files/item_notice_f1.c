/* FILE 1 ONLY | menus > inventory map and files > item_notice_f1.c */
/* GAME.BIN (File 1 only): item names and texts for the menus and notices (from the item message files, or from the
   room's own messages for items numbered 10000 (0x2710) and up), and the two-line notice of a character asking for an
   item. The texts are kept with every byte inverted and decoded when read (String_CopyInverted).
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "options.h"
#include "sce.h"
#define TEXT_LENGTH(s) strlen(s)
#include "menus_inventory_map_and_files_types.h"
#include "caterpillar_init_f1.h"
#include "inventory_map_and_files_f1_decls.h"

/* One row of the table that maps an item number range to its entries in the item text bank. */

/* An item notice: whose it is, the item, where it goes on the screen and its two texts. */
typedef struct {
    u8 pad0;
    u8 owner;
    u16 itemId;
    s16 posX;
    s16 posY;
    char name[0x44];
    u8 pad4C;
    u8 fromScene;
    u8 pad4E[2];
    s8 extra;
    u8 slot;
    u16 rangeBase;
    char text[0x40 + INVCELL_EXTRA];
    u8 *entry;
} NoticeInfo;

/* The message an item notice is made from. */
typedef struct {
    u8 pad0[2];
    u8 owner;
    u8 pad3[3];
    u16 itemId;
    u8 pad8[0x24 - 8];
    s16 posX;
    s16 posY;
    u8 pad28[0x2C - 0x28];
    s8 extra;
} NoticeMsg;

extern char D_00720890[];           /* the notice's two lines */
extern char D_00720910[];

void String_CopyInverted();
char *get_default_character_name_unchecked(s32 a);
char *get_alternate_character_name(s32 a);
void Char_PlayVoiceStream(void *p);
void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 color, s32 size, char *text);
void deactivate_queued_messages_by_text(char *text);

/* Answers the name of item number itemId, decoded into a shared buffer (D_00723FA2; empty when there is none): items
   from 10000 up from the scenario's message blocks, the others from itmsg.dat by the item number's range (nine ranges,
   D_006FE4E0). Its one caller prints it as the item's name in a notice. Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
char *get_item_name_text(s32 itemId) {
    s32 itemNo = itemId & 0xFFFF;
    char *name = D_00723FA2;
    char *srcText = NULL;
    u8 *sceneRec;
    u8 *table;
    u8 *entry;
    s32 row;
    s32 itemKey;
    u32 first;
    u32 rangeBase;

    D_00723FA2[0] = 0;
    /* A scenario's own item: find its row (of up to 32) in the room's messages. */
    if (itemNo >= 0x2710) {
        sceneRec = find_room_message_block(*(u8 *)&gOptions.scenario);
        if (sceneRec != NULL) {
            itemKey = (u16)itemId - D_00723EC4[0];
            entry = sceneRec + 4;
            for (row = 0; row < 32; row++, entry += 4) {
                if (itemKey == entry[3]) {
                    break;
                }
            }
            if (row <= (s32)sceneRec[3]) {
                srcText = (char *)sceneRec + (row << 6) + 0x84;
            }
        }
    } else {
        /* Else find the item's range, then its row among the range's rows. */
        table = D_0023BFC0;
        if (table != NULL) {
            row = 0;
            while (row < 9) {
                if (itemNo < D_006FE4E0[row].base + D_006FE4E0[row].count) {
                    break;
                }
                row++;
            }
            if (!(row < 9)) {
                row = 8;
            }
            rangeBase = D_006FE4E0[row].base;
            first = D_006FE508[row];
            row = D_006FE509[row];
            entry = table + 4;
            itemKey = itemNo - rangeBase;
            entry += first * 4;
            while ((s32)first <= (s32)row) {
                if (itemKey == entry[3]) {
                    break;
                }
                first++;
                entry += 4;
            }
            if ((s32)first <= row) {
                srcText = (char *)table + (first << 6) + 0x204;
            }
        }
    }
    if (srcText == NULL) {
        return name;
    }
    String_CopyInverted(srcText, name);
    return D_00723FA2;
}

/* Fills an item text record from an item entry: whose it is, its id, its place, its name and its description. Items
   from 10000 (0x2710) up take their text from the scenario's message blocks; an item without text gets a stand-in name
   (D_0023B1A8). The item screen runs it for each item it shows. Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void fill_item_cell_text(NoticeMsg *msg, NoticeInfo *out) {
    u8 *scene;
    u8 *entry;
    u8 *row;
    s32 i;
    s32 key;
    u32 first;
    u32 last;
    char nameText[64];   /* the item's name, before unscrambling */
    char descText[64 + INVCELL_EXTRA];   /* its description, before unscrambling */

    out->owner = msg->owner;
    out->itemId = msg->itemId;
    out->posX = msg->posX;
    out->posY = msg->posY;
    out->extra = msg->extra;
    if (out->itemId >= 0x2710) {
        out->fromScene = 1;
    } else {
        out->fromScene = 0;
    }
    /* A scenario's own item: its row in the room's messages (name at 0x84, text at 0x884). */
    if (out->fromScene != 0) {
        scene = find_room_message_block(*(u8 *)&gOptions.scenario);
        if (scene == NULL) {
            strcpy(out->name, D_0023B1A8[out->fromScene]);
            out->text[0] = 0;
            out->entry = NULL;
            return;
        }
        key = out->itemId - D_00723EC4[0];
        entry = scene + 4;
        for (i = 0; i < 32; i++, entry += 4) {
            if (key == entry[3]) {
                break;
            }
        }
        if (scene[3] < i) {
            strcpy(out->name, D_0023B1A8[out->fromScene]);
            out->text[0] = 0;
            out->entry = NULL;
            return;
        }
        row = scene + (i << 6);
        strcpy(nameText, (char *)row + 0x84);
        strcpy(descText, (char *)row + 0x884);
        out->entry = entry;
    } else {
        /* Else its range and row in itmsg.dat (name at 0x204, text at 0x2204 past the row's start). */
        if (D_0023BFC0 == NULL) {
            strcpy(out->name, D_0023B1A8[out->fromScene & 0xFF]);
            out->text[0] = 0;
            out->entry = NULL;
            return;
        }
        i = 0;
        while (i < 9) {
            if (out->itemId < D_006FE4E0[i].base + D_006FE4E0[i].count) {
                break;
            }
            i++;
        }
        if (!(i < 9)) {
            i = 8;
        }
        out->rangeBase = D_006FE4E0[i].base;
        out->slot = (u16)(out->itemId - out->rangeBase);
        entry = D_0023BFC0 + 4;
        first = D_006FE508[i];
        last = D_006FE509[i];
        entry += first * 4;
        while ((s32)first <= (s32)last) {
            if (out->slot == entry[3]) {
                break;
            }
            first++;
            entry += 4;
        }
        if ((s32)last < (s32)first) {
            strcpy(out->name, D_0023B1A8[out->fromScene]);
            out->text[0] = 0;
            out->entry = NULL;
            return;
        }
        strcpy(nameText, (char *)D_0023BFC0 + (first << 6) + 0x204);
        strcpy(descText, (char *)D_0023BFC0 + (first << 6) + 0x2204);
        out->entry = entry;
    }
    /* Decode both texts into the record. */
    String_CopyInverted(nameText, out->name);
    String_CopyInverted(descText, out->text);
}

#ifdef VERSION_F1_US
extern char gItemNoticeNameFormat[]; /* the player line's format in the other languages */
extern char gItemNoticeItemFormat[]; /* the item line's format in the other languages */
#endif
#ifdef VERSION_F1_PAL
extern char gItemNoticeTag[]; /* 0x6F8768: the tag that stands for the player's name */
extern char gItemNoticeItemTag[]; /* 0x6F8738: the tag that stands for the item's name */
extern char gItemNoticeLineFormat[]; /* 0x6F8740: "%s%s%s" */
void split_text_at_tag();
s32 count_text_cells_by_encoding();
#endif

/* Shows the two-line notice of a character asking for an item, centred near the bottom of the screen (y 380 and 402,
   letter size 20, for 90 frames), after taking away the last one: with isGuest 0, "<name>'s request" and "wants <item>"
   (help texts 25 and 23), and the character's voice; else "<name>'s instruction" and "please use <item>" (texts 26 and
   24). With the other language setting it is one line (D_0070DC50). Only in session mode 1, and not while func_006AC490
   answers non-zero. Name: worked out from what it does.
   Runs when an item message arrives for this player (Item_ShowNoticeFromMessage).
   Games: File 1 only.
   Versions: Japanese. */
void show_item_notice_lines(s32 itemId, u8 slot, u8 isGuest) {
#ifdef VERSION_F1_PAL
    char labelBuf[128];
    char itemName[128];
    char fitBuf[128];
    char playerName[64];
#else
    char itemName[256];
    char playerName[64];
#endif
    u8 *sceneRec;
    s32 row;
    u8 *entry;
    char *srcText;
    s32 itemKey;
    u32 first;
    u32 rangeBase;
    s32 charId;
    s32 textX;
    s32 len;
    u16 itemNo;

    if (get_session_mode_byte() != 1) {
        return;
    }
    if (func_006AC490() != 0) {
        return;
    }
    /* Take the last notice's two lines off the screen. */
    if (TEXT_LENGTH(D_00720890) != 0) {
        deactivate_queued_messages_by_text(D_00720890);
    }
    if (TEXT_LENGTH(D_00720910) != 0) {
        deactivate_queued_messages_by_text(D_00720910);
    }
    D_00720890[0] = 0;
    D_00720910[0] = 0;
    itemNo = itemId;
    /* The item's name, found as get_item_name_text does. */
    if (itemNo >= 0x2710) {
        sceneRec = find_room_message_block(*(u8 *)&gOptions.scenario);
        if (sceneRec == NULL) {
            return;
        }
        itemKey = (u16)itemId - D_00723EC4[0];
        entry = sceneRec + 4;
        for (row = 0; row < 32; row++, entry += 4) {
            if (itemKey == entry[3]) {
                break;
            }
        }
        if (row > (s32)sceneRec[3]) {
            return;
        }
        srcText = (char *)sceneRec + (row << 6) + 0x84;
    } else {
        if (D_0023BFC0 == NULL) {
            return;
        }
        row = 0;
        while (row < 9) {
            if (itemNo < D_006FE4E0[row].base + D_006FE4E0[row].count) {
                break;
            }
            row++;
        }
        if (!(row < 9)) {
            row = 8;
        }
        rangeBase = D_006FE4E0[row].base;
        first = D_006FE508[row];
        entry = D_0023BFC0 + 4;
        row = D_006FE509[row];
        itemKey = itemNo - rangeBase;
        entry += first * 4;
        while ((s32)first <= (s32)row) {
            if (itemKey == entry[3]) {
                break;
            }
            first++;
            entry += 4;
        }
        if ((s32)first > row) {
            return;
        }
        srcText = (char *)D_0023BFC0 + (first << 6) + 0x204;
    }
    String_CopyInverted(srcText, itemName);
    /* The character's name: its own, or the name of the character it looks like. */
    if (gPlayers[slot].npcModel == 0) {
        strcpy(playerName, get_default_character_name_unchecked(gPlayers[slot].character));
    } else {
        charId = find_npc_model_name_index(gPlayers[slot].npcModel - 1);
        if (charId >= 0) {
            strcpy(playerName, get_alternate_character_name(charId));
        } else {
            playerName[0] = 0;
        }
    }
    /* A request: the two lines (or one), then the voice. */
    if (isGuest == 0) {
        if (gOptions.language == 0) {
            sprintf(D_00720890, D_0070DC28, playerName, get_inventory_action_help_text_unchecked(0x19));
            sprintf(D_00720910, D_0070DC30, itemName, get_inventory_action_help_text_unchecked(0x17));
            len = TEXT_LENGTH(D_00720910) - 8;
            textX = (0x280 - len * 10) / 2;
            create_text_message_unless_suppressed(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
            create_text_message_unless_suppressed(6, textX, 0x192, 0x5A, 0x14, D_00720910);
        } else {
#ifdef VERSION_F1_PAL
            /* SLES_515.89 shows two lines in the other languages too, with the name put where the text's tag is,
               as File 2 does. */
            strcpy(labelBuf, (char *)get_inventory_action_help_text_unchecked(0x19));
            split_text_at_tag(labelBuf, fitBuf, gItemNoticeTag);
            sprintf(D_00720890, gItemNoticeLineFormat, labelBuf, playerName, fitBuf);
            strcpy(labelBuf, (char *)get_inventory_action_help_text_unchecked(0x17));
            split_text_at_tag(labelBuf, fitBuf, gItemNoticeItemTag);
            sprintf(D_00720910, gItemNoticeLineFormat, labelBuf, itemName, fitBuf);
            len = count_text_cells_by_encoding(D_00720910) - 8;
            textX = (0x280 - len * 10) / 2;
            create_text_message_unless_suppressed(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
            create_text_message_unless_suppressed(6, textX, 0x192, 0x5A, 0x14, D_00720910);
#elif defined(VERSION_F1_US)
            /* The US discs show the same two lines as for language 0, from other formats. */
            sprintf(D_00720890, gItemNoticeNameFormat, playerName, get_inventory_action_help_text_unchecked(0x19));
            sprintf(D_00720910, gItemNoticeItemFormat, itemName, get_inventory_action_help_text_unchecked(0x17));
            len = TEXT_LENGTH(D_00720910) - 8;
            textX = (0x280 - len * 10) / 2;
            create_text_message_unless_suppressed(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
            create_text_message_unless_suppressed(6, textX, 0x192, 0x5A, 0x14, D_00720910);
#else
            sprintf(D_00720890, D_0070DC50, get_default_character_name_unchecked(gPlayers[slot].character), itemName);
            len = TEXT_LENGTH(D_00720890);
            textX = (0x280 - len * 10) / 2;
            create_text_message_unless_suppressed(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
#endif
        }
        Char_PlayVoiceStream(&gPlayers[slot]);
    } else {
        /* An instruction: the same with the other two texts, no voice. */
        if (gOptions.language == 0) {
            sprintf(D_00720890, D_0070DC28, playerName, get_inventory_action_help_text_unchecked(0x1A));
            sprintf(D_00720910, D_0070DC30, itemName, get_inventory_action_help_text_unchecked(0x18));
            len = TEXT_LENGTH(D_00720910) - 8;
            textX = (0x280 - len * 10) / 2;
            create_text_message_unless_suppressed(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
            create_text_message_unless_suppressed(6, textX, 0x192, 0x5A, 0x14, D_00720910);
        } else {
#ifdef VERSION_F1_PAL
            /* SLES_515.89 shows two lines in the other languages too, with the name put where the text's tag is,
               as File 2 does. */
            strcpy(labelBuf, (char *)get_inventory_action_help_text_unchecked(0x1A));
            split_text_at_tag(labelBuf, fitBuf, gItemNoticeTag);
            sprintf(D_00720890, gItemNoticeLineFormat, labelBuf, playerName, fitBuf);
            strcpy(labelBuf, (char *)get_inventory_action_help_text_unchecked(0x18));
            split_text_at_tag(labelBuf, fitBuf, gItemNoticeItemTag);
            sprintf(D_00720910, gItemNoticeLineFormat, labelBuf, itemName, fitBuf);
            len = count_text_cells_by_encoding(D_00720910) - 8;
            textX = (0x280 - len * 10) / 2;
            create_text_message_unless_suppressed(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
            create_text_message_unless_suppressed(6, textX, 0x192, 0x5A, 0x14, D_00720910);
#elif defined(VERSION_F1_US)
            /* The US discs show the same two lines as for language 0, from other formats. */
            sprintf(D_00720890, D_0070DC28, playerName, get_inventory_action_help_text_unchecked(0x1A));
            sprintf(D_00720910, gItemNoticeItemFormat, itemName, get_inventory_action_help_text_unchecked(0x18));
            len = TEXT_LENGTH(D_00720910) - 8;
            textX = (0x280 - len * 10) / 2;
            create_text_message_unless_suppressed(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
            create_text_message_unless_suppressed(6, textX, 0x192, 0x5A, 0x14, D_00720910);
#else
            sprintf(D_00720890, D_0070DC50, get_default_character_name_unchecked(gPlayers[slot].character), itemName);
            len = TEXT_LENGTH(D_00720890);
            textX = (0x280 - len * 10) / 2;
            create_text_message_unless_suppressed(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
#endif
        }
    }
}
