/* FILE 2 ONLY | menus > inventory map and files > window_text_f2.c */
/* File 2's copies of two menu helpers: copying a saved block of map and position data back, and setting the speaker
   line of a message window (the name shown above a message).
   Games: File 2 only.
   Versions: Japanese. */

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

/* Puts the in-game menu's saved data back, the other half of MapData_SaveSnapshot: copies three blocks from record r
   into the game: the map's data (as many bytes as the record's first number says), one more 128-byte block of menu
   notes and the map's place records (512 bytes). The record keeps where each block starts as a count of bytes from
   its own start (its next three numbers). Nothing in the C or the game's code found calls it by name, so when it
   runs is not known yet.
   Games: File 2 only.
   Versions: Japanese. */
void Map_CopySavedFile(Restore *r) {
    u32 *h = (u32 *)r; /* the length, then the three offsets */
    u8 *base = (u8 *)r;

    memcpy(gMapData[0], &base[h[1]], h[0]);
    memcpy(D_00767018[0], &base[h[2]], 0x80);
    memcpy(gPositionRecords, &base[h[3]], 0x200);
}

/* Puts the speaker's name for a message into the window's speaker line (its one caller, LoadingText_Show, is not in C
   yet). The name comes from message id (stored scrambled; decode_ff_xor_message_string turns it back into text). When
   this console's player set the event that shows the message, and the text's first line starts with '@', the second
   line is used instead (so the player who set the event sees a different speaker). Otherwise the whole text is used,
   without a leading '@'.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Window_SetSpeakerTextF2(TextWindow *window, char *id) {
    char text[64];
    char line[64];
    char *eol;

    /* The text of the message, unscrambled. */
    decode_ff_xor_message_string((u8 *)id, text);
    /* This console's player set the event (owners are kept as player number + 1): look at the first line. */
    if (gEventFlagOwners[D_00360010[0]] == gGamePlayerNo[0] + 1) {
        strcpy(line, text);
        eol = strchr(line, 0xA);
        if (eol != NULL) {
            *eol = 0;
            /* A first line that has letters and starts with '@': use the second line. */
            if (measure_text_width((u8 *)line) && line[0] == '@') {
                strcpy(window->speaker, strchr(text, 0xA) + 1);
                return;
            }
        }
    }
    /* Otherwise the whole text, dropping a leading '@'. */
    if (text[0] == '@') {
        strcpy(window->speaker, text + 1);
    } else {
        strcpy(window->speaker, text);
    }
}
