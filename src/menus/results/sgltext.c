// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | menus > results > sgltext.c */
/* SINGLE.BIN (the offline mode's program): the text screens of the results: the list of what was found in each chapter
   (scenario), the share of it found, the notes (newfact.dat's entries) and the files picked up, drawn with 2D sprites
   (flat pictures). Its work (0x320 bytes) is gSglText. Start with init_single_text_screen, which sets the work up;
   run_results_screen (results_f1.c, results_f2.c) then calls the draw_* functions page by page:
   draw_single_item_list_page is the list page, draw_results_note a note. get_results_chapter_line and
   get_results_note_text decode the text; draw_single_sprites and draw_single_sprites_one_picture draw the sprites every
   page uses, and draw_animated_cursor the moving cursor. "Facts" are the lines of the message table the list page
   shows; "notes" are the entries of newfact.dat.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "capcom/render_state.h"
#include "world_state.h"
#include "game.h"
#include "sgltext.h"
#include "collection_f2.h"
#include "engine_sound_decls.h"
#include "engine_text_decls.h"
#include "menus_character_select_decls.h"
#include "menus_decls.h"
#include "menus_results_decls.h"
#include "shared_types.h"
#include "menus_collection_decls.h"
#include "cri/string_2.h"
#include "engine_drawing_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "menus_title_screen_decls.h"
#include "sgltext_decls.h"
s32 flReloadTexture();


/* gNpcIdRecords's entry (as GAME.BIN's, game_flow/room_change/game_task.c). */

#ifdef VERSION_F2
#define NOTES 17
#else
#define NOTES 15
#endif

