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

#ifdef VERSION_F1_PAL   /* the texts and pictures come in the chosen language */
extern u8 gOptionsLanguage[];
extern char *D_00206A50[];              /* per language, the letters its file names end with */
/* A sprite as three pairs of halfwords (picture, place, size), the way it is copied. */
typedef struct {
    SglPos p[3];
} SpritePairs;
extern SpritePairs D_0072B320;          /* the note's title */
extern SglSprite D_0072B32C[];
extern s32 D_0072B340[];                /* per language, the title's width on the screen */
extern s32 D_0072B360[];                /* and in its picture */
#define NOTE_TITLE 0
#define CURSOR_SPRITES 5
#define TEXT_LENGTH(s) measure_text_width((const u8 *)(s))
char **get_results_page_text(s32 n);
s32 load_event_list_text(void *to);
s32 load_nwfact_text(void *to);
u8 *func_006AF580(void);
void func_006AF590(void);
void func_006AFDE0(s32 n);
#else
#define CURSOR_SPRITES 2
#define TEXT_LENGTH(s) strlen(s)
#endif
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
#define CURSOR_SPRITES 2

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
#define TEXT_LENGTH(s) strlen(s)

/* Gets the results text screen ready: loads its six pictures from result.tex, clears five bytes of the game's shared
   state (their use is not known yet) and loads the item message files. Runs once, as the screen opens.
   Steps: the pictures go into the picture store under numbers 0x2600 to 0x2605 (this screen's group). The packed file
   is read into the options screen's spare memory and unpacked 0x100000 bytes (1 MB) further on; D_0083B010 lists
   where each of the six pictures starts inside it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void load_result_texture_six_views(void) {
#ifdef VERSION_F1_PAL
    char name[256];
#endif
    u8 *buf;
    u8 *unpacked;
    u32 *t;
    s32 i;

    set_current_asset_registry_key(0x2600);
    buf = gOptionsWorkMemory[0];
    unpacked = (u8 *)((u32)buf + 0x100000);     /* match: integer arithmetic */
#ifdef VERSION_F1_PAL
    sprintf(name, D_0083B600, D_00206A50[gOptionsLanguage[0]]);
    if (gfx_decode_image_dispatch(name, buf, 1, 0) != 0) {
#else
    if (gfx_decode_image_dispatch(D_0083B600, buf, 1, 0) != 0) {
#endif
        lz_decompress_halfwords(buf, unpacked);
        for (t = gSglText->tex, i = 0; i < 6; i++, t++) {
            rescache_alloc_load_variantA(i + 0x2600, (u32)(unpacked + D_0083B010[i]));
            *t = rescache_lookup_current(i + 0x2600);
        }
#ifdef VERSION_F1_PAL
        func_006AF590();
        func_006AFDE0(-1);
#else
        D_0048C00E[0] = 0;
        D_0048C00C[0] = 0;
        D_0048C00D[0] = 0;
        D_0048BF88[0] = 0;
        D_0048C02A[0] = 0;
        load_item_message_files(0);
#endif
    }
}

/* Sets the results text screen up as it opens: clears its working memory (gSglText, the screen's own notes), loads
   its pictures and three message files (evelist.dat the chapters' event lines, spitem.dat the special items,
   newfact.dat the notes, each loaded straight after the one before), loads the menu sounds and adds this play to the
   system save. No call to it by name is found in either program.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void init_single_text_screen(void) {
    s32 n;

    gSglText = gScreenWorkMem[0];
    memset(gSglText, 0, sizeof(SglText));
#ifdef VERSION_F1_PAL
    gSglText->text = (void *)D_003065FC[0];
    n = load_event_list_text(gSglText->text);
    gSglText->notes = (void *)((u8 *)gSglText->text + n);
    load_nwfact_text(gSglText->notes);
    FrontEnd_LoadSoundBank2();
    load_result_texture_six_views();
    gSglText->unk90 = func_006AF580();
    Results_AddToSystemSave(0);
#else
    load_result_texture_six_views();
    /* The three files go one after another into the options screen's spare memory (D_003065FC). unk90 holds
       spitem.dat; nothing in this file reads it. */
    gSglText->text = (void *)D_003065FC[0];
    n = gfx_decode_image_dispatch(D_0083B630, gSglText->text, 1, 0);
    gSglText->unk90 = (u8 *)gSglText->text + n;
    n = gfx_decode_image_dispatch(D_0083B660, gSglText->unk90, 1, 0);
    gSglText->notes = (void *)(gSglText->unk90 + n);
    gfx_decode_image_dispatch(D_0083B690, gSglText->notes, 1, 0);
    FrontEnd_LoadSoundBank2();
    Results_AddToSystemSave(1);
