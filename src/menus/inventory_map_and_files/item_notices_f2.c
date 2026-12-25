/* FILE 2 ONLY | menus > inventory map and files > item_notices_f2.c */
/* File 2's item notices and item texts: show_item_notice_lines shows the two-line notice of a character asking for an
   item, fill_item_cell_text fills an item cell's name and description for the item screen, and close_status_menu closes
   the open item or map page. Item numbers from 10,000 (0x2710) on are the scenario's own items, whose texts are in the
   scenario's message block; the others are in the shared item text file (D_24B230), in nine number ranges.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "inventory_screens_f2.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "sce.h"
#include "options.h"
#include "actor_f2.h"
#include "game_setup.h"
#include "item_msg_bg.h"
#include "engine_not_sorted_yet_decls.h"
#include "engine_sound_decls.h"
#include "engine_text_decls.h"
#include "menus_inventory_map_and_files_types.h"
#include "player_movement.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "inventory_map_and_files_f2_decls.h"
#include "inventory_map_and_files_f1_decls.h"


extern u8 D_00720890[];
extern u8 D_00720910[];
void decode_ff_xor_message_string(u8 *src, u8 *dst);
void split_text_at_tag(u8 *a, u8 *b, u8 *c);
void Char_PlayVoiceStream(DrawObjFull *o);
char *get_inventory_action_help_text_unchecked(s32 n);
char *Character_GetName(s32 kind);
void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 color, s32 size, u8 *text);
char *get_alternate_character_name(s32 a);

/* The item screen's cell this function fills in. */
typedef struct {
    u8 pad0;
    u8 index;
    u16 itemId;
    s16 count;
    s16 unk6;
    char name[0x44];
    u8 pad4C;
    u8 fromScene;
    u8 pad4E[2];
    s8 unk50;
    u8 inRange;
    u16 rangeBase;
    char text[0x40];
    u8 *entry;
} ItemCellText;

extern u8 gItemModelShown[];