#ifdef VERSION_F2
/* File 2 only. */
SglPicture D_0083A2A0[118] = {
    { 0, 0, 0, 160, 24 },
    { 0, 0, 24, 256, 24 },
    { 0, 0, 48, 160, 24 },
    { 0, 0, 72, 160, 24 },
    { 0, 0, 96, 256, 24 },
    { 0, 0, 120, 96, 24 },
    { 0, 0, 144, 144, 24 },
    { 0, 0, 168, 174, 16 },
    { 0, 0, 184, 64, 16 },
    { 0, 88, 184, 112, 16 },
    { 0, 88, 200, 112, 16 },
    { 0, 0, 200, 16, 24 },
    { 0, 16, 200, 16, 24 },
    { 0, 32, 200, 16, 24 },
    { 0, 216, 120, 32, 24 },
    { 0, 48, 200, 32, 24 },
    { 0, 0, 224, 120, 24 },
    { 0, 64, 184, 16, 16 },
    { 0, 192, 16, 64, 16 },
    { 0, 192, 0, 64, 16 },
    { 0, 224, 48, 32, 24 },
    { 0, 224, 72, 32, 24 },
    { 1, 0, 24, 160, 32 },
    { 1, 0, 24, 16, 32 },
    { 1, 146, 24, 14, 32 },
    { 1, 16, 24, 128, 32 },
    { 1, 0, 0, 80, 24 },
    { 1, 0, 0, 16, 24 },
    { 1, 66, 0, 14, 24 },
    { 1, 16, 0, 48, 24 },
    { 1, 80, 0, 16, 24 },
    { 1, 146, 0, 14, 24 },
    { 1, 96, 0, 48, 24 },
    { 1, 0, 224, 120, 24 },
    { 1, 0, 56, 176, 20 },
    { 1, 0, 56, 16, 20 },
    { 1, 162, 56, 14, 20 },
    { 1, 16, 56, 144, 20 },
    { 1, 0, 80, 176, 19 },
    { 1, 0, 80, 16, 19 },
    { 1, 162, 80, 14, 19 },
    { 1, 16, 80, 144, 19 },
    { 1, 0, 104, 176, 19 },
    { 1, 0, 104, 16, 19 },
    { 1, 162, 104, 14, 19 },
    { 1, 16, 104, 144, 19 },
    { 1, 176, 56, 24, 20 },
    { 1, 176, 80, 24, 19 },
    { 1, 176, 104, 24, 19 },
    { 1, 160, 128, 32, 32 },
    { 1, 160, 160, 32, 32 },
    { 1, 192, 128, 32, 32 },
    { 1, 192, 160, 32, 32 },
    { 1, 224, 0, 32, 97 },
    { 1, 224, 0, 32, 80 },
    { 1, 184, 128, 16, 32 },
    { 1, 184, 160, 16, 32 },
    { 1, 160, 0, 32, 32 },
    { 1, 160, 24, 32, 32 },
    { 1, 192, 0, 32, 32 },
    { 1, 192, 24, 32, 32 },
    { 1, 184, 0, 16, 32 },
    { 1, 184, 24, 16, 32 },
    { 1, 184, 16, 16, 16 },
    { 2, 0, 0, 59, 16 },
    { 2, 41, 0, 18, 16 },
    { 2, 0, 16, 61, 16 },
    { 2, 0, 32, 48, 16 },
    { 2, 0, 48, 51, 16 },
    { 2, 0, 64, 66, 16 },
    { 2, 0, 80, 66, 16 },
    { 2, 41, 80, 25, 16 },
    { 2, 0, 96, 59, 16 },
    { 2, 0, 112, 54, 16 },
    { 2, 0, 128, 52, 16 },
    { 2, 0, 144, 52, 16 },
    { 2, 0, 160, 88, 16 },
    { 2, 112, 160, 141, 24 },
    { 2, 160, 0, 48, 32 },
    { 2, 160, 32, 48, 32 },
    { 2, 160, 64, 48, 32 },
    { 2, 160, 96, 48, 32 },
    { 2, 208, 0, 48, 32 },
    { 2, 208, 32, 48, 32 },
    { 2, 208, 64, 48, 32 },
    { 2, 208, 96, 48, 32 },
    { 2, 0, 176, 40, 16 },
    { 2, 64, 0, 16, 80 },
    { 2, 80, 0, 16, 80 },
    { 2, 96, 0, 16, 80 },
    { 2, 72, 80, 64, 80 },
    { 2, 112, 0, 16, 32 },
    { 2, 128, 0, 16, 32 },
    { 2, 144, 0, 16, 32 },
    { 2, 112, 32, 20, 48 },
    { 2, 140, 32, 20, 48 },
    { 2, 112, 32, 16, 48 },
    { 2, 128, 32, 16, 48 },
    { 2, 144, 32, 16, 48 },
    { 2, 0, 192, 256, 32 },
    { 2, 0, 224, 144, 32 },
    { 3, 64, 0, 32, 16 },
    { 3, 64, 0, 32, 32 },
    { 4, 0, 0, 176, 32 },
    { 4, 0, 80, 208, 176 },
    { 4, 0, 32, 72, 16 },
    { 1, 0, 192, 80, 32 },
    { 1, 112, 192, 80, 32 },
    { 1, 80, 192, 32, 32 },
    { 1, 0, 128, 160, 32 },
    { 1, 0, 128, 32, 32 },
    { 1, 128, 128, 32, 32 },
    { 1, 32, 128, 96, 32 },
    { 1, 0, 160, 160, 32 },
    { 1, 0, 160, 32, 32 },
    { 1, 128, 160, 32, 32 },
    { 1, 32, 160, 96, 32 },
    { 3, 64, 0, 32, 16 },
};
#else
/* File 1 only. */
SglPicture D_0083A2A0[118] = {
    { 0, 0, 0, 160, 24 },
    { 0, 0, 24, 256, 24 },
    { 0, 0, 48, 160, 24 },
    { 0, 0, 72, 160, 24 },
    { 0, 0, 96, 256, 24 },
    { 0, 0, 120, 96, 24 },
    { 0, 0, 144, 144, 24 },
    { 0, 0, 168, 174, 16 },
    { 0, 0, 184, 64, 16 },
    { 0, 144, 184, 112, 16 },
    { 0, 144, 200, 112, 16 },
    { 0, 0, 200, 16, 24 },
    { 0, 16, 200, 16, 24 },
    { 0, 32, 200, 16, 24 },
    { 0, 216, 120, 32, 24 },
    { 0, 48, 200, 32, 24 },
    { 0, 0, 224, 120, 24 },
    { 0, 64, 184, 16, 16 },
    { 0, 88, 200, 56, 16 },
    { 0, 88, 184, 56, 16 },
    { 0, 224, 48, 32, 24 },
    { 0, 224, 72, 32, 24 },
    { 1, 0, 24, 160, 32 },
    { 1, 0, 24, 16, 32 },
    { 1, 146, 24, 14, 32 },
    { 1, 16, 24, 128, 32 },
    { 1, 0, 0, 80, 24 },
    { 1, 0, 0, 16, 24 },
    { 1, 66, 0, 14, 24 },
    { 1, 16, 0, 48, 24 },
    { 1, 80, 0, 16, 24 },
    { 1, 146, 0, 14, 24 },
    { 1, 96, 0, 48, 24 },
    { 1, 0, 224, 120, 24 },
    { 1, 0, 56, 176, 20 },
    { 1, 0, 56, 16, 20 },
    { 1, 162, 56, 14, 20 },
    { 1, 16, 56, 144, 20 },
    { 1, 0, 80, 176, 19 },
    { 1, 0, 80, 16, 19 },
    { 1, 162, 80, 14, 19 },
    { 1, 16, 80, 144, 19 },
    { 1, 0, 104, 176, 19 },
    { 1, 0, 104, 16, 19 },
    { 1, 162, 104, 14, 19 },
    { 1, 16, 104, 144, 19 },
    { 1, 176, 56, 24, 20 },
    { 1, 176, 80, 24, 19 },
    { 1, 176, 104, 24, 19 },
    { 1, 160, 128, 32, 32 },
    { 1, 160, 160, 32, 32 },
    { 1, 192, 128, 32, 32 },
    { 1, 192, 160, 32, 32 },
    { 1, 224, 0, 32, 97 },
    { 1, 224, 0, 32, 80 },
    { 1, 184, 128, 16, 32 },
    { 1, 184, 160, 16, 32 },
    { 1, 160, 0, 32, 32 },
    { 1, 160, 24, 32, 32 },
    { 1, 192, 0, 32, 32 },
    { 1, 192, 24, 32, 32 },
    { 1, 184, 0, 16, 32 },
    { 1, 184, 24, 16, 32 },
    { 1, 184, 16, 16, 16 },
    { 2, 0, 0, 59, 16 },
    { 2, 41, 0, 18, 16 },
    { 2, 0, 16, 61, 16 },
    { 2, 0, 32, 48, 16 },
    { 2, 0, 48, 51, 16 },
    { 2, 0, 64, 66, 16 },
    { 2, 0, 80, 66, 16 },
    { 2, 41, 80, 25, 16 },
    { 2, 0, 96, 59, 16 },
    { 2, 0, 112, 54, 16 },
    { 2, 0, 128, 52, 16 },
    { 2, 0, 144, 52, 16 },
    { 2, 0, 160, 88, 16 },
    { 2, 112, 160, 141, 24 },
    { 2, 160, 0, 48, 32 },
    { 2, 160, 32, 48, 32 },
    { 2, 160, 64, 48, 32 },
    { 2, 160, 96, 48, 32 },
    { 2, 208, 0, 48, 32 },
    { 2, 208, 32, 48, 32 },
    { 2, 208, 64, 48, 32 },
    { 2, 208, 96, 48, 32 },
    { 2, 0, 176, 40, 16 },
    { 2, 64, 0, 16, 80 },
    { 2, 80, 0, 16, 80 },
    { 2, 96, 0, 16, 80 },
    { 2, 72, 80, 64, 80 },
    { 2, 112, 0, 16, 32 },
    { 2, 128, 0, 16, 32 },
    { 2, 144, 0, 16, 32 },
    { 2, 112, 32, 20, 48 },
    { 2, 140, 32, 20, 48 },
    { 2, 112, 32, 16, 48 },
    { 2, 128, 32, 16, 48 },
    { 2, 144, 32, 16, 48 },
    { 2, 0, 192, 256, 32 },
    { 2, 0, 224, 144, 32 },
    { 3, 64, 0, 32, 16 },
    { 3, 64, 0, 32, 32 },
    { 4, 0, 0, 176, 32 },
    { 4, 0, 80, 208, 176 },
    { 4, 0, 32, 72, 16 },
    { 1, 0, 192, 80, 32 },
    { 1, 112, 192, 80, 32 },
    { 1, 80, 192, 32, 32 },
    { 1, 0, 128, 160, 32 },
    { 1, 0, 128, 32, 32 },
    { 1, 128, 128, 32, 32 },
    { 1, 32, 128, 96, 32 },
    { 1, 0, 160, 160, 32 },
    { 1, 0, 160, 32, 32 },
    { 1, 128, 160, 32, 32 },
    { 1, 32, 160, 96, 32 },
    { 3, 64, 0, 32, 16 },
};
#endif
SglSprite D_0083A880[2] = {
    { 113, 0, 0, 432, 396, 160, 32 },
    { 16, 0, 0, 455, 401, 112, 24 },
};