#endif
}

/* Draws the list page of File 1's results, every frame it is on screen: the backdrop and its pictures, the share of
   the chapter's events found, five lines of the list from the top one shown (with arrows when there are more above or
   below), and the names of the files picked up. Sizes are in dots (screen pixels); text sizes are the width of one
   letter's square.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void draw_single_item_list_page(void) {
    s32 i;
    s32 place;           /* which text place (D_0083AEC0, the page's list of text positions) */
    s32 x;
    s32 y;
    s32 end;
    s32 factPlace;
    char buf[256];
    s32 k;              /* an item, then a fact's index */
    char *line;
    s32 chapter;
#ifdef VERSION_F1_PAL
    char **texts;
#endif

    /* match: this declaration order. */
    /* The backdrop, frame and pictures (the chapter's own title picture among them). The backdrop is drawn once
       faintly (colour 0x30000060, mostly see-through), then again with colour 0; 0x16 is 22 sprites, 0x2C 44. */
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
    set_font_square_size(0x14);         /* 20-dot letters */
    set_active_font_palette_index(0);
#ifdef VERSION_F1_PAL
    texts = get_results_page_text(0);
    sprintf(buf, D_0083B760, texts[10], Score_GetEventsFoundPercent());
#else
    /* The share found, as a percentage. */
    sprintf(buf, D_0083B760, Score_GetEventsFoundPercent());
#endif
    set_active_font_cursor_xy(D_0083AEC0[0].x, D_0083AEC0[0].y);
    draw_text_at_cursor(buf);
    set_font_square_size(0x12);         /* 18-dot letters for the list */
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
    set_font_square_size(0x10);         /* 16-dot letters */
    /* The files picked up. */
    for (factPlace = 6, k = 0; k < gWorldState.fileCount; factPlace++, k++) {
        set_active_font_cursor_xy(D_0083AEC0[factPlace].x, D_0083AEC0[factPlace].y);
        draw_text_at_cursor(SpecialItem_CopyName(gWorldState.files[k]));
    }
    flSetRenderState(RS_ZWRITE, 1);
}

/* Gives line `line` of chapter `chapter`'s event list as readable text. The lines are stored scrambled in evelist.dat
   (every letter's bits flipped); this flips them back into the screen's one-line store and returns it. Each line takes
   0x40 bytes (64) and each chapter 0x1000 (64 lines). Both games' list pages call it for each line they show.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
char *get_results_chapter_line(s32 chapter, s32 line) {
    /* Code note: working out both distances first, then adding them one at a time, rebuilds the original. */
    s32 off = line * 0x40;
    s32 base = chapter * 0x1000;
    char *src = (char *)gSglText->text;
    char *dst = gSglText->line;
    s32 n;
    s32 i;
    src += base;
    src += off;
    n = strlen(src);

    /* Flip every bit of each letter back, then end the text. */
    for (i = 0; i < n; i++) {
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
    return gSglText->line;
}

/* Gives the left edge (in dots) that centres n letters, 10 dots wide each, on the 640-dot-wide screen; 0x280 is 640.
   draw_results_note uses it for each line of a note.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline s32 Centred(s32 n) {
    return (0x280 - n * 10) / 2;
}

/* Draws the note now on screen (gSglText->note: one of the notes, newfact.dat's entries, found in this play), each
   line centred. Runs every frame while the results show the notes found, after the stats and list pages; the player
   presses a button to go to the next one. Both games' results screens call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_results_note(void) {
    char line[256];
    s32 y;
    char *s;
    s32 n;
#ifdef VERSION_F1_PAL
    SglSprite title;
    s32 v;      /* its width, then its place */