/* Shows the two-line notice of a character asking for an item, centred near the bottom of the screen (y 380 and 402,
   letter size 20, for 90 frames), after taking away the last one: with isGuest 0, "<name>'s request" and "wants <item>"
   (help texts 25 and 23), and the character's voice; else "<name>'s instruction" and "please use <item>" (texts 26 and
   24). Only online (session mode 1), and not while the game's screen mode (Menu_GetOpenPageNumber, not named yet) is 5
   or 6.
   Runs when such a request comes in.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void show_item_notice_lines(s32 itemId, u8 slot, u8 isGuest) {
    u8 labelBuf[128];
    u8 itemName[128];
    u8 fitBuf[128];
    u8 playerName[64];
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
    u16 itemNo;

    if (get_session_mode_byte() != 1) {
        return;
    }
    /* Take the last notice's two lines off the screen. */
    if (strlen((char *)D_00720890) != 0) {
        deactivate_queued_messages_by_text(D_00720890);
    }
    if (strlen((char *)D_00720910) != 0) {
        deactivate_queued_messages_by_text(D_00720910);
    }
    D_00720890[0] = 0;
    D_00720910[0] = 0;
    itemNo = itemId;
    /* The item's name: a scenario item from the scenario's block (32 rows at most) ... */
    if (itemNo >= 0x2710) {
        sceneRec = find_room_message_block((u8)gOptions.scenario);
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
        srcText = sceneRec + (row << 6) + 0x84;
    } else {
        /* ... or a shared item from its number range in the item text file. */
        if (D_24B230 == NULL) {
            return;
        }
        for (row = 0; row < 9; row++) {
            if (itemNo < D_006FE4E0[row].base + D_006FE4E0[row].count) {
                break;
            }
        }
        if (row >= 9) {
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
    /* Decode the name; then the character's name (a stand-in character by its model). */
    decode_ff_xor_message_string(srcText, itemName);
    if (gPlayers[slot].npcModel == 0) {
        strcpy((char *)playerName, Character_GetName(gPlayers[slot].character));
    } else {
        charId = find_npc_model_name_index(gPlayers[slot].npcModel - 1);
        if (charId >= 0) {
            strcpy((char *)playerName, get_alternate_character_name(charId));
        } else {
            playerName[0] = 0;
        }
    }
    /* The request wording, with the character's voice. */
    if (isGuest == 0) {
        screenMode = Menu_GetOpenPageNumber();
        if ((u32)(screenMode - 5) > 1) {
            strcpy((char *)labelBuf, get_inventory_action_help_text_unchecked(0x19));
            split_text_at_tag(labelBuf, fitBuf, D_00755098);
            sprintf((char *)D_00720890, (char *)D_00755090, labelBuf, playerName, fitBuf);
            strcpy((char *)labelBuf, get_inventory_action_help_text_unchecked(0x17));
            split_text_at_tag(labelBuf, fitBuf, D_00755088);
            sprintf((char *)D_00720910, (char *)D_00755090, labelBuf, itemName, fitBuf);
            textWidth = count_text_cells_by_encoding(D_00720910) - 8;
            textX = (0x280 - textWidth * 10) / 2;
            create_text_message_unless_suppressed(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
            create_text_message_unless_suppressed(6, textX, 0x192, 0x5A, 0x14, D_00720910);
        }
        Char_PlayVoiceStream(&gPlayers[slot]);
    } else {
        /* The instruction wording. */
        screenMode = Menu_GetOpenPageNumber();
        if (screenMode == 5 || screenMode == 6) {
            return;
        }
        strcpy((char *)labelBuf, get_inventory_action_help_text_unchecked(0x1A));
        split_text_at_tag(labelBuf, fitBuf, D_00755098);
        sprintf((char *)D_00720890, (char *)D_00755090, labelBuf, playerName, fitBuf);
        strcpy((char *)labelBuf, get_inventory_action_help_text_unchecked(0x18));
        split_text_at_tag(labelBuf, fitBuf, D_00755088);
        sprintf((char *)D_00720910, (char *)D_00755090, labelBuf, itemName, fitBuf);
        textWidth = count_text_cells_by_encoding(D_00720910) - 8;
        textX = (0x280 - textWidth * 10) / 2;
        create_text_message_unless_suppressed(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
        create_text_message_unless_suppressed(6, textX, 0x192, 0x5A, 0x14, D_00720910);
    }
}

/* Fills an item cell record for the item screen from an item slot: its id, its count, its name and its description,
   decoded from the scenario's block for a scenario item (10,000 on) or from the shared item text file; an item with no
   text gets a stand-in name and no description. Runs when the item screen shows an item.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void fill_item_cell_text(ItemSlot *slot, ItemCellText *out) {
    u8 *scene;
    u8 *entry;
    u8 *row;
    s32 i;
    s32 key;
    u32 first;
    u32 last;
    u8 nameSrc[64];
    u8 textSrc[64];

    out->index = slot->index;
    out->itemId = slot->itemId;
    out->count = slot->count;
    out->unk6 = *(s16 *)slot->unk26;
    out->unk50 = *(s8 *)&slot->unk2C;
    if (out->itemId >= 0x2710) {
        out->fromScene = 1;
    } else {
        out->fromScene = 0;
    }
    /* A scenario item: find its row in the scenario's message block. */
    if (out->fromScene != 0) {
        scene = find_room_message_block((u8)gOptions.scenario);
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
        strcpy((char *)nameSrc, (char *)row + 0x84);
        strcpy((char *)textSrc, (char *)row + 0x884);
        out->entry = entry;
    } else {
        /* A shared item: find its row in its number range of the item text file. */
        if (D_24B230 == NULL) {
            strcpy(out->name, D_0023B1A8[out->fromScene & 0xFF]);
            out->text[0] = 0;
            out->entry = NULL;
            return;
        }
        for (i = 0; i < 9; i++) {
            if (out->itemId < D_006FE4E0[i].base + D_006FE4E0[i].count) {
                break;
            }
        }
        if (i >= 9) {
            i = 8;
        }
        out->rangeBase = D_006FE4E0[i].base;
        out->inRange = (u16)(out->itemId - out->rangeBase);
        entry = D_24B230 + 4;
        first = D_006FE508[i];
        last = D_006FE509[i];
        entry += first * 4;
        while ((s32)first <= (s32)last) {
            if (out->inRange == entry[3]) {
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
        strcpy((char *)nameSrc, (char *)D_24B230 + (first << 6) + 0x204);
        strcpy((char *)textSrc, (char *)D_24B230 + (first << 6) + 0x2204);
        out->entry = entry;
    }
    /* Decode both texts into the record. */
    decode_ff_xor_message_string(nameSrc, (u8 *)out->name);
    decode_ff_xor_message_string(textSrc, (u8 *)out->text);
}

/* Closes the open page of the in-game menu and resets the menu's state. Page 1, the item screen: an item request still
   open is called off (kind 2), the item model and message go and the close sound plays. Page 2, the map: the close
   sound plays unless scenario_silences_map_close answers. Runs from the item confirm screens, the file pages menu, the
   room change and the font code.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void close_status_menu(void) {
    Menu *m = &gMenu;
    s32 k = gGamePlayerNo[0];

    gPlayers[k].flags &= 0xBFFFFFFF;
    /* Clear the player's menu mark (0x40000000: the menu is open), then close by page; page 0 is none. */
    switch (gOpenMenuPage[0]) {
    case 0:
        return;
    case 1:
        if (gUiScreen->unk310D != 0) {
            clear_answer_and_send_item_message(&gPlayers[k], 2,
                                                                                  gPlayers[k].pickUpItem);
        }
        gItemModelShown[0] = 0;
        clear_item_message();
        request_bank_zero_sound_event_one();
        gGame.unkB0 = 0;
        break;
    case 2:
        if (scenario_silences_map_close() == 0) {
            request_bank_zero_sound_event_one();
        }
        break;
    }
    /* Both pages: the menu is closed; its drawing, one menu setting (D_0048BF7E, not named yet) and the virus meter
       go. */
    m->open = 0;
    unregister_menu_draw();
    D_0048BF7E[0] = 0;
    MenuPage_SetShown(0);
    hide_virus_meter();
}