#ifdef VERSION_F2
#else
/* File 1 only. */
s32 D_0083B010[8] = { 0x0, 0x10500, 0x20a00, 0x30f00, 0x35400, 0x45900, 0x0, 0x0 };
#endif
#ifdef VERSION_F2
#else
/* File 1 only. */
char D_0083B600[] = "data\\rom\\scene\\pit_tex\\result.tex";
#endif
#ifdef VERSION_F2
#else
/* File 1 only. */
char D_0083B630[] = "data\\rom\\scene\\item_msg\\evelist.dat";
#endif
#ifdef VERSION_F2
#else
/* File 1 only. */
char D_0083B660[] = "data\\rom\\scene\\item_msg\\spitem.dat";
#endif
#ifdef VERSION_F2
#else
/* File 1 only. */
char D_0083B690[] = "data\\rom\\scene\\item_msg\\newfact.dat";
#endif
SglSprite D_0083AF00[1] = {
    { 104, 0, 0, 216, 128, 208, 176 },
};

#ifdef VERSION_F2
#else
/* File 1 only. */
SglSprite D_0083A840[5] = {
    { 0, 0, 0, 88, 24, 200, 24 },
    { 1, 0, 0, 88, 24, 320, 24 },
    { 2, 0, 0, 88, 24, 200, 24 },
    { 3, 0, 0, 88, 24, 200, 24 },
    { 4, 0, 0, 88, 24, 320, 24 },
};
#endif
#ifdef VERSION_F2
#else
/* File 1 only. */
SglSprite D_0083A8B0[22] = {
    { 57, 0, 0, 32, 46, 32, 32 },
    { 58, 0, 0, 32, 369, 32, 32 },
    { 59, 0, 0, 576, 46, 32, 32 },
    { 60, 0, 0, 576, 369, 32, 32 },
    { 61, 0, 0, 64, 46, 512, 32 },
    { 62, 0, 0, 64, 369, 512, 32 },
    { 63, 0, 0, 32, 78, 576, 291 },
    { 49, 0, 0, 32, 46, 32, 32 },
    { 50, 0, 0, 32, 369, 32, 32 },
    { 51, 0, 0, 576, 46, 32, 32 },
    { 52, 0, 0, 576, 369, 32, 32 },
    { 53, 0, 0, 32, 78, 32, 97 },
    { 53, 0, 0, 32, 175, 32, 97 },
    { 53, 0, 0, 32, 272, 32, 97 },
    { 53, 0, 1, 576, 78, 32, 97 },
    { 53, 0, 1, 576, 175, 32, 97 },
    { 53, 0, 1, 576, 272, 32, 97 },
    { 55, 0, 0, 64, 46, 512, 32 },
    { 56, 0, 0, 64, 369, 512, 32 },
    { 106, 0, 0, 24, 21, 80, 32 },
    { 107, 0, 0, 536, 21, 80, 32 },
    { 108, 0, 0, 104, 21, 432, 32 },
};
#endif
#ifdef VERSION_F2
#else
/* File 1 only. */
SglSprite D_0083AC90[44] = {
    { 23, 0, 0, 392, 64, 16, 32 },
    { 24, 0, 0, 560, 64, 16, 32 },
    { 25, 0, 0, 408, 64, 152, 32 },
    { 23, 0, 0, 56, 96, 16, 32 },
    { 24, 0, 0, 560, 96, 16, 32 },
    { 25, 0, 0, 72, 96, 488, 32 },
    { 23, 0, 0, 56, 128, 16, 32 },
    { 24, 0, 0, 560, 128, 16, 32 },
    { 25, 0, 0, 72, 128, 488, 32 },
    { 23, 0, 0, 56, 160, 16, 32 },
    { 24, 0, 0, 560, 160, 16, 32 },
    { 25, 0, 0, 72, 160, 488, 32 },
    { 23, 0, 0, 56, 192, 16, 32 },
    { 24, 0, 0, 560, 192, 16, 32 },
    { 25, 0, 0, 72, 192, 488, 32 },
    { 23, 0, 0, 56, 224, 16, 32 },
    { 24, 0, 0, 560, 224, 16, 32 },
    { 25, 0, 0, 72, 224, 488, 32 },
    { 26, 0, 0, 56, 281, 88, 24 },
    { 73, 0, 0, 70, 286, 59, 16 },
    { 35, 0, 0, 56, 307, 16, 20 },
    { 37, 0, 0, 72, 307, 232, 20 },
    { 39, 0, 0, 56, 326, 16, 19 },
    { 41, 0, 0, 72, 326, 232, 19 },
    { 39, 0, 0, 56, 345, 16, 19 },
    { 41, 0, 0, 72, 345, 232, 19 },
    { 43, 0, 0, 56, 364, 16, 19 },
    { 45, 0, 0, 72, 364, 232, 19 },
    { 46, 0, 0, 304, 307, 24, 20 },
    { 47, 0, 0, 304, 326, 24, 19 },
    { 47, 0, 0, 304, 345, 24, 19 },
    { 48, 0, 0, 304, 364, 24, 19 },
    { 37, 0, 0, 328, 307, 232, 20 },
    { 36, 0, 0, 560, 307, 16, 20 },
    { 41, 0, 0, 328, 326, 232, 19 },
    { 40, 0, 0, 560, 326, 16, 19 },
    { 41, 0, 0, 328, 345, 232, 19 },
    { 40, 0, 0, 560, 345, 16, 19 },
    { 45, 0, 0, 328, 364, 232, 19 },
    { 44, 0, 0, 560, 364, 16, 19 },
    { 9, 0, 0, 48, 400, 123, 16 },
    { 8, 0, 0, 192, 400, 70, 16 },
    { 12, 0, 0, 516, 24, 16, 24 },
    { 14, 0, 0, 516, 24, 32, 24 },
};
#endif
#ifdef VERSION_F2
#else
/* File 1 only. */
char D_0083B760[] = "\222B\220\254\227\246\201@  %3d\201\223";
#endif