#endif

    flSetRenderState(RS_ZWRITE, 0);
    draw_single_sprites(D_0083ABB8, 1, 0x30000060, 0);
    draw_single_sprites(D_0083AF00, 1, 0xFFFFFFFF, 0);
    draw_menu_backdrop_and_border();
    flSetRenderState(RS_ZWRITE, 0);
    draw_single_sprites(D_0083ABB8, 1, 0, 0);
#ifdef VERSION_F1_PAL
    draw_single_sprites(D_0083AF0C, 0x13, 0xFFFFFFFF, 0);
    D_0083A2A0[NOTE_TITLE].w = D_0072B360[gOptionsLanguage[0]];
    *(SpritePairs *)&title = D_0072B320;
    v = D_0072B340[gOptionsLanguage[0]];
    title.w = v;
    v = (0x280 - v) / 2;
    title.x = v;
    draw_single_sprites(&title, 1, 0xFFFFFFFF, 0);
    draw_single_sprites(D_0072B32C, 1, 0xFFFFFFFF, 0);
#else
    draw_single_sprites(D_0083AF0C, 0x15, 0xFFFFFFFF, 0);
#endif
    set_active_font_draw_order(-2);
    set_active_font_packed_rgba(0x80808080);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    y = 0x90;   /* the first line 144 dots from the top; each next line 0x18 (24) dots lower */
    for (s = get_results_note_text(gSglText->note), n = 0; *s != 0; s++) {
        if (*s == '\n') {
            line[n] = 0;
            set_active_font_cursor_xy(Centred(TEXT_LENGTH(line)), y);
            draw_text_at_cursor(line);
            y += 0x18;
            n = 0;
        } else {
            line[n] = *s;
            n++;
        }
    }
}

/* Gives note k as readable text, or nothing (NULL) when k is not a note number (0 to NOTES - 1: 15 notes in File 1,
   17 in File 2). Notes are 0x100 bytes (256) each in newfact.dat, stored scrambled; this flips each letter back into
   the screen's note store. draw_results_note calls it.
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
    /* Flip every bit of each letter back, then end the text. */
    for (i = 0; i < n; i++) {
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
    return gSglText->buf;
}

/* Draws n sprites (flat 2D pictures on the screen). A sprite of kind 0 shows part of one of the screen's pictures
   (the table of picture parts, D_0083A2A0, says which part), tinted color, mirrored when flip is set; any other kind
   is a plain rectangle of color. opaque picks the other way of blending a picture with what is behind. GAME.BIN (the
   main game program) has the same code as ScreenSprites_Draw. Every results page calls it, each frame, in both games.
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
#ifdef VERSION_F1_PAL
            qp = &q;
            if (s->id == 1) {   /* the title is wider in one language */
                if (gOptionsLanguage[0] == 1) {
                    d->w = 0xC8;
                } else {
                    d->w = 0xC0;
                }
            }
            tex = gSglText->tex[d->tex];
#else
            tex = gSglText->tex[d->tex];
            qp = &q;   /* Code note: kept as the original has it */
#endif
            if (tex != 0) {
                /* Blending: the usual see-through way, or the other way when opaque is set. */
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
            /* A plain rectangle of colour. */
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

/* Draws n sprites as draw_single_sprites does, all with the one picture part d. Only draw_animated_cursor uses it,
   for the moving cursor.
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
            qp = &q;   /* Code note: kept as the original has it */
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

/* Finds a character's place in the game's list of character records (gNpcIdRecords, which ends with id 999), or
   gives 999 when id is not in it. Despite its name it looks up a character, not a picture: the stats page of both
   games' results uses the place to show a character's name instead of the scenario's. GAME.BIN (the main game
   program) has the same code as NpcRecord_FindIndex.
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

/* Draws the moving cursor and two more sprites beside it, every frame the stats or list page shows. The cursor is a
   32-by-32-dot window onto picture 5, tinted 0xFF804000; each call slides the window 1 dot right, wrapping back after
   32 dots, so the picture scrolls slowly (about one second for the whole loop at 30 frames a second).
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
    draw_single_sprites(D_0083A880, CURSOR_SPRITES, 0xFFFFFFFF, 0);
    gSglText->anim = (gSglText->anim + 1) & 0x1F;
}
