/* File 2 side of the game overlay: item notice functions. */
#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "sce.h"

typedef struct {
    u16 base;
    u16 count;
} NameRange;
typedef struct {
    u16 w;
    u8 pad[0x1100 - 2];
} PlayerW;
typedef struct {
    u8 b;
    u8 pad[0x1100 - 1];
} PlayerB;

extern NameRange D_006FE4E0[];
extern u8 D_006FE508[];
extern u8 D_006FE509[];
extern s32 D_00723EC4[];
extern u8 *D_24B230;
extern PlayerW D_47C8F8[];
extern PlayerB D_47C8E0[];
extern u8 D_00720890[];
extern u8 D_00720910[];
extern u8 D_00755090[];
extern u8 D_00755098[];
extern u8 D_00755088[];
u8 *find_four_entry_scene_record_by_first_byte_candidate(u8 id);
void decode_ff_xor_message_string_to_destination_candidate(u8 *src, u8 *dst);
s32 func_006BCF00(void);
void func_006BC7B0(u8 *a, u8 *b, u8 *c);
void func_006BC750(void *p);
s32 func_1B6350(u8 *s);
void create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(s32 a, s32 x, s32 y, s32 color, s32 size, u8 *text);
char *get_alternate_character_name_with_ninety_entry_check_candidate(s32 a);
extern u8 D_00476DD0[];
/* Builds the two item notice lines (a line naming the player and a line naming the item) and queues them as on-screen messages. */
void func_006ACE70(s32 itemId, u8 slot, u8 isGuest) {
    u8 labelBuf[0x80];
    u8 itemName[0x80];
    u8 fitBuf[0x80];
    u8 playerName[0x40];
    u8 *sceneRec;
    s32 row;
    u8 *entry;
    u8 *srcText;
    s32 itemKey;
    u32 first;
    u32 rangeBase;
    s32 screenMode;
    s32 textWidth;
    s32 textX;
    s32 charId;
    s32 slotOff;
    u16 itemNo;

    if (get_session_mode_byte() != 1) {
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
        sceneRec = find_four_entry_scene_record_by_first_byte_candidate((*(u8 *)0x3137BA));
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
        if (D_24B230 == NULL) {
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
        entry = D_24B230 + 4;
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
        srcText = D_24B230 + (first << 6) + 0x204;
    }
    decode_ff_xor_message_string_to_destination_candidate(srcText, itemName);
    slotOff = slot * 0x1100;
    if (*(u16 *)((u8 *)D_47C8F8 + slotOff) == 0) {
        strcpy((char *)playerName, (char *)func_1C17D0(*((u8 *)D_47C8E0 + slotOff)));
    } else {
        charId = func_006AAFC0(*(u16 *)((u8 *)D_47C8F8 + slotOff) - 1);
        if (charId >= 0) {
            strcpy((char *)playerName, get_alternate_character_name_with_ninety_entry_check_candidate(charId));
        } else {
            playerName[0] = 0;
        }
    }
    if (isGuest == 0) {
        screenMode = func_006BCF00();
        if ((u32)(screenMode - 5) > 1) {
            strcpy((char *)labelBuf, (char *)get_inventory_action_help_text_unchecked_candidate(0x19));
            func_006BC7B0(labelBuf, fitBuf, D_00755098);
            sprintf((char *)D_00720890, (char *)D_00755090, labelBuf, playerName, fitBuf);
            strcpy((char *)labelBuf, (char *)get_inventory_action_help_text_unchecked_candidate(0x17));
            func_006BC7B0(labelBuf, fitBuf, D_00755088);
            sprintf((char *)D_00720910, (char *)D_00755090, labelBuf, itemName, fitBuf);
            textWidth = func_1B6350(D_00720910);
            charId = textWidth - 8; textX = (0x280 - charId * 5 * 2) / 2;
            create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
            create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(6, textX, 0x192, 0x5A, 0x14, D_00720910);
        }
        func_006BC750(D_00476DD0 + slotOff);
    } else {
        screenMode = func_006BCF00();
        if (screenMode == 5 || screenMode == 6) {
            return;
        }
        strcpy((char *)labelBuf, (char *)get_inventory_action_help_text_unchecked_candidate(0x1A));
        func_006BC7B0(labelBuf, fitBuf, D_00755098);
        sprintf((char *)D_00720890, (char *)D_00755090, labelBuf, playerName, fitBuf);
        strcpy((char *)labelBuf, (char *)get_inventory_action_help_text_unchecked_candidate(0x18));
        func_006BC7B0(labelBuf, fitBuf, D_00755088);
        sprintf((char *)D_00720910, (char *)D_00755090, labelBuf, itemName, fitBuf);
        textWidth = func_1B6350(D_00720910);
        charId = textWidth - 8; textX = (0x280 - charId * 5 * 2) / 2;
        create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
        create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(6, textX, 0x192, 0x5A, 0x14, D_00720910);
    }
}