void draw_single_sprites(SglSprite *s, s32 n, u32 color, s32 opaque);
void draw_single_sprites_one_picture(SglSprite *s, SglPicture *pic, s32 n, u32 color, s32 opaque);
void rescache_alloc_load_variantA(s32 id, u32 addr);
char *get_results_note_text(s32 k);
void draw_animated_cursor(void);
char *SpecialItem_CopyName(u16 id);
char *get_results_chapter_line(s32 chapter, s32 line);

/* Loads the screen's six pictures from result.tex.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void load_result_texture_six_views(void) {
    u8 *buf;
    u8 *unpacked;
    u32 *t;
    s32 i;

    set_current_asset_registry_key(0x2600);
    buf = gOptionsWorkMemory[0];
    unpacked = (u8 *)((u32)buf + 0x100000);     /* match: integer arithmetic */
    if (gfx_decode_image_dispatch(D_0083B600, buf, 1, 0) != 0) {
        lz_decompress_halfwords(buf, unpacked);
        for (t = gSglText->tex, i = 0; i < 6; i++, t++) {
            rescache_alloc_load_variantA(i + 0x2600, (u32)(unpacked + D_0083B010[i]));
            *t = rescache_lookup_current(i + 0x2600);
        }
        D_0048C00E[0] = 0;
        D_0048C00C[0] = 0;
        D_0048C00D[0] = 0;
        D_0048BF88[0] = 0;
        D_0048C02A[0] = 0;
        load_item_message_files(0);
    }
}

