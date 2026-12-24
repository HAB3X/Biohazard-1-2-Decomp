// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* BOTH GAMES | menus > inventory map and files > file_icon_upload.c */
/* GAME.BIN: the files screen's icon upload (both games). The pixel address function sits above its caller as a
   static, as in the original unit, so the caller keeps its argument registers across the call. */

#include "common.h"
#include "item_msg_bg.h"
#include "menus_inventory_map_and_files_decls.h"

extern FileWin gMapScreen;
u32 *build_file_icon_packet(FileWin *w, u32 *p, u32 src, s32 clutIndex);

/* The pixel row y of the file icon's picture.
   Both games. */
static u8 *get_file_icon_row(FileWin *w, s32 y) {
    return w->pixels + w->stride * y;
}

/* Appends the packets that upload file icon row y and draw it, and marks the icon ready.
   Both games. */
void append_file_icon_sprite(s32 y) {
    FileWin *w = &gMapScreen;

    if (D_00720B44[0] != 0 && gOptionsVramKind[0] == 1) {
        u32 *p = w->cursor;

        w->cursor = build_file_icon_packet(w, p, (u32)get_file_icon_row(w, y), y);
        w->ready = 1;
    }
}
