/* GAME.BIN (File 1 only): the item notice functions: item name lookup, notice record fill and the on-screen lines. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "options.h"
#include "sce.h"

/* One row of the table that maps an item number range to its entries in the item text bank. */
typedef struct {
    u16 base;
    u16 count;
} NameRange;

/* The notice record this function fills in. */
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
    char text[0x40];
    u8 *entry;
} NoticeInfo;

/* The message record it reads from. */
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

extern NameRange D_006FE4E0[];
extern u8 D_006FE508[];
extern u8 D_006FE509[];
extern s32 D_00723EC4[];
extern s8 D_00723FA2[];
extern char *D_0023B1A8[2];
extern u8 *D_0023BFC0;
extern u8 D_00477984[];
extern u8 D_00477968[];
extern u8 D_00476DD0[];
extern u8 D_00720890[];
extern u8 D_00720910[];
extern u8 D_0070DC28[];
extern u8 D_0070DC30[];
extern u8 D_0070DC50[];
extern Options D_00306590;
u8 *find_four_entry_scene_record_by_first_byte_candidate(u8 id);
s32 func_006AC490(void);
void func_006AB960(u8 *src, u8 *dst);
s32 func_006AAFC0(s32 id);
char *get_default_character_name_unchecked_candidate(s32 a);
char *get_alternate_character_name_with_ninety_entry_check_candidate(s32 a);
void configure_actor_ui_text_from_type_pointer_table_candidate(void *p);
void create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(s32 a, s32 x, s32 y, s32 color, s32 size, u8 *text);
void deactivate_all_queued_messages_matching_text_candidate(u8 *text);

/* Looks up the name of an item number in the scene or default tables and returns it decoded in a shared buffer. */
s8 *resolve_and_decode_item_name_for_obtained_notification_candidate(s32 itemId) {
    s32 itemNo = itemId & 0xFFFF;
    s8 *name = D_00723FA2;
    u8 *srcText = NULL;
    u8 *sceneRec;
    u8 *table;
    u8 *entry;
    s32 row;
    s32 itemKey;
    u32 first;
    u32 rangeBase;

    D_00723FA2[0] = 0;
    if (itemNo >= 0x2710) {
        sceneRec = find_four_entry_scene_record_by_first_byte_candidate((*(u8 *)0x3065AA));
        if (sceneRec != NULL) {
            itemKey = (u16)itemId - D_00723EC4[0];
            entry = sceneRec + 4;
            for (row = 0; row < 0x20; row++, entry += 4) {
                if (itemKey == entry[3]) {
                    break;
                }
            }
            if (row <= (s32)sceneRec[3]) {
                srcText = sceneRec + (row << 6) + 0x84;
            }
        }
    } else {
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
                srcText = table + (first << 6) + 0x204;
            }
        }
    }
    if (srcText == NULL) {
        return name;
    }
    func_006AB960(srcText, (u8 *)name);
    return D_00723FA2;
}