/* Sets the text screen up: clears its work, loads its pictures and the three message files.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void init_single_text_screen(void) {
    s32 n;

    gSglText = gScreenWorkMem[0];
    memset(gSglText, 0, sizeof(SglText));
    load_result_texture_six_views();
    gSglText->text = (void *)D_003065FC[0];
    n = gfx_decode_image_dispatch(D_0083B630, gSglText->text, 1, 0);
    gSglText->unk90 = (u8 *)gSglText->text + n;
    n = gfx_decode_image_dispatch(D_0083B660, gSglText->unk90, 1, 0);
    gSglText->notes = (void *)(gSglText->unk90 + n);
    gfx_decode_image_dispatch(D_0083B690, gSglText->notes, 1, 0);
    FrontEnd_LoadSoundBank2();
    Results_AddToSystemSave(1);
}

/* Draws the list page: the backdrop and its pictures, the share of the chapter's events found, five lines of the list
   from the top one shown (with arrows when there are more above or below), and the names of the files picked up.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void draw_single_item_list_page(void) {
    s32 i;
    s32 place;           /* in D_0083AEC0 */
    s32 x;
    s32 y;
    s32 end;
    s32 factPlace;
    char buf[256];
    s32 k;              /* an item, then a fact's index */
    char *line;
    s32 chapter;

    /* match: this declaration order. */
    /* The backdrop, frame and pictures (the chapter's own title picture among them). */
    flSetRenderState(RS_ZWRITE, 0);
    draw_single_sprites(D_0083ABB8, 1, 0x30000060, 0);
    draw_menu_backdrop_and_border();
    flSetRenderState(RS_ZWRITE, 0);
    draw_single_sprites(D_0083ABB8, 1, 0, 0);
    draw_single_sprites(D_0083A8B0, 0x16, 0xFFFFFFFF, 0);
    draw_single_sprites(&D_0083A840[gSglText->chapter], 1, 0xFFFFFFFF, 1);
    draw_single_sprites(D_0083AC30, 2, D_0023B9A0, 0);
    draw_single_sprites(D_0083AC48, 6, D_0023B9A4, 0);
    draw_single_sprites(D_0083AC90, 0x2C, 0xFFFFFFFF, 0);
    draw_animated_cursor();
    set_active_font_draw_order(-2);
    set_active_font_packed_rgba(0x80808080);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    /* The share found, as a percentage. */
    sprintf(buf, D_0083B760, Score_GetEventsFoundPercent());
    set_active_font_cursor_xy(D_0083AEC0[0].x, D_0083AEC0[0].y);
    draw_text_at_cursor(buf);
    set_font_square_size(0x12);
    i = gSglText->top;
    chapter = gSglText->chapter;
    /* Five lines of the list, from the top one shown. */
    for (place = 1, end = i + 5; i < end; place++, i++) {
        k = gSglText->items[i];
        if (k == -1) {
            break;
        }
        x = D_0083AEC0[place].x;
        y = D_0083AEC0[place].y;
        line = get_results_chapter_line(chapter, k);
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(line);
    }
    /* The arrows: up when lines are above, down when more are below. */
    if (gSglText->top != 0) {
        draw_single_sprites(D_0083AEA0, 1, 0xFFFFFFFF, 0);
    }
    if (gSglText->top + 5 < gSglText->nitems) {
        draw_single_sprites(D_0083AEAC, 1, 0xFFFFFFFF, 0);
    }
    set_font_square_size(0x10);
    /* The files picked up. */
    for (factPlace = 6, k = 0; k < gWorldState.fileCount; factPlace++, k++) {
        set_active_font_cursor_xy(D_0083AEC0[factPlace].x, D_0083AEC0[factPlace].y);
        draw_text_at_cursor(SpecialItem_CopyName(gWorldState.files[k]));
    }
    flSetRenderState(RS_ZWRITE, 1);
}

