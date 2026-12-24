/* FILE 2 ONLY | menus > inventory map and files > window_text_f2.c */
/* Setting the text of a menu window. File 2's copies. */

#include "common.h"
#include "files_background.h"
#include "thing.h"
#include "object.h"
#include "ver.h"
#include "uiscreen.h"
#include "sce.h"
#include "game.h"
#include "message.h"
#include "menus_inventory_map_and_files_types.h"
#include "window_text_f2_decls.h"

/* Copies three blocks of inventory menu data from a record into their work areas. File 2's record keeps where each
   block starts as an offset into it.
   File 2 only. */
void func_006BACD0(Restore *r) {
    u32 *h = (u32 *)r; /* the length, then the three offsets */
    u8 *base = (u8 *)r;

    memcpy(gMapData[0], &base[h[1]], h[0]);
    memcpy(D_00767018[0], &base[h[2]], 0x80);
    memcpy(gPositionRecords, &base[h[3]], 0x200);
}

/* Puts the message text into the speaker line. When the local player is the speaker and the first line says
   "same time", only the text after that line is kept.
   In File 2 a first line that starts with @ names the speaker, and a leading @ is dropped.
   File 2 only. */
void Window_SetSpeakerTextF2(TextWindow *window, char *id) {
    char text[64];
    char line[64];
    char *eol;

    decode_ff_xor_message_string((u8 *)id, text);
    if (gEventFlagOwners[D_00360010[0]] == gGamePlayerNo[0] + 1) {
        strcpy(line, text);
        eol = strchr(line, 0xA);
        if (eol != NULL) {
            *eol = 0;
            /* File 2: a first line that starts with @ names the speaker. */
            if (measure_text_width((u8 *)line) && line[0] == '@') {
                strcpy(window->speaker, strchr(text, 0xA) + 1);
                return;
            }
        }
    }
    if (text[0] == '@') {
        strcpy(window->speaker, text + 1);
    } else {
        strcpy(window->speaker, text);
    }
}