/* Fills a notice record from a message: the item's position, its name and its description text. */
void func_006ADE30(NoticeMsg *msg, NoticeInfo *out) {
    u8 *scene;
    u8 *entry;
    u8 *row;
    s32 i;
    s32 key;
    u32 first;
    u32 last;
    u8 descBuf[0x40];
    u8 nameBuf[0x40];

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
    if (out->fromScene != 0) {
        scene = find_four_entry_scene_record_by_first_byte_candidate((*(u8 *)0x3065AA));
        if (scene == NULL) {
            strcpy(out->name, D_0023B1A8[out->fromScene]);
            out->text[0] = 0;
            out->entry = NULL;
            return;
        }
        key = out->itemId - D_00723EC4[0];
        entry = scene + 4;
        for (i = 0; i < 0x20; i++, entry += 4) {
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
        strcpy((char *)descBuf, (char *)row + 0x84);
        strcpy((char *)nameBuf, (char *)row + 0x884);
        out->entry = entry;
    } else {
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
        strcpy((char *)descBuf, (char *)D_0023BFC0 + (first << 6) + 0x204);
        strcpy((char *)nameBuf, (char *)D_0023BFC0 + (first << 6) + 0x2204);
        out->entry = entry;
    }
    func_006AB960(descBuf, (u8 *)out->name);
    func_006AB960(nameBuf, (u8 *)out->text);
}


/* Builds the notice lines for an item picked up by a player (the player's name and the item's name) and queues them
   as on-screen messages. */
void func_006ACE70(s32 itemId, u8 slot, u8 isGuest) {
    u8 itemName[0x100];
    u8 playerName[0x40];
    u8 *sceneRec;
    s32 row;
    u8 *entry;
    u8 *srcText;
    s32 itemKey;
    u32 first;
    u32 rangeBase;
    s32 slotOff;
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
    if (strlen((char *)D_00720890) != 0) {
        deactivate_all_queued_messages_matching_text_candidate(D_00720890);
    }
    if (strlen((char *)D_00720910) != 0) {
        deactivate_all_queued_messages_matching_text_candidate(D_00720910);
    }
    D_00720890[0] = 0;
    D_00720910[0] = 0;
    itemNo = itemId;
    if (itemNo >= 0x2710) {
        sceneRec = find_four_entry_scene_record_by_first_byte_candidate((*(u8 *)&D_00306590.unk1A));
        if (sceneRec == NULL) {
            return;
        }
        itemKey = (u16)itemId - D_00723EC4[0];
        entry = sceneRec + 4;
        for (row = 0; row < 0x20; row++, entry += 4) {
            if (itemKey == entry[3]) {
                break;
            }
        }
        if (row > (s32)sceneRec[3]) {
            return;
        }
        srcText = sceneRec + (row << 6) + 0x84;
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
        srcText = D_0023BFC0 + (first << 6) + 0x204;
    }
    func_006AB960(srcText, itemName);
    slotOff = slot * 0x10E0;
    if (*(u16 *)(D_00477984 + slotOff) == 0) {
        strcpy((char *)playerName, get_default_character_name_unchecked_candidate(D_00477968[slotOff]));
    } else {
        charId = func_006AAFC0(*(u16 *)(D_00477984 + slotOff) - 1);
        if (charId >= 0) {
            strcpy((char *)playerName, get_alternate_character_name_with_ninety_entry_check_candidate(charId));
        } else {
            playerName[0] = 0;
        }
    }
    if (isGuest == 0) {
        if (D_00306590.unk3D == 0) {
            sprintf((char *)D_00720890, (char *)D_0070DC28, playerName, get_inventory_action_help_text_unchecked_candidate(0x19));
            sprintf((char *)D_00720910, (char *)D_0070DC30, itemName, get_inventory_action_help_text_unchecked_candidate(0x17));
            len = strlen((char *)D_00720910) - 8;
            textX = (0x280 - len * 5 * 2) / 2;
            create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
            create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(6, textX, 0x192, 0x5A, 0x14, D_00720910);
        } else {
            sprintf((char *)D_00720890, (char *)D_0070DC50, get_default_character_name_unchecked_candidate(D_00477968[slotOff]), itemName);
            len = strlen((char *)D_00720890);
            textX = (0x280 - len * 5 * 2) / 2;
            create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
        }
        configure_actor_ui_text_from_type_pointer_table_candidate(D_00476DD0 + slotOff);
    } else {
        if (D_00306590.unk3D == 0) {
            sprintf((char *)D_00720890, (char *)D_0070DC28, playerName, get_inventory_action_help_text_unchecked_candidate(0x1A));
            sprintf((char *)D_00720910, (char *)D_0070DC30, itemName, get_inventory_action_help_text_unchecked_candidate(0x18));
            len = strlen((char *)D_00720910) - 8;
            textX = (0x280 - len * 5 * 2) / 2;
            create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
            create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(6, textX, 0x192, 0x5A, 0x14, D_00720910);
        } else {
            sprintf((char *)D_00720890, (char *)D_0070DC50, get_default_character_name_unchecked_candidate(D_00477968[slotOff]), itemName);
            len = strlen((char *)D_00720890);
            textX = (0x280 - len * 5 * 2) / 2;
            create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
        }
    }
}