/* Answers line `line` of chapter `chapter`'s list, decoded into the work's line buffer.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
char *get_results_chapter_line(s32 chapter, s32 line) {
    /* match: the offsets taken first and added to the pointer in turn give the original's registers. */
    s32 off = line * 0x40;
    s32 base = chapter * 0x1000;
    char *src = (char *)gSglText->text;
    char *dst = gSglText->line;
    s32 n;
    s32 i;
    src += base;
    src += off;
    n = strlen(src);

    for (i = 0; i < n; i++) {
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
    return gSglText->line;
}

/* Answers the x that centres n letters (10 dots wide each) on the 640-dot-wide screen.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline s32 Centred(s32 n) {
    return (0x280 - n * 10) / 2;
}

/* Draws the note shown, each line centred.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_results_note(void) {
    char line[256];
    s32 y;
    char *s;
    s32 n;

    flSetRenderState(RS_ZWRITE, 0);
    draw_single_sprites(D_0083ABB8, 1, 0x30000060, 0);
    draw_single_sprites(D_0083AF00, 1, 0xFFFFFFFF, 0);
    draw_menu_backdrop_and_border();
    flSetRenderState(RS_ZWRITE, 0);
    draw_single_sprites(D_0083ABB8, 1, 0, 0);
    draw_single_sprites(D_0083AF0C, 0x15, 0xFFFFFFFF, 0);
    set_active_font_draw_order(-2);
    set_active_font_packed_rgba(0x80808080);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    y = 0x90;
    for (s = get_results_note_text(gSglText->note), n = 0; *s != 0; s++) {
        if (*s == '\n') {
            line[n] = 0;
            set_active_font_cursor_xy(Centred(strlen(line)), y);
            draw_text_at_cursor(line);
            y += 0x18;
            n = 0;
        } else {
            line[n] = *s;
            n++;
        }
    }
}

/* Answers note k (below NOTES), decoded into the work's buffer.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
char *get_results_note_text(s32 k) {
    /* match: as in get_results_chapter_line. */
    s32 off;
    char *src;
    char *dst;
    s32 n;
    s32 i;

    if (k < 0 || k > NOTES - 1) {
        return NULL;
    }
    off = k * 0x100;
    src = (char *)gSglText->notes;
    dst = gSglText->buf;
    src += off;
    n = strlen(src);
    for (i = 0; i < n; i++) {
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
    return gSglText->buf;
}

