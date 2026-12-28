/* FILE 1 ONLY | menus > inventory map and files > load_files_screen_data_f1.c */
/* One function of File 1: load_files_screen_data. */

#include "common.h"
#include "menu_ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "ctrl.h"
#include "message.h"
#include "gamedecl.h"
#include "map_state.h"
#include "files_background.h"
#include "load_files_screen_data_f1_decls.h"


/* Loads the files page's background picture (the first time only) and the scenario's file texts after it, past the map
   in the map's memory. The file texts' name is built from the scenario number, in the player's language. Runs when
   the map opens (open_map_view) and when the menu's pictures load (load_menu_icon_images). Out: where the file texts
   are, or 0 when they did not load.

   Not matching yet: the original reads the background's place again from memory for the clearing; the C keeps it.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 load_files_screen_data(void) {
    s32 n;
    u8 *buf;
    s32 base;
    char name[256];

    if (gGame.filesScreenLoaded == 0) {
        base = ((s32)gOptions.mapBuf + 0x8003F) / 64 * 64;
        gFilesBackground = (FilesBackground *)base;
        memset(gFilesBackground, 0, 0x594);
        buf = (u8 *)((base + 0x5D3) / 64 * 64);
        n = gfx_decode_image_dispatch(D_0070D970, buf, 1, 0);
        if (n == 0) {
            gFilesBackground = NULL;
        } else {
            init_files_background(0, buf, 0x20, gOptions.unk_56 + 0x400, n);
            gGame.filesScreenLoaded = 1;
        }
        buf = (gFilesBackground != NULL) ? buf + ((gFilesBackground->used + 0x3F) & ~0x3F) : buf;
        if (gOptions.language == 0) {
            sprintf(name, D_0070D998, D_0070D9B0, gOptions.scenario);
        } else {
            sprintf(name, D_0070D9D0, D_0070D9B0, gOptions.scenario);
        }
        if (gfx_decode_image_dispatch(name, buf, 0x10001, 0) == 0) {
            buf = NULL;
        }
    } else {
        buf = (u8 *)D_0023BFB4;
    }
    return (s32)buf;
}
