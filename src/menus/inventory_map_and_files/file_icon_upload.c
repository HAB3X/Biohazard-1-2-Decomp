// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* BOTH GAMES | menus > inventory map and files > file_icon_upload.c */
/* The big picture on the in-game menu's files page (the document being read). Part of GAME.BIN, the program that holds
   the game proper. FilesPage_GetPicture sits above its caller as a static, as in the original, so the caller keeps its
   values across the call. */

#include "common.h"
#include "item_msg_bg.h"
#include "map_state.h"
#include "menus_inventory_map_and_files_decls.h"

extern MapState gMapScreen;
u32 *build_file_icon_packet(MapState *w, u32 *p, u32 src, s32 clutIndex);

/* Finds where one of the files page's pictures starts in memory. The pictures are stored one after another, each
   `fileStride` bytes long. In: w, the menu's picture notes; index, which picture, counted from 0. Out: where its first
   dot is kept. Runs when a file's picture is drawn (append_file_icon_sprite). */
static u8 *FilesPage_GetPicture(MapState *w, s32 index) {
    return w->filePixels + w->fileStride * index;
}

/* Adds the drawing commands for one of the files page's pictures to this frame's list, and marks that there is
   something to send. In: index, which picture. It adds them only when the pictures are loaded and the picture memory is
   set out for the menu; otherwise nothing is added. Runs each frame the files page shows an open file
   (draw_file_reader_page, both games); you see the file's picture.
   Name: from a fan's label list. */
void append_file_icon_sprite(s32 index) {
    MapState *w = &gMapScreen;

    if (gMapScreen.filePixels != NULL && gOptionsVramKind[0] == 1) {
        u32 *p = w->fileCursor;

        w->fileCursor = build_file_icon_packet(w, p, (u32)FilesPage_GetPicture(w, index), index);
        w->fileReady = 1;
    }
}