/* Draws n sprites. A sprite of kind 0 shows part of one of the screen's pictures (D_0083A2A0 says which part), tinted
   color, mirrored when flip is set; any other kind is a plain rectangle of color. opaque picks the other way of
   blending with what is behind. As GAME.BIN's ScreenSprites_Draw.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_single_sprites(SglSprite *s, s32 n, u32 color, s32 opaque) {
    u32 tex;
    SglBox b;
    SpriteQuad q;
    SpriteQuad *qp;
    SglPicture *d;
    s32 i;

    for (i = 0; i < n; i++, s++) {
        /* A picture: pick its texture and part, then draw it. */
        if (s->kind == 0) {
            d = &D_0083A2A0[s->id];
            tex = gSglText->tex[d->tex];
            qp = &q;   /* match: the local's address is taken here, as the matching code has it; not retried without */
            if (tex != 0) {
                if (opaque == 0) {
                    set_blend_mode(4, 5);
                } else {
                    /* A plain rectangle. */
                    set_blend_mode(4, 1);
                }
                flSetRenderState(RS_TEX_FILTER, 0x10000);
                flSetRenderState(RS_ZWRITE, 0);
                flReloadTexture(1, &tex);
                flSetRenderState(RS_TEXTURE, tex);
                qp->x = s->x;
                qp->y = s->y;
                qp->w = s->w;
                qp->h = s->h;
                qp->color = color;
                if (s->flip) {
                    qp->u0 = d->u + d->w - 1;
                    qp->u1 = d->u;
                    qp->v0 = d->v;
                    qp->v1 = d->v + d->h - 1;
                } else {
                    qp->u0 = d->u;
                    qp->u1 = d->u + d->w - 1;
                    qp->v0 = d->v;
                    qp->v1 = d->v + d->h - 1;
                }
                Sprite2D_DrawTexRectScreen(qp);
            }
        } else {
            set_blend_mode(4, 5);
            b.x0 = s->x;
            b.y0 = s->y;
            b.x1 = b.x0 + s->w;
            b.y1 = b.y0 + s->h;
            b.color = color;
            Sprite2D_DrawRectScreen(&b);
        }
    }
}

