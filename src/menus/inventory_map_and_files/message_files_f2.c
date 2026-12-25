// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | menus > inventory map and files > message_files_f2.c */
/* File 2's loading of the item pictures and texts, a saved map and one of the files to read, and which page of the
   in-game menu is open. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "message_files_f2.h"

/* Makes room for the item and file pictures in memory; returns the first address after them. Does nothing unless
   option unk45 is 1.
   File 2 only. */
s32 Item_ReservePictureBuffers(void) {
    s32 buf = D_0076A710[0];

    if (gOptions.unk45 != 1) {
        return buf;
    }
    memset(gMapScreen, 0, 0xD4);
    buf = setup_image_packet_buffers(0, buf, 40, gOptions.unk_56);
    buf = setup_file_image_packet_buffers(0, buf, 1, gOptions.unk_56 + 0x600);
    gGame.itemMessagesLoaded = 1;
    return buf;
}

/* Copies a saved map in: the map, which parts of it were seen, and the position records.
   File 2 only. */
void Map_CopySavedFile(void *file) {
    SavedMapHead *head = file;
    s32 base = (s32)file;

    memcpy(gMapData[0], (void *)(base + head->map), head->mapSize);
    memcpy(D_00767018[0], (void *)(base + head->seen), 0x80);
    memcpy(gPositionRecords, (void *)(base + head->records), 0x200);
}

/* Decodes a message into the one shown. Text from '@' on is for the player who set the event flag: that player gets
   the line after it, when the first line starts with '@'. The '@' itself is never shown.
   File 2 only. */
void Window_SetSpeakerTextF2(ShownMessage *msg, char *src) {
    char whole[64];
    char line[64];
    char *end;

    decode_ff_xor_message_string(src, whole);
    if (gEventFlagOwners[D_00361820[0]] == gGame.playerNo + 1) {
        strcpy(line, whole);
        end = strchr(line, '\n');
        if (end != NULL) {
            *end = 0;
            if (measure_text_width(line) != 0 && line[0] == '@') {
                strcpy(msg->text, strchr(whole, '\n') + 1);
                return;
            }
        }
    }
    if (whole[0] == '@') {
        strcpy(msg->text, whole + 1);
    } else {
        strcpy(msg->text, whole);
    }
}

/* Which page of the in-game menu is open: 1 to 3 the parts of the first page, 4, 5 and 6 pages 2, 4 and 5; 0 none.
   File 2 only. */
s32 Menu_GetOpenPageNumber(void) {
    if ((u8)gGame.unk63 == 0) {
        return 0;
    }
    switch (gOpenMenuPage[0]) {
    case 1:
        switch (D_00723F9E[0]) {
        case 0:
            return 1;
        case 1:
            return 2;
        case 2:
            return 3;
        }
        return 0;
    case 2:
        return 4;
    case 4:
        return 5;
    case 5:
        return 6;
    case 0:
    case 3:
        return 0;
    }
    return 0;
}

/* Loads the item pictures and texts: of the map screen when which is 1, with the map back in the middle, else of the
   item screen.
   File 2 only. */
void load_item_message_files(s32 which) {
    if (D_48BF88[0] == 0) {
        if (which != 1) {
            which = 0;
        }
        start_screen_data_load(which);
        if (which == 1) {
            gMapDefinition->panX = 0;
            gMapDefinition->panY = 0;
        }
    }
}

/* Opens file n in the file reader: finds it in the chain of files, decodes its title and sets its page list and page
   count. Returns 0 when the texts are not loaded.
   File 2 only. */
s32 FileReader_Open(s32 n) {
    s32 *file;
    u8 *bank;
    s32 end;
    s32 count;
    s32 i;
    s32 from;

    gUiScreen->pageCount = 0;
    gUiScreen->page = 0;
    gUiScreen->pages = NULL;
    if (D_0076A6B8[0] == 0) {
        return 0;
    }
    file = (s32 *)D_0024B224;
    bank = (u8 *)file;
    if (file == NULL) {
        return 0;
    }
    file++;
    for (i = 0; i < n; i++) {
        file = (s32 *)(bank + file[0]);
    }
    end = file[0];
    count = file[1];
    from = file[2];
    gUiScreen->pages = file + 3;
    decode_message_text_range(gUiScreen->title, bank, from, file[3]);
    gUiScreen->pageCount = count & 0xFFFF;
    gUiScreen->unk3108 = (count & 0xFFFF0000) >> 16;
    gUiScreen->bankEnd = bank + end;
    gUiScreen->unk3077 = n;
    return 1;
}