/* Draws n sprites as draw_single_sprites does, all with the one picture part d.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_single_sprites_one_picture(SglSprite *s, SglPicture *d, s32 n, u32 color, s32 opaque) {
    u32 tex;
    SglBox b;
    SpriteQuad q;
    SpriteQuad *qp;
    s32 i;

    for (i = 0; i < n; i++, s++) {
        if (s->kind == 0) {
            tex = gSglText->tex[d->tex];
            qp = &q;   /* match: the local's address is taken here, as the matching code has it; not retried without */
            if (tex != 0) {
                if (opaque == 0) {
                    set_blend_mode(4, 5);
                } else {
                    set_blend_mode(4, 1);
                }
                flSetRenderState(RS_TEX_FILTER, 0x10000);
                flSetRenderState(RS_ZWRITE, 0);
                flReloadTexture(1, &tex);
                flSetRenderState(RS_TEXTURE, tex);
                qp->x = s->x;
                qp->y = s->y;
                qp->w = s->w;
                qp->h = s->h;
                qp->color = color;
                if (s->flip) {
                    qp->u0 = d->u + d->w - 1;
                    qp->u1 = d->u;
                    qp->v0 = d->v;
                    qp->v1 = d->v + d->h - 1;
                } else {
                    qp->u0 = d->u;
                    qp->u1 = d->u + d->w - 1;
                    qp->v0 = d->v;
                    qp->v1 = d->v + d->h - 1;
                }
                Sprite2D_DrawTexRectScreen(qp);
            }
        } else {
            set_blend_mode(4, 5);
            b.x0 = s->x;
            b.y0 = s->y;
            b.x1 = b.x0 + s->w;
            b.y1 = b.y0 + s->h;
            b.color = color;
            Sprite2D_DrawRectScreen(&b);
        }
    }
}

/* Answers the place of id in gNpcIdRecords, or 999 when it is not there (as GAME.BIN's NpcRecord_FindIndex).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u16 find_single_picture_index(u16 id) {
    u16 r = 999;
    u16 i;
    s32 cur;

    for (i = 0; (cur = gNpcIdRecords[i].id) != 999; i++) {
        if (id == cur) {
            r = i;
            break;
        }
    }
    return r;
}

/* Draws the moving cursor: the next 32-dot frame of picture 5 each time.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_animated_cursor(void) {
    SglPicture pic;

    pic.tex = 5;
    pic.u = gSglText->anim;
    pic.v = 0;
    pic.w = 0x20;
    pic.h = 0x20;
    draw_single_sprites_one_picture(D_0083A898, &pic, 1, 0xFF804000, 0);
    draw_single_sprites(D_0083A880, 2, 0xFFFFFFFF, 0);
    gSglText->anim = (gSglText->anim + 1) & 0x1F;
}
