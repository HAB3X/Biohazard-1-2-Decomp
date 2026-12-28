// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | menus > collection > collection_f1.c */
/* File 1's front-end screens reached from the title's main menu, in DEMO.BIN: the COLLECTION (main menu entry 2: a shop
   where the player spends points on pictures, movies, music and costumes, then views them), the options (entry 4:
   controller, sound, brightness, screen position, save and load, and where the game reads its files), the hard disk
   install screen (entry 5), and the records screen (entry 3: the play records kept on the memory card).

   Words used below. A "frame" is one picture the game draws, 30 a second; the step functions run once a frame. The
   "demo work" (gDemoWork) is the block of memory these screens keep their notes in. A "menu text" (MenuText) is one
   picture or box of a screen's layout: its place, size and, for a picture, its piece of a texture (a MenuFont). Buttons
   as these screens read them: 0x20 confirms (O on the Japanese disc), 0x10 goes back (X), 1 and 2 are up and down, 4
   and 8 left and right. Fade 8 fades in from black, 7 out to black; 9 and 10 are the short fades between sub-screens.

   Games: File 1 only.
   Versions: Japanese. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/render_state.h"
#include "ctrl_bits.h"
#include "syssave.h"
#include "demopages.h"
#include "options.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "sce.h"
#include "engine_controllers_and_keyboard_decls.h"
#include "engine_files_and_disc_decls.h"
#include "engine_memory_cards_decls.h"
#include "engine_movies_decls.h"
#include "engine_sound_decls.h"
#include "engine_text_decls.h"
#include "menus_character_select_decls.h"
#include "shared_decls.h"
#include "menus_types.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "partner_ai_file2.h"
#include "menus_collection_types.h"
#include "sprite2d.h"
#include "engine_drawing_decls.h"
#include "menus_title_screen_decls.h"
#include "lobby_rooms_and_floors_f1_decls.h"
#include "menus_collection_f1_decls.h"
#include "afs_files_decls.h"

/* Used by the US and PAL code below only. */
extern void *D_0023BE40;        /* the demo work */

#ifdef VERSION_F1_PAL
/* The PAL disc keeps the collection's text and prompts per language. */
extern char ***D_0054D560[], ***D_0054D580[], ***D_0054D5A0[];
extern char **D_0054D5C0[], **D_0054D5E0[], **D_0054D600[], **D_0054D620[], **D_0054D640[], **D_0054D660[];
extern MenuText *D_0054D680[];

/* The lines that describe record n.
   PAL File 1 only.
   Games: File 1 only.
   Versions: The PAL release only. */
char **Record_GetDescription(s32 n) {
    return D_0054D560[gOptions.language][n];
}

/* The lines that describe costume n.
   PAL File 1 only.
   Games: File 1 only.
   Versions: The PAL release only. */
char **Costume_GetDescription(s32 n) {
    return D_0054D580[gOptions.language][n];
}

/* The lines that say how costume n is used.
   PAL File 1 only.
   Games: File 1 only.
   Versions: The PAL release only. */
char **Costume_GetCondition(s32 n) {
    return D_0054D5A0[gOptions.language][n];
}

/* The lines under a costume.
   PAL File 1 only.
   Games: File 1 only.
   Versions: The PAL release only. */
char **Costume_GetNote(void) {
    return D_0054D5C0[gOptions.language];
}

/* The names of the groups of movies.
   PAL File 1 only.
   Games: File 1 only.
   Versions: The PAL release only. */
static char **Movie_GetGroupNames(void) {
    return D_0054D5E0[gOptions.language];
}

/* The names of the movies.
   PAL File 1 only.
   Games: File 1 only.
   Versions: The PAL release only. */
static char **Movie_GetNames(void) {
    return D_0054D600[gOptions.language];
}

/* The names of the sound tracks.
   PAL File 1 only.
   Games: File 1 only.
   Versions: The PAL release only. */
char **Sound_GetTrackNames(void) {
    return D_0054D620[gOptions.language];
}

/* The collection's text.
   PAL File 1 only.
   Games: File 1 only.
   Versions: The PAL release only. */
char **Collection_GetText(void) {
    return D_0054D640[gOptions.language];
}

/* The files of the prize pictures.
   PAL File 1 only.
   Games: File 1 only.
   Versions: The PAL release only. */
char **Prize_GetPictureFiles(void) {
    return D_0054D660[gOptions.language];
}

/* The prompts' button pictures, from the nth on.
   PAL File 1 only.
   Games: File 1 only.
   Versions: The PAL release only. */
MenuText *Collection_GetPromptSprites(s32 n) {
    return D_0054D680[gOptions.language] + n;
}

#define COLLECTION_TEXT(n) text[n]
#define RECORD_DESCRIPTION(n) Record_GetDescription(n)
#define COSTUME_DESCRIPTION(n) Costume_GetDescription(n)
#define COSTUME_CONDITION(n) Costume_GetCondition(n)
#define COSTUME_NOTE Costume_GetNote()
#define MOVIE_GROUP_NAMES Movie_GetGroupNames()
#define MOVIE_NAMES Movie_GetNames()
#define COLLECTION_BOUGHT Collection_GetText()[5]
#define COLLECTION_UNIT Collection_GetText()[14]
#define COLLECTION_PROMPTS(n) Collection_GetPromptSprites((n) - 106)
#else
#define COLLECTION_TEXT(n) gCollectionStrings[n]
#define RECORD_DESCRIPTION(n) gEntryDescriptions[n]
#define COSTUME_DESCRIPTION(n) gCostumeCaptions[n]
#define COSTUME_CONDITION(n) gCostumeNotes[n]
#define COSTUME_NOTE gSameTypeWarning
#define MOVIE_GROUP_NAMES gMovieGroupNames
#define MOVIE_NAMES gMovieNames
#define COLLECTION_BOUGHT gBoughtMark[0]
#define COLLECTION_UNIT gPointsUnit[0]
#define COLLECTION_PROMPTS(n) &gCollectionLayout[n]
#endif

/* File 1's demo menus: text items drawn with draw_collection_layout_sprites. */



void draw_collection_layout_sprites(MenuText *t, MenuFont *font, s32 n, u32 color);
void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 b, s32 c, const char *text);

MenuFont gCollectionFonts[74] = {
    { 1, 0, 0, 512, 384 },
    { 0, 160, 16, 16, 40 },
    { 0, 176, 16, 48, 40 },
    { 0, 223, 16, 16, 40 },
    { 0, 0, 16, 104, 160 },
    { 0, 104, 16, 8, 160 },
    { 0, 112, 16, 24, 160 },
    { 0, 136, 16, 8, 104 },
    { 0, 144, 16, 8, 104 },
    { 0, 152, 16, 8, 104 },
    { 0, 0, 0, 104, 16 },
    { 0, 136, 0, 80, 12 },
    { 0, 136, 120, 200, 72 },
    { 0, 392, 0, 64, 16 },
    { 0, 256, 80, 128, 40 },
    { 0, 456, 0, 32, 16 },
    { 0, 320, 0, 72, 16 },
    { 0, 320, 16, 80, 16 },
    { 0, 320, 32, 60, 16 },
    { 0, 320, 48, 60, 16 },
    { 0, 320, 64, 60, 16 },
    { 0, 400, 16, 16, 24 },
    { 0, 416, 16, 16, 24 },
    { 0, 432, 16, 16, 24 },
    { 0, 448, 16, 16, 24 },
    { 0, 464, 16, 16, 24 },
    { 0, 480, 16, 16, 24 },
    { 0, 400, 40, 16, 24 },
    { 0, 416, 40, 16, 24 },
    { 0, 432, 40, 16, 24 },
    { 0, 448, 40, 16, 24 },
    { 0, 464, 40, 16, 24 },
    { 0, 384, 80, 16, 88 },
    { 0, 160, 56, 96, 32 },
    { 0, 160, 88, 96, 32 },
    { 0, 384, 48, 16, 16 },
    { 0, 384, 64, 8, 16 },
    { 0, 392, 64, 8, 16 },
    { 0, 400, 64, 8, 16 },
    { 0, 408, 64, 8, 16 },
    { 0, 416, 64, 8, 16 },
    { 0, 424, 64, 8, 16 },
    { 0, 432, 64, 8, 16 },
    { 0, 440, 64, 8, 16 },
    { 0, 448, 64, 8, 16 },
    { 0, 456, 64, 8, 16 },
    { 0, 464, 64, 8, 16 },
    { 0, 384, 48, 16, 16 },
    { 0, 456, 80, 40, 16 },
    { 0, 256, 0, 64, 64 },
    { 0, 400, 96, 16, 16 },
    { 0, 416, 96, 16, 16 },
    { 0, 432, 96, 16, 16 },
    { 0, 446, 96, 16, 16 },
    { 0, 464, 96, 16, 16 },
    { 0, 480, 96, 16, 16 },
    { 0, 496, 96, 16, 16 },
    { 0, 400, 112, 16, 16 },
    { 0, 416, 112, 16, 16 },
    { 0, 432, 112, 16, 16 },
    { 0, 446, 112, 16, 16 },
    { 0, 464, 112, 16, 16 },
    { 0, 480, 112, 16, 16 },
    { 0, 496, 112, 16, 16 },
    { 0, 496, 80, 16, 16 },
    { 0, 480, 40, 32, 32 },
    { 36, 0, 160, 232, 80 },
    { 36, 0, 0, 224, 160 },
    { 0, 448, 80, 8, 8 },
    { 0, 400, 80, 16, 16 },
    { 0, 416, 80, 16, 16 },
    { 0, 432, 80, 16, 16 },
    { 1, 336, 440, 56, 40 },
    { 0, 336, 136, 32, 17 },
};
MenuText gCollectionLayout[126] = {
    { 0, 0, 0, 0, 32, 640, 384 },
    { 1, 0, 0, 0, 32, 144, 40 },
    { 2, 0, 0, 144, 32, 48, 40 },
    { 3, 0, 0, 192, 32, 256, 40 },
    { 2, 0, 1, 448, 32, 48, 40 },
    { 1, 0, 1, 496, 32, 144, 40 },
    { 4, 0, 0, 16, 112, 104, 160 },
    { 5, 0, 0, 120, 112, 480, 160 },
    { 6, 0, 0, 600, 112, 24, 160 },
    { 7, 0, 0, 16, 296, 8, 104 },
    { 8, 0, 0, 24, 296, 360, 104 },
    { 9, 0, 0, 384, 296, 8, 104 },
    { 10, 0, 0, 16, 280, 104, 16 },
    { 12, 0, 0, 424, 328, 200, 72 },
    { 13, 0, 0, 432, 329, 64, 16 },
    { 14, 0, 0, 456, 352, 128, 40 },
    { 15, 0, 0, 576, 368, 32, 16 },
    { 16, 0, 0, 24, 281, 72, 16 },
    { 17, 0, 0, 24, 281, 80, 16 },
    { 18, 0, 0, 24, 281, 56, 16 },
    { 19, 0, 0, 24, 281, 60, 16 },
    { 20, 0, 0, 24, 281, 48, 16 },
    { 0, 0, 0, 560, 360, 16, 24 },
    { 10, 0, 0, 16, 97, 104, 16 },
    { 10, 0, 0, 96, 97, 104, 16 },
    { 10, 0, 0, 176, 97, 104, 16 },
    { 10, 0, 0, 256, 97, 104, 16 },
    { 10, 0, 0, 336, 97, 104, 16 },
    { 16, 0, 0, 24, 97, 72, 16 },
    { 17, 0, 0, 104, 97, 80, 16 },
    { 18, 0, 0, 184, 97, 56, 16 },
    { 19, 0, 0, 264, 97, 60, 16 },
    { 20, 0, 0, 344, 97, 48, 16 },
    { 11, 0, 0, 16, 101, 80, 12 },
    { 11, 0, 0, 96, 101, 80, 12 },
    { 11, 0, 0, 176, 101, 80, 12 },
    { 11, 0, 0, 256, 101, 80, 12 },
    { 11, 0, 0, 336, 101, 80, 12 },
    { 16, 0, 0, 24, 101, 54, 12 },
    { 17, 0, 0, 104, 101, 60, 12 },
    { 18, 0, 0, 184, 101, 42, 12 },
    { 19, 0, 0, 264, 101, 45, 12 },
    { 20, 0, 0, 344, 101, 36, 12 },
    { 47, 0, 0, 24, 117, 16, 16 },
    { 0, 0, 0, 48, 120, 8, 16 },
    { 48, 0, 0, 40, 160, 40, 16 },
    { 0, 0, 0, 72, 176, 8, 16 },
    { 49, 0, 0, 20, 134, 64, 44 },
    { 50, 0, 0, 94, 160, 16, 16 },
    { 50, 0, 1, 530, 160, 16, 16 },
    { 52, 0, 0, 94, 272, 16, 16 },
    { 52, 0, 1, 530, 272, 16, 16 },
    { 51, 0, 0, 110, 160, 420, 16 },
    { 54, 0, 0, 94, 176, 16, 96 },
    { 55, 0, 0, 530, 176, 16, 96 },
    { 53, 0, 0, 110, 272, 420, 16 },
    { 56, 0, 0, 110, 176, 420, 96 },
    { 57, 0, 0, 320, 272, 16, 16 },
    { 57, 0, 1, 568, 272, 16, 16 },
    { 59, 0, 0, 320, 288, 16, 16 },
    { 59, 0, 1, 568, 288, 16, 16 },
    { 58, 0, 0, 336, 272, 232, 16 },
    { 60, 0, 0, 336, 288, 232, 16 },
    { 64, 0, 0, 218, 254, 16, 16 },
    { 50, 0, 0, 44, 96, 16, 16 },
    { 50, 0, 1, 580, 96, 16, 16 },
    { 52, 0, 0, 44, 376, 16, 16 },
    { 52, 0, 1, 580, 376, 16, 16 },
    { 51, 0, 0, 60, 96, 520, 16 },
    { 54, 0, 0, 44, 104, 16, 272 },
    { 55, 0, 0, 580, 104, 16, 272 },
    { 53, 0, 0, 60, 376, 520, 16 },
    { 56, 0, 0, 60, 104, 520, 272 },
    { 66, 0, 0, 336, 112, 228, 108 },
    { 66, 0, 0, 336, 230, 228, 68 },
    { 50, 0, 0, 344, 304, 16, 16 },
    { 50, 0, 1, 584, 304, 16, 16 },
    { 52, 0, 0, 344, 392, 16, 16 },
    { 52, 0, 1, 584, 392, 16, 16 },
    { 51, 0, 0, 360, 304, 224, 16 },
    { 54, 0, 0, 344, 320, 16, 72 },
    { 55, 0, 0, 584, 320, 16, 72 },
    { 53, 0, 0, 360, 392, 224, 16 },
    { 56, 0, 0, 360, 320, 224, 72 },
    { 65, 0, 1, 24, 60, 32, 32 },
    { 65, 0, 0, 584, 60, 32, 32 },
    { 34, 0, 0, 488, 48, 96, 32 },
    { 31, 0, 0, 528, 52, 16, 24 },
    { 67, 0, 0, 96, 144, 224, 160 },
    { 67, 0, 1, 320, 144, 224, 160 },
    { 32, 0, 0, 512, 168, 16, 88 },
    { 64, 0, 1, 372, 169, 16, 16 },
    { 64, 0, 0, 420, 169, 16, 16 },
    { 64, 0, 1, 372, 193, 16, 16 },
    { 64, 0, 0, 420, 193, 16, 16 },
    { 64, 0, 1, 372, 217, 16, 16 },
    { 64, 0, 0, 420, 217, 16, 16 },
    { 64, 0, 1, 372, 241, 16, 16 },
    { 64, 0, 0, 420, 241, 16, 16 },
    { 67, 0, 0, 96, 144, 224, 160 },
    { 67, 0, 1, 320, 144, 224, 160 },
    { 32, 0, 0, 512, 168, 16, 88 },
    { 0, 0, 0, 560, 52, 16, 24 },
    { 68, 0, 0, 0, 0, 8, 8 },
    { 64, 0, 0, 280, 168, 16, 16 },
    { 0, 1, 0, 144, 170, 176, 17 },
    { 70, 0, 0, 136, 264, 16, 16 },
    { 71, 0, 0, 272, 264, 16, 16 },
    { 70, 0, 0, 136, 264, 16, 16 },
    { 71, 0, 0, 272, 264, 16, 16 },
    { 70, 0, 0, 296, 280, 16, 16 },
    { 71, 0, 0, 320, 280, 16, 16 },
    { 70, 0, 0, 136, 264, 16, 16 },
    { 71, 0, 0, 272, 264, 16, 16 },
    { 70, 0, 0, 296, 280, 16, 16 },
    { 71, 0, 0, 320, 280, 16, 16 },
    { 50, 0, 0, 120, 192, 16, 16 },
    { 50, 0, 1, 504, 192, 16, 16 },
    { 52, 0, 0, 120, 232, 16, 16 },
    { 52, 0, 1, 504, 232, 16, 16 },
    { 51, 0, 0, 136, 192, 368, 16 },
    { 54, 0, 0, 120, 208, 16, 24 },
    { 55, 0, 0, 504, 208, 16, 24 },
    { 53, 0, 0, 136, 232, 368, 16 },
    { 56, 0, 0, 136, 208, 368, 24 },
    { 0, 1, 0, 320, 170, 176, 17 },
};
extern char *gCollectionStrings[];

/* Draws the COLLECTION screen's top bar (five pictures) and its heading "COLLECTION".
   Runs every frame the COLLECTION is open.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void draw_collection_background_and_heading(void *m) {
    draw_collection_layout_sprites(&gCollectionLayout[1], gCollectionFonts, 5, -1);
#ifdef VERSION_F1_PAL
    create_text_message_unless_suppressed(0, 0x140, 0x2A, 1, 0x18, Collection_GetText()[0]);
#else
    create_text_message_unless_suppressed(0, 0x140, 0x2A, 1, 0x18, gCollectionStrings[0]);
#endif
}

/* Puts the COLLECTION screen back to the grid, waiting for the player's next choice (screen 2, step 2; c is the
   screen's state). The windows (pictures, costumes, movies, sounds) call it when they close.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void return_collection_to_interactive(u8 *c) {
    c[1] = 2;
    c[2] = 2;
    c[3] = 0;
}

typedef struct {
    u8 unk0[0xC];
    s32 value;          /* 0xC */
} MenuNum;

/* Draws the player's points (m->value) in the COLLECTION screen's corner, one digit picture at a time from the right,
   16 pixels apart (the digit pictures are entries 21 to 30, 0x15 to 0x1E, of the screen's picture pieces). Below 0
   shows as 0. Runs every frame the COLLECTION is open.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void draw_collection_reward_points_decimal(MenuNum *m) {
    MenuText t = gCollectionLayout[22];
    s32 v;
    s16 *x = &t.x;

    v = m->value;
    if (v < 0) {
        v = 0;
    }
    do {
        t.id = v % 10 + 0x15;
        draw_collection_layout_sprites(&t, gCollectionFonts, 1, -1);
        *x -= 0x10;
        v /= 10;
    } while (v > 0);
}

/* Draws n pictures of the COLLECTION screen's layout in one colour: each one a piece of a loaded prize picture (the
   pictures stored from place 0x2600, 9,728, on; each piece says which), turned left to right when its flip mark is set,
   or a plain box when it has no picture. Pictures that are not loaded are skipped. Called every frame for each group of
   COLLECTION pictures.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void draw_collection_layout_sprites(MenuText *t, MenuFont *font, s32 n, u32 color) {
    s32 tex;
    Box2D b;
    Sprite2D s;
    Sprite2D *sp;
    MenuFont *f;
    s32 i;
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *c;

    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], c = &b.c[0]; i < n; i++, t++) {
        if (t->kind == 0) {
            sp = &s;
            f = &font[t->id];
            tex = rescache_lookup_current(f->tex + 0x2600);
            if (tex == 0) {
                continue;
            }
            set_blend_mode(4, 5);
            flSetRenderState(RS_TEX_FILTER, 0x10000);
            flSetRenderState(RS_ZWRITE, 0);
            flReloadTexture(1, &tex);
            flSetRenderState(RS_TEXTURE, tex);
            sp->x = t->x;
            sp->y = t->y;
            sp->w = t->w;
            sp->h = t->h;
            sp->color = color;
            if (t->flip) {
                sp->u0 = f->u + f->w - 1;
                sp->u1 = f->u;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            } else {
                sp->u0 = f->u;
                sp->u1 = f->u + f->w - 1;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            }
            Sprite2D_DrawTexRectScreen(sp);
        } else {
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
            Sprite2D_DrawRectScreen(&b);
        }
    }
}

void stop_three_stream_channels(void);

/* Lets go of the demo work (gDemoWork back to none) and stops the three sound streams (music, voices and other long
   sounds). Runs when the options, COLLECTION or hard disk install screen closes.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void DemoWork_Release(void) {
    gDemoWork = NULL;
    stop_three_stream_channels();
}

/* Changes a value by `step` with left (button 4, lower) and right (button 8, higher), staying inside 0 to max - 1.
   Plays the cursor sound when it changed. Out: the new value. (It works as Title_MoveListCursor does, on left and
   right.)
   Called every frame by the controller and sound settings screens.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Demo_MoveListCursor(u16 keys, s32 cur, s32 max, s32 step) {
    s32 old = cur;

    if ((keys & 4) && cur - step >= 0) {
        cur -= step;
    }
    if ((keys & 8) && cur + step < max) {
        cur += step;
    }
    if (cur != old) {
        request_bank_twelve_sound_by_event(2);
    }
    return cur;
}

void dispatch_collection_state(u8 *s);

/* The COLLECTION screen's job, once a frame: clears last frame's texts and runs the screen while its state is 0. State
   1 is the way out: it moves the title screen's own step on (c[1]), and the title then frees the prizes and returns to
   the main menu.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void run_collection_menu_task(s8 *c) {
    clear_message_queue();
    switch (gCollectionMenuState[0]) {
    case 0:
        dispatch_collection_state(gCollectionMenuState);
        break;
    case 1:
        c[1]++;
        break;
    }
}

/* The COLLECTION's notes (gCollectionMenuState; 0x48 bytes): the screen, its step, the cursor, the points and the
   windows' counters. */
typedef struct {
    u8 unk0;
    u8 screen;          /* 0x01: the screen (gCollectionScreens) */
    u8 step;            /* 0x02 */
    u8 sub;             /* 0x03 */
    s8 list;            /* 0x04: the list on show: 0 pictures, 1 costumes, 2 movies, 3 sounds, 4 extras */
    s8 unk5;            /* 0x05: the yes/no cursor (0 Yes, 1 No) */
    s16 pick;           /* 0x06: the entry picked */
    s16 wait;           /* 0x08: frames left */
    u8 unkA[0xC - 0xA];
    s32 value;          /* 0x0C: the points shown (draw_collection_reward_points_decimal) */
    s16 top;            /* 0x10: the first cell of the grid shown */
    s16 timer;          /* 0x12: frames left (stops at 0) */
    u8 unk14[4];
    s32 low;            /* 0x18: the points left after paying; value counts down to this */
    s32 rate;           /* 0x1C: points taken off a frame while paying */
    s16 pageCount;      /* 0x20: the pages of all the pictures bought (build_purchased_picture_page_counts) */
    s16 page;           /* 0x22: the page shown, among those */
    s16 picture;        /* 0x24: the picture shown */
    s16 picturePage;    /* 0x26: its page */
    s8 movieGroup;      /* 0x28: the movie player's scenario group chosen */
    s8 groupMovie;      /* 0x29: its movie chosen */
    s8 firstGroup;       /* 0x2A: the first group shown */
    s8 firstMovie;     /* 0x2B: the first movie shown */
    s8 groupCount;      /* 0x2C: the groups */
    s8 cursor;          /* 0x2D: the sound player's line chosen */
    s8 first;           /* 0x2E: the first line shown */
    s8 lines;           /* 0x2F */
    u8 unk30[0x35 - 0x30];
    s8 unk35;           /* 0x35: the window's stage (1 frame only, 2 with its contents) */
    u8 shortOfPoints;   /* 0x36: "Not enough points" is showing */
    u8 unk37[2];
    s8 unlit;           /* 0x39: the picked line is not lit */
    s8 bought;          /* 0x3A: something was bought this visit (save on leaving) */
    u8 unk3B;
    s32 music;          /* 0x3C: the menu's background movie is playing */
    s32 frames;         /* 0x40 */
    s32 paused;         /* 0x44 */
} MenuState;            /* 0x48 */

RecordEntry gCollectionSounds[16] = {
    { 0, 0, 0x9B, 1000, { 0x9E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 1, { 0x00, 0x00 } },
    { 0, 0, 0x9C, 1000, { 0x9F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 2, { 0x00, 0x00 } },
    { 0, 0, 0x9D, 1000, { 0xA0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 3, { 0x00, 0x00 } },
    { 0, 0, 0x9E, 1000, { 0xA1, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 4, { 0x00, 0x00 } },
    { 0, 0, 0x9F, 1000, { 0xA2, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 5, { 0x00, 0x00 } },
    { 0, 0, 0xA0, 2000, { 0xA3, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 6, { 0x00, 0x00 } },
    { 0, 0, 0xA1, 2000, { 0xA4, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 7, { 0x00, 0x00 } },
    { 0, 0, 0xA2, 2000, { 0xA5, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 8, { 0x00, 0x00 } },
    { 0, 0, 0xA3, 2000, { 0xA6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 9, { 0x00, 0x00 } },
    { 0, 0, 0xA4, 2000, { 0xA7, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 10, { 0x00, 0x00 } },
    { 0, 0, 0xA5, 2000, { 0xA8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 11, { 0x00, 0x00 } },
    { 0, 0, 0xA6, 2000, { 0xA9, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 12, { 0x00, 0x00 } },
    { 0, 0, 0xA7, 2000, { 0xAA, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 13, { 0x00, 0x00 } },
    { 0, 0, 0xA8, 2000, { 0xAB, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 14, { 0x00, 0x00 } },
    { 0, 0, 0xA9, 2000, { 0xAC, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 15, { 0x00, 0x00 } },
    { 0, 0, 0xAA, 2000, { 0xAD, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 16, { 0x00, 0x00 } },
};
extern RecordEntry *gRecordLists[];       /* per list */
extern void (*gCollectionScreens[])(u8 *s);     /* the screens' steps */
extern void (*gObtainSteps[])(MenuState *m);

MenuText gRecordsMenuBoxes[9] = {
    { 2, 0, 0, 0, 32, 640, 384 },
    { 3, 0, 0, 0, 32, 144, 56 },
    { 4, 0, 0, 144, 32, 48, 56 },
    { 5, 0, 0, 192, 32, 256, 56 },
    { 4, 0, 1, 448, 32, 48, 56 },
    { 3, 0, 0, 496, 32, 144, 56 },
    { 37, 0, 0, 272, 418, 16, 16 },
    { 0, 1, 0, 160, 176, 320, 32 },
    { 0, 1, 0, 160, 216, 320, 32 },
};
extern char *gRecordsLines[];
void MenuText_DrawList(MenuText *t, s32 n, u32 color);
void stop_three_stream_channels(void);
char *gDiscSourceWords[4] = {
    "HDD SETTINGS", "DVD-ROM",
    "HDD", ":EXIT",
};
extern char *gDiscSourcePrompts[][2];       /* per setting: the two prompt lines (first) ... */


#define SUB (&gDemoWork->settings)

/* Closes an options sub-screen and returns to the options list: clears its step, cursor and counters. Each sub-screen
   (pad, sound, brightness, position, hard disk settings) calls it when the player leaves it.
   Code note: kept private to this file (static) and placed before its callers, as the original needs.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static void Menu_ClearSubScreen(void) {
    SUB->unk3 = 0;
    SUB->step = 0;
    SUB->unk1 = 0;
    SUB->unkA = 0;
    SUB->unk8 = 0;
    SUB->line = 0;
}

/* The options' "HDD SETTINGS" screen: the player picks whether the game reads its files from the DVD-ROM or from the
   hard disk (the options list shows this line only when the game is installed on the hard disk). Left picks the hard
   disk, right the DVD-ROM; X takes the choice and goes back. One frame; it draws itself. Its waits are 10 frames (a
   third of a second).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void step_disc_source_screen(void *unused, u16 pressed) {
    s32 i;
    SettingsScreenWork *w = SUB;

    switch (w->step) {
    case 0:
        /* Step 0: stop the options' movie and music; a short fade in. */
        Movie_StopAndDestroy();
        stop_three_stream_channels();
        SUB->unk15C = 0;
        SUB->timer = 10;
        AreaFade_Start(10);
        SUB->step++;
        break;
    case 1:
        /* Step 1: wait 10 frames. */
        if (--w->timer == 0) {
            SUB->step++;
        }
        break;
    case 2:
        /* Step 2: X keeps the choice (switch_file_source_hdd_or_disc) and leaves; left and right switch it. */
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            switch_file_source_hdd_or_disc(gFilesFromHddOption[0]);
            SUB->step = 3;
        } else if (pressed & 8) {
            if (gFilesFromHddOption[0] == 1) {
                request_bank_twelve_sound_by_event(2);
                gFilesFromHddOption[0] = 0;
            }
        } else if (pressed & 4) {
            if (gFilesFromHddOption[0] == 0) {
                request_bank_twelve_sound_by_event(2);
                gFilesFromHddOption[0] = 1;
            }
        }
        break;
    case 3:
        /* Step 3: a short fade out. */
        w->timer = 10;
        AreaFade_Start(9);
        SUB->step++;
        break;
    case 4:
        /* Step 4: after 10 frames, back to the options list. */
        if (--w->timer == 0) {
            Menu_ClearSubScreen();
            return;
        }
        break;
    }
    /* Draw the screen: the frame, the chosen source's box, the words (skipping the source not chosen), and two lines
       that say what the choice does. */
    MenuText_DrawList(gDiscSourceBoxes, 6, -1);
    MenuText_DrawList(gDiscSourceLitBox, 1, gMenuBoxLitColour);
    if (gFilesFromHddOption[0] == 0) {
        MenuText_DrawList(gDiscSourceDvdBox, 1, -1);
    } else {
        MenuText_DrawList(gDiscSourceHddBox, 1, -1);
    }
    MenuText_DrawList(gDiscSourceOtherPieces, 0xA, -1);
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    for (i = 0; i < 4; i++) {
        if (gFilesFromHddOption[0] == 1) {
            if (i == 1) {
                continue;
            }
        } else if (i == 2) {
            continue;
        }
        set_active_font_cursor_xy(gDiscSourceTextPlaces[i].x, gDiscSourceTextPlaces[i].y);
        draw_text_at_cursor(gDiscSourceWords[i]);
    }
    set_font_square_size(0x14);
    set_active_font_cursor_xy(0x88, 0xD4);
    draw_text_at_cursor(gDiscSourcePrompts[gFilesFromHddOption[0]][0]);
    draw_text_at_cursor(gDiscSourcePromptsSecondLine[gFilesFromHddOption[0]][0]);
}


#ifdef VERSION_F1_PAL
char **get_records_page_labels(void);       /* 0x1B5CA0 */
char **get_records_button_labels(void);     /* 0x1B5CC0 */
void func_1B5090(char *s);
#define RECORD_LABELS text
#define RECORD_TEXT(s) func_1B5090(s)
#define RECORD_TEXT_WIDTH(s) measure_text_width((const u8 *)(s))
#else
#define RECORD_LABELS gRecordsLines
#define RECORD_TEXT(s) draw_text_at_cursor(s)
#define RECORD_TEXT_WIDTH(s) strlen(s)
#endif


/* Draws the records screen's first menu: its frame, the two choices (SINGLE PLAY DATA and NETWORK PLAY DATA) with the
   chosen one lit, the heading and the help line. File 2's draw_records_menu does the same.
   Runs every frame while that menu is up.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void RecordsMenu_Draw(void *work) {
    MenuText box;
    s32 i;
    s32 x;
    s32 y;
    s32 w;
#ifdef VERSION_F1_PAL
    char **text;
#endif

    /* The menu's seven layout pictures, then its two choice boxes, the picked one lit. */
    MenuText_DrawList(gRecordsMenuBoxes, 7, -1);
    for (i = 0; i < 2; i++) {
        box = gRecordsMenuBoxes[i + 7];
        if (i == (&gDemoWork->menu)->pick) {
            MenuText_DrawList(&box, 1, gMenuBoxLitColour);
        } else {
            MenuText_DrawList(&box, 1, gMenuBoxColour);
        }
    }
#ifdef VERSION_F1_PAL
    text = get_records_page_labels();
#endif
    /* The heading at its place, in 24-pixel letters at normal colour. */
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_cursor_xy(gRecordsTextPlaces[0].x, gRecordsTextPlaces[0].y);
    RECORD_TEXT(RECORD_LABELS[0]);
    /* The two choices, each centred in a 320-pixel box (12 pixels a letter) from x 160. */
    for (i = 1; i < 3; i++) {
        char **line;

        x = 0xA0;
        y = gRecordsTextPlaces[i].y;
        line = &RECORD_LABELS[i];
        w = RECORD_TEXT_WIDTH(*line);
        x += (0x140 - w * 12) / 2;
        set_active_font_cursor_xy(x, y);
        RECORD_TEXT(*line);
    }
#ifndef VERSION_F1_PAL
    set_active_font_cursor_xy(gRecordsTextPlaces[6].x, gRecordsTextPlaces[6].y);
    draw_text_at_cursor(gRecordsLines[6]);
#endif
}

#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
extern MenuPos gUsRecordLabelPlaces[];  /* where the five labels go */
extern char *gUsRecordLabels[];         /* the five labels (US) */
#endif

/* Draws a records page: its frame with the tab of the page shown lit (five tabs), the scroll bar (drawn in pieces 16
   dots long), the kind of play as its title, the help lines, and the page's heading line with up to twelve lines below
   it from the first line shown.
   Runs every frame while a records page is up.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void RecordsPage_Draw(DemoScreenWork *work) {
    MenuText box;
    s32 line;
    s32 n;
    s32 y;
    s32 j;
    s32 first;
    s16 down;
    s32 i;
#ifdef VERSION_F1_PAL
    char **text;
    s32 x;
#endif

    MenuText_DrawList(gRecordsPageBoxes, 0x14, -1);
    for (i = 0; i < 5; i++) {
        if (i == (&gDemoWork->records)->page) {
            box = gRecordsPageBoxes[i + 0x14];
            MenuText_DrawList(&box, 1, gMenuBoxLitColour);
        }
    }
    MenuText_DrawList(&gRecordsPageBoxes[25], JP_WEST(0xA, 5), -1);
    box = gRecordsPageBoxes[35];
    /* The scroll bar's handle: moved down by the lines scrolled, drawn 16 dots at a time. */
    n = (s32)gDemoWork->list.bar;
    if (n >= 0) {
        down = (f32)(u32)(&gDemoWork->records)->scroll * gDemoWork->list.step;
        box.y = box.y + down;
        box.h = 0x10;
        for (;;) {
            MenuText_DrawList(&box, 1, -1);
            if (n - 0x10 <= 0) {
                if (n <= 0) {
                    break;
                }
                box.h = n;
                n = 0;
            } else {
                n -= 0x10;
            }
            box.y += 0x10;
        }
    }
#ifdef VERSION_F1_PAL
    text = get_records_page_labels();
#endif
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    i = (&gDemoWork->records)->kind;
#ifdef VERSION_F1_PAL
    n = measure_text_width((const u8 *)(text[i + 1]));
    set_active_font_cursor_xy((0x280 - n * 12) / 2, gRecordsTextPlaces[i + 8].y);
    func_1B5090(text[i + 1]);
#else
    set_active_font_cursor_xy(gRecordsTextPlaces[i + 8].x, gRecordsTextPlaces[i + 8].y);
    draw_text_at_cursor(gRecordsLines[i + 1]);
#endif
    set_font_square_size(0x14);
    for (i = 4; i < 6; i++) {
        set_active_font_cursor_xy(gRecordsTextPlaces[i].x, gRecordsTextPlaces[i].y);
        RECORD_TEXT(RECORD_LABELS[i]);
    }
    set_font_square_size(0x14);
    /* The heading line, then up to twelve lines of the page (gRecordPageLines) from the scroll place. */
    y = 0x86;
    first = (&gDemoWork->records)->scroll;
    set_active_font_cursor_xy(0x28, y);
    set_active_font_packed_rgba(0x80808080);
    draw_text_with_colour_tags(gRecordPageLines[0], 0x28, y, 0x14);
    y += 0x14;
    for (j = 1; j < 13; j++) {
        line = first + j;
        if (!(line < work->records.lines)) {
            break;
        }
        set_active_font_cursor_xy(0x28, y);
        set_active_font_packed_rgba(0x80808080);
        draw_text_with_colour_tags(gRecordPageLines[line], 0x28, y, 0x14);
        y += 0x14;
    }
#ifdef VERSION_F1_US
    /* The US discs write five labels of their own over the page. */
    for (i = 0; i < 5; i++) {
        set_active_font_cursor_xy(gUsRecordLabelPlaces[i].x, gUsRecordLabelPlaces[i].y);
        set_active_font_packed_rgba(0x80808080);
        draw_text_at_cursor(gUsRecordLabels[i]);
    }
#endif
#ifdef VERSION_F1_PAL
    /* The PAL disc centres them. */
    text = get_records_button_labels();
    set_font_square_size(0x12);
    set_active_font_packed_rgba(0x80808080);
    for (i = 0; i < 5; i++) {
        x = gUsRecordLabelPlaces[i].x;
        y = gUsRecordLabelPlaces[i].y;
        n = (0x68 - measure_text_width((const u8 *)(text[i])) * 9) / 2;
        set_active_font_cursor_xy(x + n, y);
        func_1B5090(text[i]);
    }
#endif
}

/* Clears the COLLECTION screen's state (gCollectionMenuState) before it opens, so it starts at its first screen.
   Runs when the player picks COLLECTION on the main menu.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void clear_collection_menu_context(void) {
    memset(gCollectionMenuState, 0, sizeof(MenuState));
}

/* A COLLECTION grid step: goes to the next step with a wait of 10 frames (a third of a second). Runs for one frame when
   the grid opens (gGridSteps lists the steps). The name's "ten" is that 10-frame wait.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void begin_collection_catalogue_ten_update(MenuState *m) {
    m->step++;
    m->wait = 10;
}

/* A COLLECTION step: counts the wait down, then goes to the next step.
   Runs every frame of that wait.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void finish_collection_catalogue_delay(MenuState *m) {
    if (--m->wait <= 0) {
        m->step++;
    }
}

/* A COLLECTION step: goes to the next step with a wait of 1 frame and the pop-up window's mode cleared.
   Runs for one frame when the player picks an entry on sale (gObtainSteps lists the steps).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void initialize_collection_purchase_dialogue(MenuState *m) {
    m->step++;
    m->wait = 1;
    m->unk35 = 0;
}

/* A COLLECTION step: counts the wait down, then goes on to the "Obtain it?" question with No chosen. Runs every frame
   of that wait.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void finish_collection_purchase_delay(MenuState *m) {
    if (--m->wait <= 0) {
        m->step++;
        m->sub = 0;
        m->unk5 = 1;
    }
}

/* A COLLECTION step: counts the wait down while "Not enough points" shows, then goes back to choosing (step 3). Runs
   every frame of that wait (gObtainSteps lists it).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void finish_collection_insufficient_points(MenuState *m) {
    if (--m->wait <= 0) {
        m->step = 3;
        m->shortOfPoints = 0;
    }
}

/* A COLLECTION step: counts the wait down, then goes to the next step at its start.
   Runs every frame of that wait.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void finish_collection_purchase_close_delay(MenuState *m) {
    if (--m->wait <= 0) {
        m->step++;
        m->sub = 0;
    }
}

/* Counts the COLLECTION screen's timer (m->timer) down by one a frame until it reaches 0; the grid's cursor blinks by
   that timer. Runs every frame the COLLECTION is open.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void tick_collection_cursor_blink_countdown(MenuState *m) {
    if (m->timer != 0) {
        if (--m->timer <= 0) {
            m->timer = 0;
        }
    }
}

/* A menu's fade (bytes at 0x30): in (1) fades from black and holds, else fades out; 1 when it is done. */
typedef struct {
    u8 unk0[0x30];
    u8 state;           /* 0x30 */
    s8 hold;            /* 0x31 */
    s8 wait;            /* 0x32 */
    u8 alpha;           /* 0x33 */
    u8 unk34;
    u8 mode;            /* 0x35 */
} MenuFade;

/* One frame of a COLLECTION pop-up window's cover, with a sound. With `closing` set (sound 6): the cover goes from
   clear to solid, 0x20 a frame (solid is 0xFF), then holds for 3 and 4 frames. Otherwise (sound 5): it holds 4 and 3
   frames, then goes from solid to clear. f->mode tells the window's drawing which stage it is in. Out: 1 on the frame
   it finishes, else 0. Runs every frame while a window opens or closes.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
u8 animate_collection_modal_open_or_close(MenuFade *f, s32 closing) {
    u8 done = 0;

    /* Clear to solid: start, rise 0x20 a frame, wait 3 frames, wait 4 frames, done. */
    if (closing) {
        switch (f->state) {
        case 0:
            f->state++;
            f->hold = 0;
            f->wait = 0;
            f->alpha = 0;
            f->mode = 1;
            request_bank_twelve_sound_by_event(6);
            break;
        case 1:
            if (f->alpha >= 0xDF) {
                f->state++;
                f->alpha = 0xFF;
                f->mode = 0;
            } else {
                /* Raise the cover by 0x20 a frame (solid is 0xFF, so about 8 frames). */
                f->alpha += 0x20;
            }
            break;
        case 2:
            if (++f->wait >= 3) {
                f->state++;
                f->wait = 3;
            }
            break;
        case 3:
            if (++f->hold >= 4) {
                f->alpha = 0;
                done = 1;
            }
            break;
        }
    } else {
        /* Solid to clear: start, wait 4 frames, wait 3 frames, fall 0x20 a frame, done. */
        switch (f->state) {
        case 0:
            f->state++;
            f->hold = 4;
            f->wait = 3;
            f->alpha = 0xFF;
            f->mode = 0;
            request_bank_twelve_sound_by_event(5);
            break;
        case 1:
            if (--f->hold <= 0) {
                f->state++;
                f->hold = 0;
            }
            break;
        case 2:
            if (--f->wait <= 0) {
                f->state++;
                f->wait = 0;
                f->mode = 1;
            }
            break;
        case 3:
            if (f->alpha <= 0x40) {
                f->alpha = 0;
                done = 1;
                f->mode = 2;
            } else {
                f->alpha -= 0x20;
            }
            break;
        }
    }
    return done;
}

/* The options and records screens' own texture pieces, which MenuText_DrawList draws from. */
MenuFont gOptionsFonts[58] = {
    { 0, 0, 0, 512, 384 },
    { 0, 336, 384, 176, 128 },
    { 1, 0, 0, 512, 384 },
    { 1, 0, 384, 16, 56 },
    { 1, 16, 384, 48, 56 },
    { 1, 64, 384, 16, 56 },
    { 1, 80, 384, 160, 40 },
    { 1, 80, 432, 16, 16 },
    { 1, 96, 432, 16, 16 },
    { 1, 112, 432, 16, 16 },
    { 1, 128, 432, 16, 16 },
    { 1, 144, 432, 48, 16 },
    { 1, 192, 432, 40, 16 },
    { 1, 248, 448, 8, 32 },
    { 1, 0, 448, 124, 32 },
    { 1, 128, 448, 48, 24 },
    { 1, 176, 448, 48, 24 },
    { 1, 0, 480, 128, 16 },
    { 1, 128, 472, 24, 24 },
    { 1, 0, 496, 16, 16 },
    { 1, 16, 496, 16, 16 },
    { 1, 32, 496, 16, 16 },
    { 1, 48, 496, 16, 16 },
    { 1, 144, 496, 16, 16 },
    { 1, 160, 496, 16, 16 },
    { 1, 176, 496, 16, 16 },
    { 1, 192, 496, 16, 16 },
    { 1, 208, 496, 16, 16 },
    { 1, 224, 496, 16, 16 },
    { 1, 240, 496, 16, 16 },
    { 0, 248, 464, 16, 16 },
    { 0, 264, 464, 16, 16 },
    { 0, 280, 464, 16, 8 },
    { 0, 296, 432, 16, 16 },
    { 0, 312, 432, 16, 16 },
    { 0, 297, 449, 16, 16 },
    { 0, 313, 449, 16, 16 },
    { 0, 297, 465, 16, 16 },
    { 0, 313, 465, 16, 16 },
    { 1, 224, 448, 24, 32 },
    { 1, 256, 408, 104, 24 },
    { 1, 360, 408, 16, 16 },
    { 1, 376, 408, 16, 16 },
    { 1, 392, 408, 16, 16 },
    { 1, 408, 408, 8, 16 },
    { 1, 424, 384, 88, 24 },
    { 1, 416, 408, 88, 24 },
    { 1, 256, 432, 72, 24 },
    { 1, 328, 432, 48, 24 },
    { 1, 376, 432, 112, 24 },
    { 1, 192, 472, 32, 16 },
    { 1, 232, 432, 16, 16 },
    { 1, 240, 416, 16, 16 },
    { 1, 152, 472, 40, 16 },
    { 1, 488, 432, 21, 21 },
    { 2, 0, 0, 256, 256 },
    { 1, 80, 432, 6, 16 },
    { 0, 280, 432, 16, 16 },
};

/* Draws n pictures of a screen's layout in one colour, from the options and records screens' own picture pieces
   (gOptionsFonts). A picture that is not loaded is skipped, and so is piece 2 (the full-screen background) while the
   options' movie plays behind it. Items with no picture are drawn as plain boxes. The options, records and hard disk
   install screens call it every frame they draw.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void MenuText_DrawList(MenuText *t, s32 n, u32 color) {
    s32 tex;
    Box2D b;
    Sprite2D s;
    Sprite2D *sp;
    MenuFont *f;
    s32 i;
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *c;

    flSetRenderState(RS_ALPHA_TEST, 5);
    flSetRenderState(RS_ALPHA_REF, 0);
    flSetRenderState(RS_ZWRITE, 0);
    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], c = &b.c[0]; i < n; i++, t++) {
        if (t->kind == 0) {
            f = &gOptionsFonts[t->id];
            sp = &s;
            if ((&gDemoWork->menu)->unk15C != 0 && t->id == 2) {
                continue;
            }
            tex = (&gDemoWork->menu)->tex[f->tex];
            if (tex == 0) {
                continue;
            }
            set_blend_mode(4, 5);
            flSetRenderState(RS_TEX_FILTER, 0x10000);
            flSetRenderState(RS_ZWRITE, 0);
            flReloadTexture(1, &tex);
            flSetRenderState(RS_TEXTURE, tex);
            sp->x = t->x;
            sp->y = t->y;
            sp->w = t->w;
            sp->h = t->h;
            sp->color = color;
            if (t->flip) {
                sp->u0 = f->u + f->w - 1;
                sp->u1 = f->u;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            } else {
                sp->u0 = f->u;
                sp->u1 = f->u + f->w - 1;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            }
            Sprite2D_DrawTexRectScreen(sp);
        } else {
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
            Sprite2D_DrawRectScreen(&b);
        }
    }
}

MenuText gInstallFrame[16] = {
    { 2, 0, 0, 0, 32, 640, 384 },
    { 3, 0, 0, 0, 32, 144, 56 },
    { 4, 0, 0, 144, 32, 48, 56 },
    { 5, 0, 0, 192, 32, 256, 56 },
    { 4, 0, 1, 448, 32, 48, 56 },
    { 3, 0, 0, 496, 32, 144, 56 },
    { 23, 0, 0, 64, 96, 16, 16 },
    { 23, 0, 1, 560, 96, 16, 16 },
    { 25, 0, 0, 64, 296, 16, 16 },
    { 25, 0, 1, 560, 296, 16, 16 },
    { 24, 0, 0, 80, 96, 480, 16 },
    { 27, 0, 0, 64, 112, 16, 184 },
    { 28, 0, 0, 560, 112, 16, 184 },
    { 26, 0, 0, 80, 296, 480, 16 },
    { 29, 0, 0, 80, 112, 480, 184 },
    { 0, 0, 0, 0, 0, 0, 0 },
};

void HddInstall_DrawFrame(void);
void HddInstall_DrawProgress(void);
/* The demo's task work: the title's, with the demo work after it. */
typedef struct {
    u8 unk0;
    s8 sub;             /* 0x01 */
    u8 unk2[0x18 - 2];
    s32 tex[4];         /* 0x18: the title's textures */
    u8 unk28[0x58 - 0x28];
    u16 pressed;        /* 0x58: buttons pressed (sticks too) */
    u16 held;           /* 0x5A: passed on with pressed */
    u8 unk5C[0x224 - 0x5C];
    u8 demo[0x188];     /* 0x224: gDemoWork */
} DemoTask;
void flSndAllStop(void);
void DemoWork_Release(void);


#define OPT (&gDemoWork->option)

s32 disabled_feature_query_zero(s32 id);
void step_options_menu(DemoTask *w, u16 pressed, u16 held);

/* Main menu entry 4, the options screen, once a frame. On its first frame it sets its work up: a copy of the options,
   three title pictures, and the list's length (6 lines, or 7 with the hard disk line when the game is installed,
   gHardDiskState 2 or more; debug switch 82, 0x52, would force 6, but it is always off). Then it runs the list and its
   sub-screens. On leaving, when something changed, it saves the options to the memory card first, then returns to the
   main menu.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Options_RunScreen(DemoTask *w) {
    u16 pressed = w->pressed;
    u16 held = w->held;

    switch (w->sub) {
    default:
        return;
    case 0:
        /* Sub 0: set the work up. */
        gDemoWork = (DemoScreenWork *)w->demo;
        gUnsavedChanges[0] = 0;
        memset(gDemoWork, 0, sizeof(OptionWork));
        Title_SaveDemoOptions();
        OPT->unk18 = w->tex[0];
        OPT->unk1C = w->tex[1];
        OPT->unk20 = w->tex[3];
        if (disabled_feature_query_zero(0x52) != 0) {
            OPT->itemCount = 6;
        } else if (gHardDiskState[0] >= 2) {
            OPT->itemCount = 7;
            OPT->extended = 1;
        } else {
            OPT->itemCount = 6;
            OPT->extended = 0;
        }
        w->sub++;
        break;
    case 1:
        /* Sub 1: run the options. While the options' movie plays, restart it every 108,000 frames (an hour). */
        step_options_menu(w, pressed, held);
        if (disabled_feature_query_zero(0x52) == 0) {
            if (OPT->unk15C != 0) {
                OPT->unk17C++;
                switch (OPT->unk180) {
                case 0:
                    if (OPT->unk17C >= 108000) {
                        Movie_Destroy();
                        OPT->unk180 = 1;
                    }
                    break;
                case 1:
                    if (OPT->unk17C >= 108010) {
                        Movie_StartOptionsLoop();
                        OPT->unk17C = 0;
                        OPT->unk180 = 0;
                    }
                    break;
                }
            } else {
                OPT->unk17C = 0;
                OPT->unk180 = 0;
            }
        }
        break;
    case 2:
        /* Sub 2: leaving: save to the card if anything changed, else straight back to the main menu. */
        if (gUnsavedChanges[0] != 0) {
            w->sub++;
            Card_SetUpScreen(1, 1);
        } else {
            DemoWork_Release();
            return_to_main_menu(w);
        }
        break;
    case 3:
        /* Sub 3: wait for the save to finish, then back to the main menu. */
        if (SaveScreen_Run() == 0) {
            DemoWork_Release();
            return_to_main_menu(w);
        }
        break;
    }
}
MenuText gOptionsFrame[6] = {
    { 2, 0, 0, 0, 32, 640, 384 },
    { 3, 0, 0, 0, 32, 144, 56 },
    { 4, 0, 0, 144, 32, 48, 56 },
    { 5, 0, 0, 192, 32, 256, 56 },
    { 4, 0, 1, 448, 32, 48, 56 },
    { 3, 0, 0, 496, 32, 144, 56 },
};
MenuText gOptionsLineBox[] = {
    { 0, 1, 0, 496, 32, 144, 56 },
};
s16 gOptionsLineBoxes[6][4] = {
    { 192, 136, 256, 32 },
    { 208, 176, 224, 32 },
    { 192, 216, 256, 32 },
    { 208, 256, 224, 32 },
    { 240, 296, 160, 32 },
    { 240, 336, 160, 32 },
};
s16 gOptionsLineBoxesHdd[8][4] = {
    { 192, 116, 256, 32 },
    { 208, 156, 224, 32 },
    { 192, 196, 256, 32 },
    { 208, 236, 224, 32 },
    { 240, 276, 160, 32 },
    { 214, 316, 208, 32 },
    { 240, 356, 160, 32 },
    { 0, 0, 0, 0 },
};
extern char *gOptionsLinesHdd[];
char *gOptionsLines[8] = {
    "OPTIONS", "CONTROLLER SETTINGS",
    "SOUND SETTINGS", "BRIGHTNESS ADJUST",
    "SCREEN ADJUST", "SAVE/LOAD",
    "EXIT", 0,
};
void step_pad_settings_screen(DemoTask *w, u16 pressed, u16 held);
void step_sound_settings_screen(DemoTask *w, u16 pressed, u16 held);
void step_brightness_screen(DemoTask *w, u16 pressed, u16 held);
void step_position_screen(DemoTask *w, u16 pressed, u16 held);
void step_save_data_screen(DemoTask *w, u16 pressed, u16 held);

extern char *gOptionsLinesHdd[];
void step_pad_settings_screen(DemoTask *w, u16 pressed, u16 held);
void step_sound_settings_screen(DemoTask *w, u16 pressed, u16 held);
void step_brightness_screen(DemoTask *w, u16 pressed, u16 held);
void step_position_screen(DemoTask *w, u16 pressed, u16 held);
void step_save_data_screen(DemoTask *w, u16 pressed, u16 held);

#pragma push
#pragma optimization_level 4
/* The options list, once a frame: CONTROLLER SETTINGS, SOUND SETTINGS, BRIGHTNESS ADJUST, SCREEN ADJUST, SAVE/LOAD,
   (HDD SETTINGS,) EXIT. Up and down move; O opens the line chosen; X jumps to EXIT, and X on EXIT leaves. The first
   time it starts the options' movie and fades in; coming back from a sub-screen it uses the short fade.

   Steps (OPT->step): 0 start; 1 and 2 the fade in; 3 the player chooses; 4 fade out, then leave (EXIT) or step 5; 5 run
   the sub-screen chosen (it sends the step back when it closes).
   Name: worked out from what it does.

   match: optimization level 4, one shared copy of the drawing (goto draw) and the empty last cases follow the
   original.

   Games: File 1 only.
   Versions: Japanese. */
void step_options_menu(DemoTask *w, u16 pressed, u16 held) {
    MenuText label;
    s32 i;
    s16 *box;

    switch (OPT->step) {
    case 0:
        /* Step 0: the first time, start the movie and fade in for 16 frames; back from a sub-screen, the short fade. */
        if (OPT->unk15C == 0) {
            Movie_StartOptionsLoop();
            OPT->unk15C = 1;
            AreaFade_Start(8);
            OPT->timer = 16;
            OPT->step++;
            return;
        } else {
            AreaFade_Start(10);
            OPT->timer = 10;
            OPT->step += 2;
            return;
        }
    case 1:
        /* Step 1: the fade in, then 20 frames more. */
        if (--OPT->timer == 0) {
            OPT->timer = 20;
            OPT->step++;
        }
        AreaFade_Start(8);
        return;
    case 2:
        /* Step 2: wait, drawing the list. */
        if (--OPT->timer == 0) {
            OPT->step++;
        }
        goto draw;
    case 3:
        /* Step 3: the player chooses. */
        /* X: jump to EXIT; X on EXIT fades out and leaves. */
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            if (OPT->cursor != OPT->itemCount - 1) {
                OPT->cursor = OPT->itemCount - 1;
            } else {
                OPT->timer = 20;
                AreaFade_Start(7);
                OPT->step++;
                OPT->unk2 = 0;
                goto draw;
            }
        }
        /* O: open the line chosen. */
        if (pressed & PAD_OK) {
            request_bank_twelve_sound_by_event(4);
            OPT->timer = 10;
            AreaFade_Start(9);
            OPT->step++;
            OPT->unk2 = 0;
        } else {
            s32 keys = pressed | held;
            if ((keys & 1) && OPT->cursor != 0) {
                request_bank_twelve_sound_by_event(2);
                OPT->cursor--;
            } else if ((keys & 2) && OPT->cursor != OPT->itemCount - 1) {
                request_bank_twelve_sound_by_event(2);
                OPT->cursor++;
            }
        }
    /* Draw the list: the frame, each line's box (the chosen one lit), and the words. */
    draw:
        MenuText_DrawList(gOptionsFrame, 6, -1);
        label = *(MenuText *)gOptionsLineBox;
        box = OPT->extended == 0 ? gOptionsLineBoxes[0] : gOptionsLineBoxesHdd[0];
        for (i = 0; i < OPT->itemCount; i++) {
            label.x = box[0];
            label.y = box[1];
            label.w = box[2];
            label.h = box[3];
            box += 4;
            if (i == OPT->cursor && OPT->step != 0) {
                MenuText_DrawList(&label, 1, gMenuBoxLitColour);
            } else {
                MenuText_DrawList(&label, 1, gMenuBoxColour);
            }
        }
        set_active_font_draw_order(-2);
        set_font_square_size(0x18);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        if (OPT->extended == 0) {
            for (i = 0; i < OPT->itemCount + 1; i++) {
                set_active_font_cursor_xy(gOptionsTextPlaces[i][0], gOptionsTextPlaces[i][1]);
                draw_text_at_cursor(gOptionsLines[i]);
            }
            return;
        } else {
            for (i = 0; i < OPT->itemCount + 1; i++) {
                set_active_font_cursor_xy(gOptionsTextPlacesHdd[i][0], gOptionsTextPlacesHdd[i][1]);
                draw_text_at_cursor(gOptionsLinesHdd[i]);
            }
            return;
        }
    case 4:
        /* Step 4: after the fade, close the movie and leave (EXIT), or open the sub-screen. */
        if (--OPT->timer == 0) {
            if (OPT->cursor == OPT->itemCount - 1) {
                Movie_StopAndDestroy();
                OPT->unk15C = 0;
                Frame_RunSystemFrames(3);
                Fade_ResetAll();
                w->sub++;
                return;
            } else {
                OPT->step++;
                return;
            }
        }
        goto draw;
    case 5:
        /* Step 5: run the chosen sub-screen. */
        if (OPT->extended == 0) {
            switch (OPT->cursor) {
            case 0:
                step_pad_settings_screen(w, pressed, held);
                break;
            case 1:
                step_sound_settings_screen(w, pressed, held);
                break;
            case 2:
                step_brightness_screen(w, pressed, held);
                break;
            case 3:
                step_position_screen(w, pressed, held);
                break;
            case 4:
                step_save_data_screen(w, pressed, held);
                break;
            case 5:
                break;
            }
        } else {
            switch (OPT->cursor) {
            case 0:
                step_pad_settings_screen(w, pressed, held);
                break;
            case 1:
                step_sound_settings_screen(w, pressed, held);
                break;
            case 2:
                step_brightness_screen(w, pressed, held);
                break;
            case 3:
                step_position_screen(w, pressed, held);
                break;
            case 4:
                step_save_data_screen(w, pressed, held);
                break;
            case 5:
                step_disc_source_screen(w, pressed);
                break;
            case 6:
                break;
            }
        }
        break;
    }
}
#pragma pop
#undef OPT


MenuText gPadScreenBoxes[52] = {
    { 2, 0, 0, 0, 32, 640, 384 },
    { 3, 0, 0, 0, 32, 144, 56 },
    { 4, 0, 0, 144, 32, 48, 56 },
    { 5, 0, 0, 192, 32, 256, 56 },
    { 4, 0, 1, 448, 32, 48, 56 },
    { 3, 0, 0, 496, 32, 144, 56 },
    { 0, 1, 0, 0, 88, 640, 208 },
    { 0, 1, 0, 248, 330, 144, 32 },
    { 0, 1, 0, 192, 362, 256, 32 },
    { 37, 0, 0, 112, 416, 16, 16 },
    { 53, 0, 0, 272, 416, 40, 16 },
    { 20, 0, 0, 248, 338, 16, 16 },
    { 21, 0, 0, 376, 338, 16, 16 },
    { 20, 0, 0, 376, 370, 16, 16 },
    { 21, 0, 0, 432, 370, 16, 16 },
    { 1, 0, 0, 232, 124, 176, 128 },
    { 55, 0, 0, 176, 120, 296, 296 },
    { 0, 1, 0, 157, 92, 148, 24 },
    { 0, 1, 0, 21, 132, 148, 24 },
    { 0, 1, 0, 67, 196, 112, 24 },
    { 0, 1, 0, 93, 260, 148, 24 },
    { 0, 1, 0, 165, 292, 148, 24 },
    { 0, 1, 0, 333, 92, 148, 24 },
    { 0, 1, 0, 477, 132, 148, 24 },
    { 0, 1, 0, 461, 164, 112, 24 },
    { 0, 1, 0, 397, 196, 112, 24 },
    { 0, 1, 0, 521, 196, 112, 24 },
    { 0, 1, 0, 461, 228, 112, 24 },
    { 0, 1, 0, 397, 260, 148, 24 },
    { 0, 1, 0, 325, 292, 148, 24 },
    { 6, 0, 0, 152, 88, 160, 40 },
    { 6, 0, 0, 16, 128, 160, 40 },
    { 14, 0, 0, 64, 192, 120, 32 },
    { 6, 0, 0, 88, 256, 160, 40 },
    { 6, 0, 0, 160, 288, 160, 40 },
    { 6, 0, 1, 328, 88, 160, 40 },
    { 6, 0, 1, 472, 128, 160, 40 },
    { 14, 0, 0, 456, 160, 120, 32 },
    { 14, 0, 0, 392, 192, 120, 32 },
    { 14, 0, 0, 516, 192, 120, 32 },
    { 14, 0, 0, 456, 224, 120, 32 },
    { 6, 0, 1, 392, 256, 160, 40 },
    { 6, 0, 1, 320, 288, 160, 40 },
    { 7, 0, 0, 28, 156, 20, 16 },
    { 8, 0, 0, 100, 284, 20, 16 },
    { 9, 0, 0, 600, 156, 20, 16 },
    { 10, 0, 0, 520, 284, 20, 16 },
    { 11, 0, 0, 166, 316, 60, 16 },
    { 12, 0, 0, 424, 316, 50, 16 },
    { 51, 0, 0, 164, 116, 20, 16 },
    { 52, 0, 0, 456, 116, 20, 16 },
    { 0, 0, 0, 0, 0, 0, 0 },
};
TextSpan gPadScreenTextPlaces[21] = {
    { 157, 92, 148 },
    { 21, 132, 148 },
    { 67, 196, 112 },
    { 93, 260, 148 },
    { 165, 292, 148 },
    { 333, 92, 148 },
    { 477, 132, 148 },
    { 461, 164, 112 },
    { 397, 196, 112 },
    { 521, 196, 112 },
    { 461, 228, 112 },
    { 397, 260, 148 },
    { 325, 292, 148 },
    { 208, 50, 146 },
    { 272, 336, 146 },
    { 352, 336, 146 },
    { 208, 368, 146 },
    { 396, 368, 146 },
    { 392, 368, 146 },
    { 130, 414, 146 },
    { 320, 414, 146 },
};
extern char *gPadScreenLines[];          /* the lines */
extern char **gPadLayoutButtonLines[];         /* each layout's three button lines */

/* The CONTROLLER SETTINGS screen, once a frame: up and down pick a line; on line 0 left and right pick one of the six
   button layouts (A to F, the picture shows which button does what), on line 1 they turn vibration on and off (turning
   it on shakes the pad once). SELECT (0x4000) puts back the defaults (layout A, vibration on). X leaves; on leaving, a
   change is kept in the options and marked to be saved.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void step_pad_settings_screen(DemoTask *w, u16 pressed, u16 held) {
    char **line;
    s32 off;
    s32 x;
    s32 y;
    s32 width;
    char *s;
    s32 i;
    MenuText *t;
    s32 k;
    u8 *step = &SUB->step;

    switch (*step) {
    case 0:
        /* Step 0: a short fade in. */
        SUB->timer = 10;
        AreaFade_Start(10);
        SUB->step++;
        break;
    case 1:
        /* Step 1: wait 10 frames. */
        if (--SUB->timer == 0) {
            SUB->step++;
        }
        break;
    case 2:
        /* Step 2: read the buttons. */
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            SUB->step++;
        } else if (pressed & 0x4000) {
            request_bank_twelve_sound_by_event(4);
            SUB->padType = 0;
            SUB->vibration = 1;
        } else {
            s32 pad = held | pressed;
            s32 v = Title_MoveListCursor(pad, SUB->line, 2, 1);

            if (v != SUB->line) {
                SUB->line = v;
            } else {
                switch (SUB->line) {
                case 0:
                    v = Title_MoveListCursorWrap(pad, SUB->padType, 6, 1);
                    if (v != SUB->padType) {
                        SUB->padType = v;
                    }
                    break;
                case 1:
                    v = Demo_MoveListCursor(pad, SUB->vibration, 2, 1);
                    if (v != SUB->vibration) {
                        SUB->vibration = v;
                        if (SUB->vibration == 1) {
                            start_vibration_pattern_ungated(0, 2);
                        }
                    }
                    break;
                }
            }
        }
        break;
    case 3:
        /* Step 3: a short fade out. */
        SUB->timer = 10;
        AreaFade_Start(9);
        SUB->step++;
        break;
    case 4:
        /* Step 4: after 10 frames, keep any change (and mark it to save) and go back to the list. */
        if (--SUB->timer == 0) {
            u8 x;
            SettingsScreenWork *cur;

            cur = SUB;
            x = cur->padType;

            if (gOptions.buttonType != x || gOptions.vibration != cur->vibration) {
                gOptions.buttonType = x;
                gOptions.vibration = cur->vibration;
                Title_ApplyDemoOptions();
                gUnsavedChanges[0] = 1;
                Menu_ClearSubScreen();
            } else {
                Menu_ClearSubScreen();
            }
        }
        return;
    }
    /* Draw the screen: the pictures (the vibration picture by its setting), the two line boxes (the chosen one lit),
       and the button labels in the layout's colour. */
    for (k = 0, t = gPadScreenBoxes; k < 52; k++, t++) {
        if (k == 0x2C || k == 0x2E || (k == 0xD && SUB->vibration == 0) || (k == 0xE && SUB->vibration == 1)) {
            continue;
        }
        if (t->kind == 0) {
            MenuText_DrawList(t, 1, -1);
        } else if (k >= 7 && k < 9) {
            if (k - 7 == SUB->line) {
                MenuText_DrawList(t, 1, gMenuBoxLitColour);
            } else {
                MenuText_DrawList(t, 1, gMenuBoxColour);
            }
        } else if (k >= 0x11 && k < 0x1E) {
            MenuText_DrawList(t, 1, gPadLayoutColours[SUB->padType]);
        } else {
            MenuText_DrawList(t, 1, gMenuBoxColour);
        }
    }
    set_active_font_draw_order(-2);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    /* The words: the fixed labels, then the three button names of the chosen layout, then the rest; the layout's letter
       (A to F) and the vibration word in big letters. */
    for (i = 0; i < 8; i++) {
        s = gPadScreenLines[i];
        x = gPadScreenTextPlaces[i].x;
        y = gPadScreenTextPlaces[i].y;
        width = gPadScreenTextPlaces[i].w;
        off = (width - strlen(s) * 10) / 2;
        set_active_font_cursor_xy(x + off, y + 2);
        draw_text_at_cursor(s);
    }
    {
        char **buttons = gPadLayoutButtonLines[SUB->padType];

        for (; i < 11; i++) {
            x = gPadScreenTextPlaces[i].x;
            y = gPadScreenTextPlaces[i].y;
            width = gPadScreenTextPlaces[i].w;
            line = &buttons[i] - 8;   /* entry i - 8; Code note: written so, as in the original */
            off = (width - strlen(*line) * 10) / 2;
            set_active_font_cursor_xy(x + off, y + 2);
            draw_text_at_cursor(*line);
        }
    }
    for (; i < 13; i++) {
        s = gPadScreenLines[i - 3];
        x = gPadScreenTextPlaces[i].x;
        y = gPadScreenTextPlaces[i].y;
        width = gPadScreenTextPlaces[i].w;
        off = (width - strlen(s) * 10) / 2;
        set_active_font_cursor_xy(x + off, y + 2);
        draw_text_at_cursor(s);
    }
    set_font_square_size(0x18);
    for (; i < 21; i++) {
        char letter[8];

        s = gPadScreenLines[i - 3];
        if (i == 0x11 && SUB->vibration == 0) {
            continue;
        }
        if (i == 0x12 && SUB->vibration == 1) {
            continue;
        }
        set_active_font_cursor_xy(gPadScreenTextPlaces[i].x, gPadScreenTextPlaces[i].y);
        if (i == 0xF) {
            letter[0] = (s8)SUB->padType + 'A';
            letter[1] = '\0';
            draw_text_at_cursor(letter);
        } else {
            draw_text_at_cursor(s);
        }
    }
}

/* A box as three pairs of halfwords (position, size, colour), copied to move it. */
typedef struct {
    struct {
        s16 a, b;
    } p[3];
} BoxPairs;

MenuText gSoundBoxes[22] = {
    { 2, 0, 0, 0, 32, 640, 384 },
    { 3, 0, 0, 0, 32, 144, 56 },
    { 4, 0, 0, 144, 32, 48, 56 },
    { 5, 0, 0, 192, 32, 256, 56 },
    { 4, 0, 1, 448, 32, 48, 56 },
    { 3, 0, 0, 496, 32, 144, 56 },
    { 0, 1, 0, 0, 88, 640, 208 },
    { 0, 1, 0, 344, 128, 104, 32 },
    { 0, 1, 0, 184, 128, 104, 32 },
    { 0, 1, 0, 144, 176, 168, 32 },
    { 0, 1, 0, 144, 224, 168, 32 },
    { 20, 0, 0, 328, 136, 16, 16 },
    { 21, 0, 0, 448, 136, 16, 16 },
    { 13, 0, 0, 368, 200, 8, 8 },
    { 13, 0, 0, 384, 196, 8, 12 },
    { 13, 0, 0, 400, 192, 8, 16 },
    { 13, 0, 0, 416, 188, 8, 20 },
    { 13, 0, 0, 432, 184, 8, 24 },
    { 13, 0, 0, 448, 180, 8, 28 },
    { 13, 0, 0, 464, 176, 8, 32 },
    { 37, 0, 0, 112, 418, 16, 16 },
    { 53, 0, 0, 272, 418, 40, 16 },
};
MenuPos gSoundTextPlaces[12] = {
    { 242, 50 },
    { 206, 132 },
    { 360, 132 },
    { 348, 132 },
    { 168, 180 },
    { 168, 228 },
    { 320, 184 },
    { 480, 184 },
    { 320, 232 },
    { 480, 232 },
    { 130, 414 },
    { 320, 414 },
};
extern char *gSoundLines[];          /* the lines */

void stop_three_stream_channels(void);

/* The SOUND SETTINGS screen, once a frame, with the select music playing: up and down pick a line; left and right
   change it at once so the player hears it: line 0 stereo or mono, line 1 the music volume, line 2 the sound effects
   volume (0 to 7 each). SELECT (0x4000) puts back the defaults (stereo, both volumes 7). X leaves; on leaving, a change
   is kept in the options and marked to be saved.
   Name: worked out from what it does.

   Code note: the order of the locals follows the original.

   Games: File 1 only.
   Versions: Japanese. */
void step_sound_settings_screen(DemoTask *w, u16 pressed, u16 held) {
    MenuText *t;
    s16 *boxY;              /* the copied box's y, moved down for the second bar */
    s32 i;
    BoxPairs box;
    u8 *step = &SUB->step;

    switch (*step) {
    case 0:
        /* Step 0: fade in and start the music (music file 60, 0x3C) so the volume can be heard. */
        SUB->timer = 0x14;
        AreaFade_Start(8);
        request_stream_or_prior_transition(0, 0x3C, 0);
        SUB->step++;
        break;
    case 1:
        /* Step 1: wait 20 frames. */
        if (--SUB->timer == 0) {
            SUB->step++;
        }
        break;
    case 2:
        /* Step 2 runs on into step 3 at once. */
        (*step)++;
        /* falls through */
    case 3:
        /* Step 3: read the buttons. */
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            stop_three_stream_channels();
            SUB->step++;
        } else if (pressed & 0x4000) {
            request_bank_twelve_sound_by_event(4);
            SUB->sound = 0;
            SUB->seVol = 7;
            SUB->bgmVol = 7;
            apply_stereo_mono_option(SUB->sound);
            apply_bgm_volume(SUB->bgmVol);
            apply_se_volume(SUB->seVol);
        } else {
            s32 pad = held | pressed;
            s32 v = Title_MoveListCursor(pad, SUB->line, 3, 1);

            if (v != SUB->line) {
                SUB->line = v;
            } else {
                switch (SUB->line) {
                case 0:
                    v = Title_MoveListCursorWrap(pad, SUB->sound, 2, 1);
                    if (v != SUB->sound) {
                        SUB->sound = v;
                        apply_stereo_mono_option(SUB->sound);
                    }
                    break;
                case 1:
                    v = Demo_MoveListCursor(pad, SUB->bgmVol, 8, 1);
                    if (SUB->bgmVol != v) {
                        SUB->bgmVol = v;
                        apply_bgm_volume(SUB->bgmVol);
                    }
                    break;
                case 2:
                    v = Demo_MoveListCursor(pad, SUB->seVol, 8, 1);
                    if (SUB->seVol != v) {
                        SUB->seVol = v;
                        apply_se_volume(SUB->seVol);
                    }
                    break;
                case 3:
                    break;
                }
            }
        }
        break;
    case 4:
        /* Step 4: a short fade out. */
        SUB->timer = 10;
        AreaFade_Start(9);
        SUB->step++;
        break;
    case 5:
        /* Step 5: after 10 frames, stop the music, keep any change (and mark it to save), back to the list. */
        if (--SUB->timer == 0) {
            u8 x;
            SettingsScreenWork *cur;

            stop_three_stream_channels();
            cur = SUB;
            x = cur->sound;
            if (gOptions.sound != x || gOptions.seVol != cur->seVol || gOptions.bgmVol != cur->bgmVol) {
                gOptions.sound = x;
                gOptions.seVol = SUB->seVol;
                gOptions.bgmVol = SUB->bgmVol;
                Title_ApplyDemoOptions();
                gUnsavedChanges[0] = 1;
                Menu_ClearSubScreen();
                return;
            }
            Menu_ClearSubScreen();
            return;
        }
        break;
    }
    /* Draw the screen: its pictures, the three line boxes (the chosen one lit). */
    for (i = 0, t = gSoundBoxes; i < 13; i++, t++) {
        if (t->kind == 0) {
            MenuText_DrawList(t, 1, -1);
        } else if (i >= 8 && i < 11) {
            if (i - 8 == SUB->line) {
                MenuText_DrawList(t, 1, gMenuBoxLitColour);
            } else {
                MenuText_DrawList(t, 1, gMenuBoxColour);
            }
        } else {
            MenuText_DrawList(t, 1, gMenuBoxColour);
        }
    }
    /* The two volume bars: seven steps each, lit up to the volume; the second bar is the same boxes moved 0x30 down. */
    for (boxY = &box.p[1].b; i < 20; i++, t++) {
        box = *(BoxPairs *)t;
        if (i - 13 < SUB->bgmVol) {
            MenuText_DrawList((MenuText *)&box, 1, -1);
        } else {
            MenuText_DrawList((MenuText *)&box, 1, 0xFF404040);
        }
        *boxY += 0x30;
        MenuText_DrawList((MenuText *)&box, 1, 0xFF404040);
        if (i - 13 < SUB->seVol) {
            MenuText_DrawList((MenuText *)&box, 1, -1);
        } else {
            MenuText_DrawList((MenuText *)&box, 1, 0xFF404040);
        }
    }
    for (; i < 22; i++, t++) {
        box = *(BoxPairs *)t;
        MenuText_DrawList((MenuText *)&box, 1, -1);
    }
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    /* The words, with STEREO or MONO by the setting. */
    for (i = 0; i < 12; i++) {
        if (i == 2 && SUB->sound != 0) {
            continue;
        }
        if (i == 3 && SUB->sound == 0) {
            continue;
        }
        set_active_font_cursor_xy(gSoundTextPlaces[i].x, gSoundTextPlaces[i].y);
        draw_text_at_cursor(gSoundLines[i]);
    }
}

void step_brightness_screen(DemoTask *w, u16 pressed, u16 held);

MenuText gBrightnessBoxes[20] = {
    { 3, 0, 0, 0, 32, 144, 56 },
    { 4, 0, 0, 144, 32, 48, 56 },
    { 5, 0, 0, 192, 32, 256, 56 },
    { 4, 0, 1, 448, 32, 48, 56 },
    { 3, 0, 0, 496, 32, 144, 56 },
    { 23, 0, 0, 122, 240, 16, 16 },
    { 23, 0, 1, 504, 240, 16, 16 },
    { 25, 0, 0, 122, 288, 16, 16 },
    { 25, 0, 1, 504, 288, 16, 16 },
    { 24, 0, 0, 136, 240, 368, 16 },
    { 27, 0, 0, 122, 256, 16, 32 },
    { 28, 0, 0, 504, 256, 16, 32 },
    { 26, 0, 0, 136, 288, 368, 16 },
    { 29, 0, 0, 136, 256, 368, 32 },
    { 17, 0, 0, 128, 352, 128, 16 },
    { 17, 0, 0, 256, 352, 128, 16 },
    { 17, 0, 0, 384, 352, 128, 16 },
    { 18, 0, 0, 310, 320, 24, 24 },
    { 37, 0, 0, 112, 418, 16, 16 },
    { 53, 0, 0, 272, 418, 40, 16 },
};       /* the brightness screen's boxes */

extern MenuPos gBrightnessTextPlaces[];        /* each line's place */
extern char *gBrightnessLines[];          /* the lines */
extern f32 gBrightnessMarkerStep;              /* how far the marker moves per step */
extern char kBrightnessZeroFormat[], kBrightnessPlusFormat[], kBrightnessMinusFormat[];


/* How far the brightness marker moves for v steps of brightness (gBrightnessMarkerStep dots a step).
   Called every frame of the BRIGHTNESS ADJUST screen.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline s32 MarkerTravel(s32 v) {
    return gBrightnessMarkerStep * v;
}

/* The BRIGHTNESS ADJUST screen, once a frame: left and right make the picture darker or brighter, and the new
   brightness shows at once on a grid of colours. Brightness runs from 56 (0x38, darkest) to 164 (0xA4, brightest), with
   128 (0x80) the normal middle; below the middle a press moves 2, above it 1. SELECT (0x4000) puts back the middle. X
   leaves; on leaving, a change is kept and marked to be saved.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void step_brightness_screen(DemoTask *w, u16 pressed, u16 held) {
    s32 i;
    BoxPairs box;
    s32 v;
    MenuText *t;
    char buf[16];
    s32 old;
    s32 pad;
    u8 *step = &SUB->step;

    switch (*step) {
    case 0:
        /* Step 0: stop the options' movie; a short fade in. */
        Movie_StopAndDestroy();
        SUB->unk15C = 0;
        SUB->timer = 10;
        AreaFade_Start(10);
        SUB->step++;
        break;
    case 1:
        /* Step 1: wait 10 frames. */
        if (--SUB->timer == 0) {
            SUB->step++;
        }
        break;
    case 2:
        /* Step 2: keep the brightness as it was, to put back if nothing changes. */
        SUB->unk15 = 0;
        SUB->savedBrightness = gOptions.brightness;
        SUB->step++;
        break;
    case 3:
        /* Step 3: read the buttons. */
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            SUB->step++;
        } else if (pressed & 0x4000) {
            request_bank_twelve_sound_by_event(4);
            SUB->brightness = 0x80;
        } else {
            pad = held | pressed;
            /* Left: darker (2 at or below the middle, 1 above it), not past 0x38. */
            if (pad & 4) {
                u8 *level = &SUB->brightness;

                old = *level - 0x80;
                if (old == 0) {
                    *level -= 2;
                } else if (old > 0) {
                    if (*level - 1 > 0x38) {
                        (*level)--;
                    }
                } else {
                    if (*level - 2 > 0x38) {
                        *level -= 2;
                    }
                }
                if (old != SUB->brightness - 0x80) {
                    request_bank_twelve_sound_by_event(2);
                }
            } else if (pad & 8) {
                /* Right: brighter (1 at or above the middle, 2 below it), not past 0xA4. */
                u8 *level = &SUB->brightness;

                old = *level - 0x80;
                if (old == 0) {
                    (*level)++;
                } else if (old > 0) {
                    if (*level + 1 < 0xA4) {
                        (*level)++;
                    }
                } else {
                    if (*level + 2 < 0xA4) {
                        *level += 2;
                    }
                }
                if (old != SUB->brightness - 0x80) {
                    request_bank_twelve_sound_by_event(2);
                }
            }
        }
        break;
    case 4:
        /* Step 4: a short fade out. */
        SUB->timer = 10;
        AreaFade_Start(9);
        SUB->step++;
        break;
    case 5:
        /* Step 5: after 10 frames, keep the change (and mark it to save) or put the old value back. */
        if (--SUB->timer == 0) {
            SettingsScreenWork *cur = SUB;

            if (cur->savedBrightness != gOptions.brightness) {
                gOptions.brightness = cur->brightness;
                Title_ApplyDemoOptions();
                gUnsavedChanges[0] = 1;
                Menu_ClearSubScreen();
                return;
            }
            gOptions.brightness = cur->savedBrightness;
            Menu_ClearSubScreen();
            return;
        }
        break;
    }
    /* Use the brightness being set, so the player sees it now. */
    gOptions.brightness = SUB->brightness;
#ifdef VERSION_F1_US
    Title_DrawColourGrid();    /* the US discs do this before the sprites, and write two more texts below */
#endif
    for (t = gBrightnessBoxes, i = 0; i < 17; i++, t++) {
        if (t->kind == 0) {
            MenuText_DrawList(t, 1, -1);
        } else if (i == 5) {
            MenuText_DrawList(t, 1, gMenuBoxLitColour);
        } else {
            MenuText_DrawList(t, 1, gMenuBoxColour);
        }
    }
    /* The marker on the slider: right of the middle by the steps up, left by the steps down. */
    box = *(BoxPairs *)t;
    t++;
    v = SUB->brightness - 0x80;
    if (v != 0) {
        if (v > 0) {
            s32 d = MarkerTravel(v);

            box.p[1].a += d;
        } else {
            s32 d = MarkerTravel(-v / 2);

            box.p[1].a -= d;
        }
    }
    MenuText_DrawList((MenuText *)&box, 1, -1);
    for (i = 0; i < 2; i++, t++) {
        MenuText_DrawList(t, 1, -1);
    }
#ifndef VERSION_F1_US
    /* The colour grid, the words and the value (0, +n or -n). */
    Title_DrawColourGrid();
#endif
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    for (i = 0; i < JP_US(5, 7); i++) {
        set_active_font_cursor_xy(gBrightnessTextPlaces[i].x, gBrightnessTextPlaces[i].y);
        draw_text_at_cursor(gBrightnessLines[i]);
    }
    if (v == 0) {
        sprintf(buf, kBrightnessZeroFormat, v);
    } else if (v > 0) {
        sprintf(buf, kBrightnessPlusFormat, v);
    } else {
        sprintf(buf, kBrightnessMinusFormat, v / 2);
    }
    set_active_font_cursor_xy(0x20C, 0x158);
    draw_text_at_cursor(buf);
    Brightness_DrawTint();
}

MenuText gPositionBoxes[22] = {
    { 2, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 64, 32, 512, 384 },
    { 3, 0, 0, 0, 32, 144, 56 },
    { 4, 0, 0, 144, 32, 48, 56 },
    { 5, 0, 0, 192, 32, 256, 56 },
    { 4, 0, 1, 448, 32, 48, 56 },
    { 3, 0, 0, 496, 32, 144, 56 },
    { 23, 0, 0, 256, 192, 16, 16 },
    { 23, 0, 1, 368, 192, 16, 16 },
    { 25, 0, 0, 256, 304, 16, 16 },
    { 25, 0, 1, 368, 304, 16, 16 },
    { 24, 0, 0, 272, 192, 96, 16 },
    { 27, 0, 0, 256, 208, 16, 96 },
    { 28, 0, 0, 368, 208, 16, 96 },
    { 26, 0, 0, 272, 304, 96, 16 },
    { 29, 0, 0, 272, 208, 96, 96 },
    { 19, 0, 0, 312, 200, 16, 16 },
    { 20, 0, 0, 264, 248, 16, 16 },
    { 21, 0, 0, 360, 248, 16, 16 },
    { 22, 0, 0, 312, 296, 16, 16 },
    { 37, 0, 0, 112, 418, 16, 16 },
    { 53, 0, 0, 272, 418, 40, 16 },
};       /* the screen position screen's boxes */
/* Locations of the three screen adjustment labels. */
MenuPos gPositionTextPlaces[] = { { 242, 50 }, { 130, 414 }, { 320, 414 } };
/* the sideways offset: zero, positive, negative */
extern char kScreenXZeroText[], kScreenXPlusFormat[], kScreenXMinusFormat[];
extern char kScreenYZeroText[], kScreenYPlusFormat[], kScreenYMinusFormat[];   /* the same, up and down */

/* The SCREEN ADJUST screen, once a frame: holding a direction moves the whole picture, 1 dot sideways or 2 lines up and
   down a frame, at most 10 each way; the picture moves at once. SELECT (0x4000) centres it. X leaves; on leaving, a
   change is kept and marked to be saved.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void step_position_screen(DemoTask *w, u16 pressed, u16 held) {
    s32 i;
    MenuText *t;
    char buf[16];
    s32 v;

    switch (SUB->step) {
    case 0:
        /* Step 0: stop the options' movie; a short fade in. */
        Movie_StopAndDestroy();
        SUB->unk15C = 0;
        SUB->timer = 10;
        AreaFade_Start(10);
        SUB->step++;
        break;
    case 1:
        /* Step 1: wait 10 frames. */
        if (--SUB->timer == 0) {
            SUB->step++;
        }
        break;
    case 2:
        /* Step 2: read the buttons and move the picture (set_screen_adjust). */
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            SUB->step++;
        } else {
            if (pressed & 0x4000) {
                request_bank_twelve_sound_by_event(4);
                SUB->adjustX = 0;
                SUB->adjustY = 0;
            }
            if (held & 8) {
                if (SUB->adjustX < 10) {
                    SUB->adjustX++;
                    request_bank_twelve_sound_by_event(2);
                }
            }
            if (held & 4) {
                if (SUB->adjustX > -10) {
                    SUB->adjustX--;
                    request_bank_twelve_sound_by_event(2);
                }
            }
            if (held & 2) {
                if (SUB->adjustY < 10) {
                    SUB->adjustY += 2;
                    request_bank_twelve_sound_by_event(2);
                }
            }
            if (held & 1) {
                if (SUB->adjustY > -10) {
                    SUB->adjustY -= 2;
                    request_bank_twelve_sound_by_event(2);
                }
            }
            set_screen_adjust(SUB->adjustX, SUB->adjustY);
        }
        break;
    case 3:
        /* Step 3: a short fade out. */
        SUB->timer = 10;
        AreaFade_Start(9);
        SUB->step++;
        break;
    case 4:
        /* Step 4: after 10 frames, keep any change (and mark it to save), back to the list. */
        if (--SUB->timer == 0) {
            s8 x;
            SettingsScreenWork *cur = SUB;

            x = cur->adjustX;
            if (x != gOptions.adjustX || cur->adjustY != gOptions.adjustY) {
                gOptions.adjustX = x;
                gOptions.adjustY = cur->adjustY;
                Title_ApplyDemoOptions();
                gUnsavedChanges[0] = 1;
                Menu_ClearSubScreen();
                return;
            }
            Menu_ClearSubScreen();
            return;
        }
        break;
    }
    /* Draw the screen and the two offsets (0, +n or -n; up and down count in steps of 2). */
    for (i = 0, t = gPositionBoxes; i < 22; i++, t++) {
        if (t->kind == 0) {
            MenuText_DrawList(t, 1, -1);
        } else {
            MenuText_DrawList(t, 1, gMenuBoxColour);
        }
    }
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    for (i = 0; i < 3; i++) {
        set_active_font_cursor_xy(gPositionTextPlaces[i].x, gPositionTextPlaces[i].y);
        draw_text_at_cursor(gPositionLines[i]);
    }
    set_active_font_cursor_xy(0x120, 0xE8);
    v = SUB->adjustX;
    if (v == 0) {
        strcpy(buf, kScreenXZeroText);
    } else if (v > 0) {
        sprintf(buf, kScreenXPlusFormat, v);
    } else {
        sprintf(buf, kScreenXMinusFormat, v);
    }
    draw_text_at_cursor(buf);
    set_active_font_cursor_xy(0x120, 0x108);
    v = SUB->adjustY;
    if (v == 0) {
        strcpy(buf, kScreenYZeroText);
    } else if (v > 0) {
        sprintf(buf, kScreenYPlusFormat, v / 2);
    } else {
        sprintf(buf, kScreenYMinusFormat, v / 2);
    }
    draw_text_at_cursor(buf);
}

MenuText gSaveLoadFrame[6] = {
    { 2, 0, 0, 0, 32, 640, 384 },
    { 3, 0, 0, 0, 32, 144, 56 },
    { 4, 0, 0, 144, 32, 48, 56 },
    { 5, 0, 0, 192, 32, 256, 56 },
    { 4, 0, 1, 448, 32, 48, 56 },
    { 3, 0, 0, 496, 32, 144, 56 },
};       /* the save data screen's boxes, then its three line boxes, */
MenuText gSaveLoadLineBoxes[3] __attribute__((aligned(4))) = {
    { 0, 1, 0, 240, 136, 160, 32 },
    { 0, 1, 0, 240, 200, 160, 32 },
    { 0, 1, 0, 200, 264, 240, 32 },
};
/* The auto save mark, on or off, and the frame. */
MenuText gAutosaveOnMark[1] __attribute__((aligned(4))) = {
    { 20, 0, 0, 360, 272, 16, 16 },
};
MenuText gAutosaveOffMark[1] __attribute__((aligned(4))) = {
    { 21, 0, 0, 424, 272, 16, 16 },
};
MenuText gSaveLoadExitButton[1] __attribute__((aligned(4))) = {
    { 37, 0, 0, 272, 418, 16, 16 },
};
MenuText gCardBusyFrame[16] = {
    { 2, 0, 0, 0, 32, 640, 384 },
    { 3, 0, 0, 0, 32, 144, 56 },
    { 4, 0, 0, 144, 32, 48, 56 },
    { 5, 0, 0, 192, 32, 256, 56 },
    { 4, 0, 1, 448, 32, 48, 56 },
    { 3, 0, 0, 496, 32, 144, 56 },
    { 23, 0, 0, 96, 128, 16, 16 },
    { 23, 0, 1, 528, 128, 16, 16 },
    { 25, 0, 0, 96, 280, 16, 16 },
    { 25, 0, 1, 528, 280, 16, 16 },
    { 24, 0, 0, 112, 128, 416, 16 },
    { 27, 0, 0, 96, 144, 16, 136 },
    { 28, 0, 0, 528, 144, 16, 136 },
    { 26, 0, 0, 112, 280, 416, 16 },
    { 29, 0, 0, 112, 144, 416, 136 },
    { 0, 0, 0, 0, 0, 0, 0 },
};
extern char *gSaveLoadLines[];          /* the lines */

#ifdef VERSION_F1_US
/* The DNAS data loading of src/engine/starting_up/bootinit.c, which the US discs also run after a load here. */
void PatchLoadinDNAS_Init(void);
s32 UpdatePatch_LoadStep(void);            /* runs it one step; not 0 once it is done */
#endif

/* The SAVE/LOAD screen, once a frame: up and down pick SAVE, LOAD or AUTO SAVE. O on SAVE or LOAD runs the memory card
   screen; on AUTO SAVE, right turns auto save on (and saves at once), left turns it off (marked to be saved). X leaves.
   While the card is in use, the screen shows only what is being done.

   Steps (SUB->step): 0 and 1 fade in; 2 the player chooses; 3 save, 4 load, 6 save after auto save was turned on; 5 and
   7 wait for the card, then take the options that were loaded or saved; 8 and 9 fade out and leave.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void step_save_data_screen(DemoTask *w, u16 pressed, u16 held) {
    s32 i;
    MenuText *t;

    switch (SUB->step) {
    case 0:
        /* Step 0: stop the options' movie; a short fade in. */
        Movie_StopAndDestroy();
        SUB->unk15C = 0;
        SUB->timer = 10;
        AreaFade_Start(10);
        SUB->step++;
        break;
    case 1:
        /* Step 1: wait 10 frames. */
        if (--SUB->timer == 0) {
            SUB->step++;
        }
        break;
    case 2:
        /* Step 2: read the buttons. */
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            SUB->step = 8;
        } else if (pressed & PAD_OK) {
            switch (SUB->line) {
            case 0:
                request_bank_twelve_sound_by_event(4);
                SUB->step = 3;
                SUB->unk3 = 0;
                break;
            case 1:
                request_bank_twelve_sound_by_event(4);
                SUB->step = 4;
                SUB->unk3 = 1;
                break;
            case 2:
                break;
            }
        } else if (held & 1) {
            SettingsScreenWork *cur = SUB;

            if (cur->line != 0) {
                cur->line--;
                request_bank_twelve_sound_by_event(2);
            }
        } else if (held & 2) {
            if (SUB->line <= 1) {
                request_bank_twelve_sound_by_event(2);
                SUB->line++;
            }
        } else if (SUB->line == 2) {
            /* On AUTO SAVE: right turns it on and saves now, left turns it off. */
            if (pressed & 8) {
                if (gAutosaveOn[0] == 0) {
                    gAutosaveOn[0] = 1;
                    request_bank_twelve_sound_by_event(2);
                    SUB->step = 6;
                }
            } else if (pressed & 4) {
                if (gAutosaveOn[0] == 1) {
                    gUnsavedChanges[0] = 1;
                    gAutosaveOn[0] = 0;
                    request_bank_twelve_sound_by_event(2);
                }
            }
        }
        break;
    case 3:
        /* Step 3: open the card screen to save. */
        Card_SetUpScreen(1, 1);
        SUB->step = 5;
        break;
    case 4:
        /* Step 4: open the card screen to load. */
        Card_SetUpScreen(1, 2);
        SUB->step = 7;
        break;
    case 5:
        /* Steps 5 and 7: when the card screen is done, keep a fresh copy of the options and choose again. */
        if (SaveScreen_Run() == 0) {
            Title_SaveDemoOptions();
            SUB->step = 2;
        }
        break;
    case 6:
        /* Step 6: auto save was turned on: save now. */
        Card_SetUpScreen(1, 3);
        SUB->step = 5;
        break;
    case 7:
        if (SaveScreen_Run() == 0) {
            Title_SaveDemoOptions();
#ifdef VERSION_F1_US
            /* The US discs load the DNAS data again after a load, before going back to the list. */
            SUB->step = 10;
            PatchLoadinDNAS_Init();
#else
            SUB->step = 2;
#endif
        }
        break;
    case 8:
        /* Steps 8 and 9: a short fade out, then back to the options list. */
        SUB->timer = 10;
        AreaFade_Start(9);
        SUB->step++;
        break;
    case 9:
        if (--SUB->timer == 0) {
            Menu_ClearSubScreen();
            return;
        }
        break;
#ifdef VERSION_F1_US
    case 10:
        if (UpdatePatch_LoadStep() != 0) {
            SUB->step = 2;
        }
        break;
#endif
    }
    /* Drawing: while choosing, the three lines (the chosen one lit) and the auto save mark; while the card is in use, a
       frame with the job's name. */
    switch (SUB->step) {
    case 0:
    case 1:
    case 2:
    case 8:
    case 9:
        MenuText_DrawList(gSaveLoadFrame, 6, -1);
        for (i = 6, t = gSaveLoadLineBoxes; i < 9; i++, t++) {
            if (i - 6 == SUB->line) {
                MenuText_DrawList(t, 1, gMenuBoxLitColour);
            } else {
                MenuText_DrawList(t, 1, gMenuBoxColour);
            }
        }
        if (gAutosaveOn[0] == 1) {
            MenuText_DrawList(gAutosaveOnMark, 1, -1);
        } else {
            MenuText_DrawList(gAutosaveOffMark, 1, -1);
        }
        MenuText_DrawList(gSaveLoadExitButton, 1, -1);
        set_active_font_draw_order(-2);
        set_font_square_size(0x18);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        for (i = 0; i < 7; i++) {
            if (gAutosaveOn[0] == 1) {
                if (i == 4) {
                    continue;
                }
            } else if (i == 5) {
                continue;
            }
            set_active_font_cursor_xy(gSaveLoadTextPlaces[i].x, gSaveLoadTextPlaces[i].y);
            draw_text_at_cursor(gSaveLoadLines[i]);
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
#ifdef VERSION_F1_US
    case 10:
#endif
        MenuText_DrawList(gCardBusyFrame, 0xF, -1);
        set_active_font_draw_order(-2);
        set_font_square_size(0x18);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(gSaveLoadTextPlaces[0].x, gSaveLoadTextPlaces[0].y);
        draw_text_at_cursor(gSaveLoadLines[SUB->line + 1]);
        break;
    }
}

/* Main menu entry 5, the hard disk install screen, once a frame. It sets its work up, fades in, loads the install's
   sounds, runs the install pages (HddInstall_RunPage, in title.c) until they finish (page 100), then fades out, puts
   the title's sounds back and returns to the main menu.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void HddInstall_RunScreen(DemoTask *w) {
    u16 pressed = w->pressed;

    switch (w->sub) {
    case 0:
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
        set_active_font_no_shadow(1);   /* the US and PAL discs draw these pages' text without its shadow */
#endif
        /* Sub 0: set the work up with the title's four pictures; a short fade in. */
        gDemoWork = (DemoScreenWork *)w->demo;
        memset(gDemoWork, 0, 0x188);
        (&gDemoWork->menu)->tex[0] = w->tex[0];
        (&gDemoWork->menu)->tex[1] = w->tex[1];
        (&gDemoWork->menu)->tex[2] = w->tex[2];
        (&gDemoWork->menu)->tex[3] = w->tex[3];
        (&gDemoWork->menu)->unk58 = 0;
        (&gDemoWork->menu)->unk60 = 0;
        AreaFade_Start(10);
        (&gDemoWork->menu)->wait = 10;
        w->sub++;
        break;
    case 1:
        /* Sub 1: after 10 frames, load the install's sounds and clear the pages' notes. */
        if (--(&gDemoWork->menu)->wait == 0) {
            load_download_sound_bank();
            request_bank_twelve_sound_by_event(0);
            gInstallPages = (DemoPages *)gOptionsWorkMemory[0];
            memset(gInstallPages, 0, 0x30);
            w->sub++;
        }
        break;
    case 2:
        /* Sub 2: run the pages until they finish. */
        gInstallPages->pressed = pressed;
        HddInstall_RunPage(gInstallPages, w);
        if (gInstallPages->page == 100) {
            w->sub++;
        }
        break;
    case 3:
        /* Sub 3: a short fade out. */
        AreaFade_Start(9);
        (&gDemoWork->menu)->wait = 10;
        w->sub++;
        break;
    case 4:
        /* Sub 4: after 10 frames, stop the sounds, put the title's sounds back and go back to the main menu. */
        if (--(&gDemoWork->menu)->wait == 0) {
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
            set_active_font_no_shadow(0);
#endif
            flSndAllStop();
            Fade_ResetAll();
            load_start_sound_bank();
            clear_session_byte_3243CD();   /* clears one byte of the session state (its use is not known yet) */
            return_to_main_menu(w);
            DemoWork_Release();
            return;
        }
        break;
    }
    /* Draw: the progress picture while copying (pages 3 to 10), else the plain frame. */
    if (w->sub >= 2) {
        if (gInstallPages->page >= 3 && gInstallPages->page < 11) {
            HddInstall_DrawProgress();
        } else {
            HddInstall_DrawFrame();
        }
    }
}

/* Draws the hard disk install screen's frame (15 pieces up to page 10, then only the top bar's 6) and its heading,
   centred.
   Runs every frame of the hard disk install screen.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void HddInstall_DrawFrame(void) {
    MenuText *t;
    s32 i;
    s32 width;

    t = gInstallFrame;
    if (gInstallPages->page > 10) {
        for (i = 0; i < 6; i++, t++) {
            MenuText_DrawList(t, 1, -1);
        }
    } else {
        for (i = 0; i < 15; i++, t++) {
            MenuText_DrawList(t, 1, -1);
        }
    }
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    width = strlen(gInstallTitle);
    set_active_font_cursor_xy((0x280 - width * 12) / 2, 0x32);
    draw_text_at_cursor(gInstallTitle);
}

MenuText gInstallProgressFrame[16] = {
    { 2, 0, 0, 0, 32, 640, 384 },
    { 3, 0, 0, 0, 32, 144, 56 },
    { 4, 0, 0, 144, 32, 48, 56 },
    { 5, 0, 0, 192, 32, 256, 56 },
    { 4, 0, 1, 448, 32, 48, 56 },
    { 3, 0, 0, 496, 32, 144, 56 },
    { 23, 0, 0, 64, 96, 16, 16 },
    { 23, 0, 1, 560, 96, 16, 16 },
    { 25, 0, 0, 64, 176, 16, 16 },
    { 25, 0, 1, 560, 176, 16, 16 },
    { 24, 0, 0, 80, 96, 480, 16 },
    { 27, 0, 0, 64, 112, 16, 64 },
    { 28, 0, 0, 560, 112, 16, 64 },
    { 26, 0, 0, 80, 176, 480, 16 },
    { 29, 0, 0, 80, 112, 480, 64 },
    { 0, 0, 0, 0, 0, 0, 0 },
};
MenuText gInstallBarPieces[4] = {
    { 30, 0, 0, 64, 200, 16, 16 },
    { 31, 0, 0, 80, 200, 480, 16 },
    { 30, 0, 1, 560, 200, 16, 16 },
    { 32, 0, 0, 68, 204, 0, 8 },
};
char **get_hdd_install_msg_group(s32 a);

/* Draws the hard disk install screen while it copies: the frame, the progress bar (as long as the percentage done), the
   sliding puzzle, its two help lines, and the heading. On the result page (10) only the frame and the heading.
   HddInstall_RunScreen calls it every frame of the install.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void HddInstall_DrawProgress(void) {
    MenuText bar;
    MenuText *t;
    f32 len;
    s32 i;
    s32 width;
    char **msg;

    set_active_font_draw_order(-2);
    set_font_square_size(0x12);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    MenuText_DrawList(gInstallProgressFrame, 0xF, -1);
    if (gInstallPages->page != 10) {
        len = gInstallPages->percent;
        if (len < 0.0f) {
            len = 0.0f;
        }
        for (t = gInstallBarPieces, i = 0; i < 3; i++, t++) {
            MenuText_DrawList(t, 1, -1);
        }
        bar = *t;
        bar.w = gInstallBarDotsPerPercent * len;
        MenuText_DrawList(&bar, 1, -1);
        Puzzle_Draw();
        msg = get_hdd_install_msg_group(9);
        set_active_font_cursor_xy(gInstallHelpPlaces[0].x, gInstallHelpPlaces[0].y);
        draw_text_at_cursor(msg[0]);
        set_active_font_cursor_xy(gInstallHelpPlaces[1].x, gInstallHelpPlaces[1].y);
        draw_text_at_cursor(msg[1]);
    }
    set_font_square_size(0x18);
    width = strlen(gInstallProgressTitle);
    set_active_font_cursor_xy((0x280 - width * 12) / 2, 0x32);
    draw_text_at_cursor(gInstallProgressTitle);
}

/* A count as the records pages show it: at most 9999.
   Called while a records page is written.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline s32 PageCount(s32 n) {
    /* Code note: written as one choice that sets n again, as in the original. */
    n = n > 9999 ? 9999 : n;
    return n;
}

char *gDifficultyInBrackets[4] = {
    "(EASY)", "(NORMAL)",
    "(HARD)", "(VERY HARD)",
};
char kRecBasicTitle[] = "<c1>\201y\212\356\226{\203f\201[\203^(\221\215\215\207)\201z<c0>";
char kRecPlayTimeHeading[] = "<c2>\201\203\203v\203\214\203C\216\236\212\324\201\204<c0>";
char kRecHoursMinutesFormat[] = "%4d\216\236\212\324%2d\225\252";
char kRecResultPointsHeading[] = "<c2>\201\203\203\212\203U\203\213\203g\203|\203C\203\223\203g\201\204<c0>";
char kRecPointsFormat[] = "%7d\203|\203C\203\223\203g";
char kRecCharacterUseHeading[] = "<c2>\201\203\203L\203\203\203\211\203N\203^\201[\216g\227p\227\246\201\204<c0>";
char kRecCharacterUseLine1[] = "KEVIN =%3d\201\223       MARK  =%3d\201\223       JIM   =%3d\201\223";
char kRecCharacterUseLine2[] = "GEORGE=%3d\201\223       DAVID =%3d\201\223       ALYSSA=%3d\201\223";
char kRecCharacterUseLine3[] = "YOKO  =%3d\201\223       CINDY =%3d\201\223       \202\273\202\314\221\274=%3d\201\223";
char kRecDistanceHeading[] = "<c2>\201\203\210\332\223\256\213\227\227\243\201\204<c0>";
char kRecSurvivalHeading[] = "<c2>\201\203\220\266\221\266\227\246\201\204<c0>";
char kRecHealthHeading[] = "<c2>\201\203\214\222\215N\217\363\221\324\201\204<c0>";
char kRecFineFormat[] = "FINE     %3d\201\223";
char kRecCautionFormat[] = "CAUTION  %3d\201\223";
char kRecDangerFormat[] = "DANGER   %3d\201\223";
char kRecPoisonFormat[] = "POISON   %3d\201\223";
char kRecBleedFormat[] = "BLEED    %3d\201\223";
char kRecInfectionHeading[] =
    "<c2>\201\203\203Q\201[\203\200\217I\227\271\216\236\202\314\225\275\213\317\212\264\220\365\227\246\201\204<c0>";
char kRecBattleTitle[] = "<c1>\201y\220\355\223\254\201\225\213\246\227\315\203f\201[\203^(\221\215\215\207)\201z<c0>";
char kRecHealingHeading[] = "<c2>\201\203\211\361\225\234\203A\203C\203e\203\200\216g\227p\211\361\220\224\201\204<c0>";
char kRecWeaponUseHeading[] =
    "<c2>\201\203\225\220\212\355\203J\203e\203S\203\212\201[\226\210\202\314\216g\227p\227\246\201\204<c0>";
char kRecBluntFormat[] = "\221\305\214\202    %3d\201\223";
char kRecFirearmsFormat[] = "\217e\211\316\212\355  %3d\201\223";
char kRecBareHandsFormat[] = "\221f\216\350    %3d\201\223";
char kRecOtherWeaponsFormat[] = "\202\273\202\314\221\274  %3d\201\223";
char kRecHelpedUpHeading[] =
    "<c2>\201\203\225m\216\200\217\363\221\324\202\314\222\207\212\324\202\360\217\225\202\257\213N\202\261\202\265"
    "\202\275\211\361\220\224\201\204<c0>";
char kRecWasHelpedUpHeading[] =
    "<c2>\201\203\225m\216\200\217\363\221\324\202\251\202\347\217\225\202\257\202\304\202\340\202\347\202\301\202"
    "\275\211\361\220\224\201\204<c0>";
char kRecItemTradeHeading[] = "<c2>\201\203\203A\203C\203e\203\200\214\360\212\267\201\204<c0>";
char kRecItemsGivenFormat[] = "\203A\203C\203e\203\200\215\267\202\265\217o\202\265  %4d\211\361";
char kRecItemsReceivedFormat[] = "\203A\203C\203e\203\200\216\363\202\257\216\346\202\350  %4d\211\361";
char kRecFreedPartnerHeading[] =
    "<c2>\201\203\222\315\202\334\202\352\202\304\202\242\202\351\222\207\212\324\202\360\217\225\202\257\202\275"
    "\211\361\220\224\201\204<c0>";
char kRecScenarioTitle[] = "<c1>\201y\203V\203i\203\212\203I\203v\203\214\203C\203f\201[\203^\201z<c0>";
char kRecClearsHeading[] =
    "<c2>\201\203\203V\203i\203\212\203I\226\210\202\314\203N\203\212\203A\211\361\220\224\201\204<c0>";
char kRecClearsFormat[] = "%s %s %4d\211\361/%4d\211\361";
char kRecClearsByCharacterHeading[] =
    "<c2>\201\203\203L\203\203\203\211\203N\203^\201[\225\312\203V\203i\203\212\203I\203N\203\212\203A\203f\201["
    "\203^\201\204<c0>";
char kRecScenarioDifficultyFormat[] = "<c3>%s %s %s<c0>";
char kRecClearsLine1[] = "KEVIN =%4d\211\361       MARK  =%4d\211\361       JIM   =%4d\211\361";
char kRecClearsLine2[] = "GEORGE=%4d\211\361       DAVID =%4d\211\361       ALYSSA=%4d\211\361";
char kRecClearsLine3[] = "YOKO  =%4d\211\361       CINDY =%4d\211\361       \202\273\202\314\221\274=%4d\211\361";
char kRecEventsHeading[] = "<c2>\201\203\203V\203i\203\212\203I\222B\220\254\215\200\226\332\201\204<c0>";
char kRecScenarioHeadingFormat[] = "<c3>%s %s<c0>";
char kRecSpItemTitle[] = "<c1>\201y\203X\203y\203V\203\203\203\213\203A\203C\203e\203\200\203f\201[\203^\201z<c0>";
char kRecSpItemsByScenarioHeading[] =
    "<c2>\201\203\212e\203V\203i\203\212\203I\226\210\202\314\212l\223\276SP\203A\203C\203e\203\200\201\204<c0>";
char kRecSpItemsByCharacterHeading[] =
    "<c2>\201\203\203L\203\203\203\211\203N\203^\201[\226\210\202\314\212l\223\276SP\203A\203C\203e\203\200\201\204"
    "<c0>";
char kRecKevinHeading[] = "<c3>KEVIN<c0>";
char kRecMarkHeading[] = "<c3>MARK<c0>";
char kRecJimHeading[] = "<c3>JIM<c0>";
char kRecGeorgeHeading[] = "<c3>GEORGE<c0>";
char kRecDavidHeading[] = "<c3>DAVID<c0>";
char kRecAlyssaHeading[] = "<c3>ALYSSA<c0>";
char kRecYokoHeading[] = "<c3>YOKO<c0>";
char kRecCindyHeading[] = "<c3>CINDY<c0>";

/* A count as the records pages show it, at most 9999. match: it reads the count twice, as the original does. */
#define CAP9999(n) ((n) > 9999 ? 9999 : (n))

/* A bit per description found, for D_00306645. */
#define FOUND(n) (gSystemSave.unk24[D_00306645[0]][(n) / 32] & (1 << ((n) % 32)))

/* A group of 20 descriptions: its heading, then the ones found. */
#define FOUND_GROUP(heading, first)                                                 \
    strcpy(gRecordPageLines[line], heading);                                              \
    for (j = (first); j < (first) + 20; j++) {                                      \
        if (FOUND(j)) {                                                             \
            line++;                                                                 \
            sprintf(gRecordPageLines[line], kRecTextFormat, decode_description_name(j));                \
        }                                                                           \
    }

#pragma push
#pragma optimization_level 4
/* Writes the records' first page, BASIC DATA (overall), into gRecordPageLines for one block of the save (file 1 single
   play, 0 network play): the play time (hours and minutes), the result points, how often each character was played, the
   distance walked, the survival rate, the health states (FINE, CAUTION, DANGER, POISON, BLEED) and the average virus
   level at the end of a game. Out: the number of lines (27).
   Runs when the player opens that page.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline s32 PlayPage(s32 file) {
    u8 pct[9];
    u32 t;
    s32 h;
    s32 m;
    u32 money;
    f32 dist;

    memset(gRecordPageLines, 0, 0x40000);
    strcpy(gRecordPageLines[0], kRecBasicTitle);
    strcpy(gRecordPageLines[1], kRecPlayTimeHeading);
    /* The play time is kept in frames: 108,000 an hour, 1,800 a minute. */
    t = gSystemSave.file[file].unk0;
    t = t > 0x405F7DFFU ? 0x405F7DFF : t;   /* at most 0x405F7DFF frames, about 10,000 hours */
    h = (s32)t / 108000;
    m = (s32)(t - h * 108000) / 1800;
    sprintf(gRecordPageLines[2], kRecHoursMinutesFormat, h, m);
    strcpy(gRecordPageLines[4], kRecResultPointsHeading);
    money = gSystemSave.unk41B4;
    money = money > 9999999U ? 9999999 : money;
    sprintf(gRecordPageLines[5], kRecPointsFormat, money);
    strcpy(gRecordPageLines[7], kRecCharacterUseHeading);
    /* How often each of the eight characters (and others) was played, in percent. */
    func_0034D2B0(file, pct);
    sprintf(gRecordPageLines[8], kRecCharacterUseLine1, pct[0], pct[1], pct[2]);
    sprintf(gRecordPageLines[9], kRecCharacterUseLine2, pct[3], pct[4], pct[5]);
    sprintf(gRecordPageLines[10], kRecCharacterUseLine3, pct[6], pct[7], pct[8]);
    strcpy(gRecordPageLines[12], kRecDistanceHeading);
    /* The distance, kept in hundred-thousandths of the unit the page shows, at most 9999.999. */
    dist = (f32)gSystemSave.file[file].unk4 / (f32)100000;
    if (dist > 9999.999f) {
        dist = 9999.999f;
    }
    sprintf(gRecordPageLines[13], kRecDistanceFormat, dist);
    strcpy(gRecordPageLines[15], kRecSurvivalHeading);
    sprintf(gRecordPageLines[16], kRecPercentFormat, func_0034D020(file));
    strcpy(gRecordPageLines[18], kRecHealthHeading);
    /* The share of time in each health state. */
    func_0034D120(file, pct);
    sprintf(gRecordPageLines[19], kRecFineFormat, pct[0]);
    sprintf(gRecordPageLines[20], kRecCautionFormat, pct[1]);
    sprintf(gRecordPageLines[21], kRecDangerFormat, pct[2]);
    sprintf(gRecordPageLines[22], kRecPoisonFormat, pct[3]);
    sprintf(gRecordPageLines[23], kRecBleedFormat, pct[4]);
    strcpy(gRecordPageLines[25], kRecInfectionHeading);
    sprintf(gRecordPageLines[26], kRecPercentFormat, func_0034D4C0(file));
    return 27;
}

/* Writes the single play BASIC DATA page (PlayPage of block 1). Out: its number of lines.
   Runs when the player opens that page.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Collection_FirstPlayPage(void) {
    return PlayPage(1);
}
#pragma pop

/* Writes the records' SCENARIO PLAY DATA page for one block of the save (1 single play, 0 network play): for each
   scenario the player has opened, its two clear counts; then per scenario and difficulty, the clears with each of the
   nine characters (eight and "others"); then the events found in each scenario. Out: the number of lines.
   Runs when the player opens that page.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline s32 ScenarioPage(s32 file) {
    s32 v[9];
    s32 line;
    s32 i;
    s32 j;
    s32 k;

    memset(gRecordPageLines, 0, 0x40000);
    line = 0;
    strcpy(gRecordPageLines[0], kRecScenarioTitle);
    line++;
    strcpy(gRecordPageLines[line], kRecClearsHeading);
    /* The clear counts of each opened scenario (a bit per scenario in unk1CC8). */
    for (i = 0; i <= 4; i++) {
        if (gSystemSave.file[file].unk1CC8[i >> 5] & (1 << (i % 32))) {
            s32 a;
            s32 b;

            line++;
            a = CAP9999(gSystemSave.file[file].record[i].unk2);
            b = CAP9999(gSystemSave.file[file].record[i].unk0);
            sprintf(gRecordPageLines[line], kRecClearsFormat, gScenarioNamesJapanese[i],
                    gScenarioNamesEnglishPadded[i], a, b);
        }
    }
    /* Per scenario and difficulty: the clears with each character, three to a line. */
    line += 2;
    strcpy(gRecordPageLines[line], kRecClearsByCharacterHeading);
    for (i = 0; i <= 4; i++) {
        if (gSystemSave.file[file].unk1CC8[i >> 5] & (1 << (i % 32))) {
            for (j = 0; j < 4; j++) {
                for (k = 0; k < 9; k++) {
                    v[k] = CAP9999(gSystemSave.file[file].record[i].count[k][j]);
                }
                line++;
                sprintf(gRecordPageLines[line], kRecScenarioDifficultyFormat, gScenarioNamesJapanese[i],
                        gScenarioNamesEnglish[i], gDifficultyInBrackets[j]);
                line++;
                sprintf(gRecordPageLines[line], kRecClearsLine1, v[0], v[1], v[2]);
                line++;
                sprintf(gRecordPageLines[line], kRecClearsLine2, v[3], v[4], v[5]);
                line++;
                sprintf(gRecordPageLines[line], kRecClearsLine3, v[6], v[7], v[8]);
            }
            line++;
        }
    }
    /* The events found in each scenario (its event list's names). */
    strcpy(gRecordPageLines[line + 2], kRecEventsHeading);
    line += 3;
    for (i = 0; i <= 4; i++) {
        if (gSystemSave.file[file].unk1CC8[i >> 5] & (1 << (i % 32))) {
            sprintf(gRecordPageLines[line], kRecScenarioHeadingFormat, gScenarioNamesJapanese[i],
                    gScenarioNamesEnglish[i]);
            line++;
            for (j = 0; j < 64; j++) {
                if (gSystemSave.itemBits[i][j >> 5] & (1 << (j & 0x1F))) {
                    sprintf(gRecordPageLines[line], kRecTextFormat, decode_event_list_text(i, j));
                    line++;
                }
            }
        }
        line++;
    }
    return line;
}

/* Writes the single play SCENARIO PLAY DATA page (ScenarioPage of block 1). Out: its number of lines.
   Runs when the player opens that page.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 format_single_play_scenario_clear(void) {
    return ScenarioPage(1);
}

/* Writes the records' BATTLE AND TEAMWORK DATA page for one block of the save: healing items used, the share of each
   kind of weapon (blunt, firearms, bare hands, others), how often the player helped up a dying partner and was helped
   up, items given and received, and how often the player freed a partner who was grabbed. Out: the number of lines
   (22). Runs when the player opens that page (single play or network play).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline s32 ItemPage(s32 file) {
    u8 pct[4];

    memset(gRecordPageLines, 0, 0x40000);
    strcpy(gRecordPageLines[0], kRecBattleTitle);
    strcpy(gRecordPageLines[1], kRecHealingHeading);
    sprintf(gRecordPageLines[2], kRecTimesFormat, PageCount(gSystemSave.file[file].unk1CBC[0]));
    strcpy(gRecordPageLines[4], kRecWeaponUseHeading);
    func_0034D3C0(file, pct);
    sprintf(gRecordPageLines[5], kRecBluntFormat, pct[0]);
    sprintf(gRecordPageLines[6], kRecFirearmsFormat, pct[1]);
    sprintf(gRecordPageLines[7], kRecBareHandsFormat, pct[2]);
    sprintf(gRecordPageLines[8], kRecOtherWeaponsFormat, pct[3]);
    strcpy(gRecordPageLines[10], kRecHelpedUpHeading);
    sprintf(gRecordPageLines[11], kRecTimesFormat, PageCount(gSystemSave.file[file].unk1CBC[1]));
    strcpy(gRecordPageLines[13], kRecWasHelpedUpHeading);
    sprintf(gRecordPageLines[14], kRecTimesFormat, PageCount(gSystemSave.file[file].unk1CBC[2]));
    strcpy(gRecordPageLines[16], kRecItemTradeHeading);
    sprintf(gRecordPageLines[17], kRecItemsGivenFormat, PageCount(gSystemSave.file[file].unk1CBC[3]));
    sprintf(gRecordPageLines[18], kRecItemsReceivedFormat, PageCount(gSystemSave.file[file].unk1CBC[4]));
    strcpy(gRecordPageLines[20], kRecFreedPartnerHeading);
    sprintf(gRecordPageLines[21], kRecTimesFormat, PageCount(gSystemSave.file[file].unk1CBC[5]));
    return 22;
}

/* Writes the single play BATTLE AND TEAMWORK DATA page (ItemPage of block 1). Out: its number of lines.
   Runs when the player opens that page.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 format_single_play_battle(void) {
    return ItemPage(1);
}

char kRecSpecialTitle[] = "<c1>\201y\203X\203y\203V\203\203\203\213\203f\201[\203^\201z<c0>";
char kRecNoWeaponHeading[] =
    "<c2>\201\203\225\220\212\355\226\242\216g\227p\202\305\203N\203\212\203A\202\265\202\275\203V\203i\203\212\203"
    "I\201\204<c0>";
char kRecNoDamageHeading[] =
    "<c2>\201\203\203m\201[\203_\203\201\201[\203W\202\305\203N\203\212\203A\202\265\202\275\203V\203i\203\212\203I"
    "\201\204<c0>";
char kRecFastestEasyHeading[] = "<c2>\201\203\215\305\221\254\203N\203\212\203A\203^\203C\203\200(EASY)\201\204<c0>";
char kRecClearTimeFormat[] = "%s %s\201@%4d\216\236\212\324%2d\225\252%2d\225b";
char kRecFastestNormalHeading[] =
    "<c2>\201\203\215\305\221\254\203N\203\212\203A\203^\203C\203\200(NORMAL)\201\204<c0>";
char kRecFastestHardHeading[] = "<c2>\201\203\215\305\221\254\203N\203\212\203A\203^\203C\203\200(HARD)\201\204<c0>";
char kRecFastestVeryHardHeading[] =
    "<c2>\201\203\215\305\221\254\203N\203\212\203A\203^\203C\203\200(VERY HARD)\201\204<c0>";
char kRecBestPointsEasyHeading[] =
    "<c2>\201\203\215\305\215\202\203\212\203U\203\213\203g\203|\203C\203\223\203g(EASY)\201\204<c0>";
char kRecBestPointsFormat[] = "%s %s\201@%7d\203|\203C\203\223\203g";
char kRecBestPointsNormalHeading[] =
    "<c2>\201\203\215\305\215\202\203\212\203U\203\213\203g\203|\203C\203\223\203g(NORMAL)\201\204<c0>";
char kRecBestPointsHardHeading[] =
    "<c2>\201\203\215\305\215\202\203\212\203U\203\213\203g\203|\203C\203\223\203g(HARD)\201\204<c0>";
char kRecBestPointsVeryHardHeading[] =
    "<c2>\201\203\215\305\215\202\203\212\203U\203\213\203g\203|\203C\203\223\203g(VERY HARD)\201\204<c0>";

/* A line per scenario of file f listed whose records have any of mask's flags. */
#define FLAG_LINES(f, mask)                                                         \
    for (i = 0; i <= 4; i++) {                                                      \
        if (gSystemSave.file[f].unk1CC8[i >> 5] & (1 << (i % 32))) {                 \
            if (gSystemSave.file[f].record[i].unk94 & (mask)) {                      \
                line++;                                                             \
                sprintf(gRecordPageLines[line], kRecScenarioLineFormat, gScenarioNamesJapanese[i], \
                        gScenarioNamesEnglish[i]); \
            }                                                                       \
        }                                                                           \
    }

/* A heading, then each of file f's listed scenarios' time k, column c, as hours, minutes and seconds (at most 99
   hours). */
#define TIME_LINES(f, heading, k, c)                                                \
    line += 2;                                                                      \
    strcpy(gRecordPageLines[line], heading);                                              \
    for (i = 0; i <= 4; i++) {                                                      \
        if (gSystemSave.file[f].unk1CC8[i >> 5] & (1 << (i % 32))) {                 \
            t = gSystemSave.file[f].record[i].unk4[k][c];                            \
            t = t > 100 * 108000 - 1U ? 100 * 108000 - 1 : t;                       \
            h = (s32)t / 108000;                                                    \
            t -= h * 108000;                                                        \
            m = (s32)t / 1800;                                                      \
            line++;                                                                 \
            sprintf(gRecordPageLines[line], kRecClearTimeFormat, gScenarioNamesJapanese[i], \
                    gScenarioNamesEnglishPadded[i], h, m, \
                    (s32)(t - m * 1800) / 30);                                      \
        }                                                                           \
    }

/* A heading, then each of file f's listed scenarios' amount k, column c (at most 9999999). */
#define AMOUNT_LINES(f, heading, k, c)                                              \
    line += 2;                                                                      \
    strcpy(gRecordPageLines[line], heading);                                              \
    for (i = 0; i <= 4; i++) {                                                      \
        if (gSystemSave.file[f].unk1CC8[i >> 5] & (1 << (i % 32))) {                 \
            t = gSystemSave.file[f].record[i].unk24[k][c];                           \
            t = t > 9999999U ? 9999999 : t;                                         \
            line++;                                                                 \
            sprintf(gRecordPageLines[line], kRecBestPointsFormat, gScenarioNamesJapanese[i], \
                    gScenarioNamesEnglishPadded[i], t); \
        }                                                                           \
    }

/* Writes the single play SPECIAL DATA page: the scenarios cleared without using a weapon (marked in the lower four bits
   of the scenario record's clear marks, 0xF), and without taking damage (the upper four, 0xF0), then the fastest clear
   time and the highest result points of each scenario at each difficulty. Out: the number of lines. Runs when the
   player opens that page.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 format_single_play_special_achievement(void) {
    s32 line;
    s32 i;
    u32 t;
    s32 h;
    s32 m;

    memset(gRecordPageLines, 0, 0x40000);
    line = 0;
    strcpy(gRecordPageLines[line], kRecSpecialTitle);
    line++;
    strcpy(gRecordPageLines[line], kRecNoWeaponHeading);
    FLAG_LINES(1, 0xF);
    line += 2;
    strcpy(gRecordPageLines[line], kRecNoDamageHeading);
    FLAG_LINES(1, 0xF0);
    TIME_LINES(1, kRecFastestEasyHeading, 0, 0);
    TIME_LINES(1, kRecFastestNormalHeading, 1, 0);
    TIME_LINES(1, kRecFastestHardHeading, 2, 0);
    TIME_LINES(1, kRecFastestVeryHardHeading, 3, 0);
    AMOUNT_LINES(1, kRecBestPointsEasyHeading, 0, 0);
    AMOUNT_LINES(1, kRecBestPointsNormalHeading, 1, 0);
    AMOUNT_LINES(1, kRecBestPointsHardHeading, 2, 0);
    AMOUNT_LINES(1, kRecBestPointsVeryHardHeading, 3, 0);
    return line + 1;
}

/* Writes the records' SP ITEM DATA page for one block of the save: the special items found in each opened scenario (20
   each, from item 160), then the ones found by each of the eight characters (20 each, items 0 to 159). Out: the number
   of lines.
   Runs when the player opens that page.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline s32 FoundPage(s32 file) {
    s32 line;
    s32 i;
    s32 j;
    s32 first;

    memset(gRecordPageLines, 0, 0x40000);
    line = 0;
    strcpy(gRecordPageLines[0], kRecSpItemTitle);
    strcpy(gRecordPageLines[1], kRecSpItemsByScenarioHeading);
    line += 2;
    for (i = 0; i <= 4; i++) {
        if (gSystemSave.file[file].unk1CC8[i >> 5] & (1 << (i % 32))) {
            sprintf(gRecordPageLines[line], kRecScenarioHeadingFormat, gScenarioNamesJapanese[i],
                    gScenarioNamesEnglish[i]);
            line++;
            first = i * 20 + 160;
            for (j = first; j < first + 20; j++) {
                if (FOUND(j)) {
                    sprintf(gRecordPageLines[line], kRecTextFormat, decode_description_name(j));
                    line++;
                }
            }
            line++;
        }
    }
    strcpy(gRecordPageLines[line], kRecSpItemsByCharacterHeading);
    line++;
    FOUND_GROUP(kRecKevinHeading, 0);
    line += 2;
    FOUND_GROUP(kRecMarkHeading, 20);
    line += 2;
    FOUND_GROUP(kRecJimHeading, 40);
    line += 2;
    FOUND_GROUP(kRecGeorgeHeading, 60);
    line += 2;
    FOUND_GROUP(kRecDavidHeading, 80);
    line += 2;
    FOUND_GROUP(kRecAlyssaHeading, 100);
    line += 2;
    FOUND_GROUP(kRecYokoHeading, 120);
    line += 2;
    FOUND_GROUP(kRecCindyHeading, 140);
    return line + 1;
}

/* Writes the single play SP ITEM DATA page (FoundPage of block 1). Out: its number of lines.
   Runs when the player opens that page.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 format_single_play_special_item(void) {
    return FoundPage(1);
}

/* Writes the network play BASIC DATA page (PlayPage of block 0). Out: its number of lines.
   Runs when the player opens that page.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Records_FormatNetworkPlay(void) {
    return PlayPage(0);
}

/* Writes the network play SCENARIO PLAY DATA page (ScenarioPage of block 0). Out: its number of lines.
   Runs when the player opens that page.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 format_network_play_scenario_clear(void) {
    return ScenarioPage(0);
}

/* Writes the network play BATTLE AND TEAMWORK DATA page (ItemPage of block 0). Out: its number of lines.
   Runs when the player opens that page.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 format_network_play_battle(void) {
    return ItemPage(0);
}

char kRecFastestFreeEasyHeading[] =
    "<c2>\201\203\215\305\221\254\203N\203\212\203A\203^\203C\203\200(\203t\203\212\201[\203\202\201[\203h:EASY)"
    "\201\204<c0>";
char kRecFastestFreeNormalHeading[] =
    "<c2>\201\203\215\305\221\254\203N\203\212\203A\203^\203C\203\200(\203t\203\212\201[\203\202\201[\203h:NORMAL)"
    "\201\204<c0>";
char kRecFastestFreeHardHeading[] =
    "<c2>\201\203\215\305\221\254\203N\203\212\203A\203^\203C\203\200(\203t\203\212\201[\203\202\201[\203h:HARD)"
    "\201\204<c0>";
char kRecFastestFreeVeryHardHeading[] =
    "<c2>\201\203\215\305\221\254\203N\203\212\203A\203^\203C\203\200(\203t\203\212\201[\203\202\201[\203h:VERY HAR"
    "D)\201\204<c0>";
char kRecFastestScenarioModeEasyHeading[] =
    "<c2>\201\203\215\305\221\254\203N\203\212\203A\203^\203C\203\200(\203V\203i\203\212\203I\203\202\201[\203h:EAS"
    "Y)\201\204<c0>";
char kRecFastestScenarioModeNormalHeading[] =
    "<c2>\201\203\215\305\221\254\203N\203\212\203A\203^\203C\203\200(\203V\203i\203\212\203I\203\202\201[\203h:NOR"
    "MAL)\201\204<c0>";
char kRecFastestScenarioModeHardHeading[] =
    "<c2>\201\203\215\305\221\254\203N\203\212\203A\203^\203C\203\200(\203V\203i\203\212\203I\203\202\201[\203h:HAR"
    "D)\201\204<c0>";
char kRecFastestScenarioModeVeryHardHeading[] =
    "<c2>\201\203\215\305\221\254\203N\203\212\203A\203^\203C\203\200(\203V\203i\203\212\203I\203\202\201[\203h:VER"
    "Y HARD)\201\204<c0>";
char kRecBestPointsFreeEasyHeading[] =
    "<c2>\201\203\215\305\215\202\203\212\203U\203\213\203g\203|\203C\203\223\203g(\203t\203\212\201[\203\202\201["
    "\203h:EASY)\201\204<c0>";
char kRecBestPointsFreeNormalHeading[] =
    "<c2>\201\203\215\305\215\202\203\212\203U\203\213\203g\203|\203C\203\223\203g(\203t\203\212\201[\203\202\201["
    "\203h:NORMAL)\201\204<c0>";
char kRecBestPointsFreeHardHeading[] =
    "<c2>\201\203\215\305\215\202\203\212\203U\203\213\203g\203|\203C\203\223\203g(\203t\203\212\201[\203\202\201["
    "\203h:HARD)\201\204<c0>";
char kRecBestPointsFreeVeryHardHeading[] =
    "<c2>\201\203\215\305\215\202\203\212\203U\203\213\203g\203|\203C\203\223\203g(\203t\203\212\201[\203\202\201["
    "\203h:VERY HARD)\201\204<c0>";
char kRecBestPointsScenarioModeEasyHeading[] =
    "<c2>\201\203\215\305\215\202\203\212\203U\203\213\203g\203|\203C\203\223\203g(\203V\203i\203\212\203I\203\202"
    "\201[\203h:EASY)\201\204<c0>";
char kRecBestPointsScenarioModeNormalHeading[] =
    "<c2>\201\203\215\305\215\202\203\212\203U\203\213\203g\203|\203C\203\223\203g(\203V\203i\203\212\203I\203\202"
    "\201[\203h:NORMAL)\201\204<c0>";
char kRecBestPointsScenarioModeHardHeading[] =
    "<c2>\201\203\215\305\215\202\203\212\203U\203\213\203g\203|\203C\203\223\203g(\203V\203i\203\212\203I\203\202"
    "\201[\203h:HARD)\201\204<c0>";
char kRecBestPointsScenarioModeVeryHardHeading[] =
    "<c2>\201\203\215\305\215\202\203\212\203U\203\213\203g\203|\203C\203\223\203g(\203V\203i\203\212\203I\203\202"
    "\201[\203h:VERY HARD)\201\204<c0>";

/* Writes the network play SPECIAL DATA page: as the single play one, but each fastest time and highest score is given
   twice, for free mode and for scenario mode. Out: the number of lines.
   Runs when the player opens that page.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 format_network_play_special_records(void) {
    s32 line;
    s32 i;
    u32 t;
    s32 h;
    s32 m;

    memset(gRecordPageLines, 0, 0x40000);
    line = 0;
    strcpy(gRecordPageLines[line], kRecSpecialTitle);
    line++;
    strcpy(gRecordPageLines[line], kRecNoWeaponHeading);
    FLAG_LINES(0, 0xF);
    line += 2;
    strcpy(gRecordPageLines[line], kRecNoDamageHeading);
    FLAG_LINES(0, 0xF0);
    TIME_LINES(0, kRecFastestFreeEasyHeading, 0, 1);
    TIME_LINES(0, kRecFastestFreeNormalHeading, 1, 1);
    TIME_LINES(0, kRecFastestFreeHardHeading, 2, 1);
    TIME_LINES(0, kRecFastestFreeVeryHardHeading, 3, 1);
    TIME_LINES(0, kRecFastestScenarioModeEasyHeading, 0, 0);
    TIME_LINES(0, kRecFastestScenarioModeNormalHeading, 1, 0);
    TIME_LINES(0, kRecFastestScenarioModeHardHeading, 2, 0);
    TIME_LINES(0, kRecFastestScenarioModeVeryHardHeading, 3, 0);
    AMOUNT_LINES(0, kRecBestPointsFreeEasyHeading, 0, 1);
    AMOUNT_LINES(0, kRecBestPointsFreeNormalHeading, 1, 1);
    AMOUNT_LINES(0, kRecBestPointsFreeHardHeading, 2, 1);
    AMOUNT_LINES(0, kRecBestPointsFreeVeryHardHeading, 3, 1);
    AMOUNT_LINES(0, kRecBestPointsScenarioModeEasyHeading, 0, 0);
    AMOUNT_LINES(0, kRecBestPointsScenarioModeNormalHeading, 1, 0);
    AMOUNT_LINES(0, kRecBestPointsScenarioModeHardHeading, 2, 0);
    AMOUNT_LINES(0, kRecBestPointsScenarioModeVeryHardHeading, 3, 0);
    return line + 1;
}

/* Writes the network play SP ITEM DATA page (FoundPage of block 0). Out: its number of lines.
   Runs when the player opens that page.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 format_network_play_special_item(void) {
    return FoundPage(0);
}

/* Answers 1 when COLLECTION entry `bit` can be bought by save slot `who` (-1 counts as slot 0), from the save's "on
   sale" marks (gCollectionOnSaleBits, one on/off mark per entry); else 0. Called every frame by the grid, for each cell
   shown.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 test_collection_entry_available_bit(s8 who, u16 bit) {
    u8 w;
    u32 word;

    if (who == -1) {
        w = 0;
    } else {
        w = who;
    }
    word = gCollectionOnSaleBits[w][(u32)bit >> 5];
    if (word & (1 << (bit & 0x1F))) {
        return 1;
    }
    return 0;
}

/* Code note: these two declarations sit above test_collection_entry_purchased_bit's body, as in the original. */
static s32 test_collection_entry_purchased_bit(s8 who, u16 bit);

s32 test_collection_entry_available_bit(s8 who, u16 bit);

/* The COLLECTION's grid, one frame of the player's buttons: left and right move one cell, up and down one row of eight
   (the page shows 16 cells and scrolls by a row), L1 (0x800) and R1 (0x400) go to the list before or after (pictures,
   costumes, movies, sounds, extras). O on an entry already bought opens its viewer (screens 4 to 7, by list; a bought
   extra, list 4, opens nothing); on one on sale, the "Obtain it?" question (screen 3). X asks whether to return to the
   top menu (screen 8). Runs every frame while the grid is up.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void handle_collection_grid_category(MenuState *m) {
    s16 to;
    s16 top;
    u16 n;
    s32 repeat;         /* Code note: read inside the first test, then used again, as in the original */
    RecordEntry *list;

    /* Left and right: one cell, scrolling a row when the cursor leaves the page. */
    if (gMenuPad.pressed & 4 || (repeat = gMenuPadRepeat[0]) & 4) {
        if (--m->pick < 0) {
            m->pick = 0;
        } else {
            request_bank_twelve_sound_by_event(0);
        }
        if (m->top > m->pick) {
            m->top -= 8;
        }
    } else if (gMenuPad.pressed & 8 || repeat & 8) {
        if (++m->pick >= gCollectionListSizes[m->list]) {
            m->pick = gCollectionListSizes[m->list] - 1;
        } else {
            request_bank_twelve_sound_by_event(0);
        }
        if (m->top + 0x10 <= m->pick) {
            m->top += 8;
        }
    } else if (gMenuPad.pressed & 1 || repeat & 1) {
        /* Up and down: one row of eight, staying inside the list. */
        to = m->pick - 8;
        if (to < 0) {
            to = 0;
            if (m->pick / 8 * 8 == 0) {
                to = m->pick;
            } else {
                request_bank_twelve_sound_by_event(0);
            }
        } else {
            request_bank_twelve_sound_by_event(0);
        }
        m->pick = to;
        if (m->top > m->pick) {
            m->top -= 8;
        }
    } else if (gMenuPad.pressed & 2 || repeat & 2) {
        n = gCollectionListSizes[m->list];
        to = m->pick + 8;
        if (to >= n) {
            to = n - 1;
            if (to / 8 * 8 == m->pick / 8 * 8) {
                to = m->pick;
            } else {
                request_bank_twelve_sound_by_event(0);
            }
        } else {
            request_bank_twelve_sound_by_event(0);
        }
        m->pick = to;
        if (m->top + 0x10 <= m->pick) {
            m->top += 8;
        }
    } else if (gMenuPad.pressed & 0x800) {
        /* L and R: the list before or after, going round the five; keep the cursor inside the new list. */
        request_bank_twelve_sound_by_event(2);
        if (--m->list < 0) {
            m->list = 4;
        }
        n = gCollectionListSizes[m->list];
        if (m->pick >= n) {
            if (n > 0) {
                m->pick = n - 1;
            } else {
                m->pick = 0;
            }
        }
        if (gCollectionListSizes[m->list] < 0x10) {
            m->top = 0;
        } else {
            top = m->pick / 8 * 8;
            if (top + 8 >= gCollectionListSizes[m->list]) {
                m->top = top - 8;
            } else {
                m->top = top;
            }
        }
    } else if (gMenuPad.pressed & 0x400) {
        request_bank_twelve_sound_by_event(2);
        if (++m->list > 4) {
            m->list = 0;
        }
        n = gCollectionListSizes[m->list];
        if (m->pick >= n) {
            if (n > 0) {
                m->pick = n - 1;
            } else {
                m->pick = 0;
            }
        }
        if (gCollectionListSizes[m->list] < 0x10) {
            m->top = 0;
        } else {
            top = m->pick / 8 * 8;
            if (top + 8 >= gCollectionListSizes[m->list]) {
                m->top = top - 8;
            } else {
                m->top = top;
            }
        }
    }
    /* O: view what was bought, or offer what is on sale. */
    if (gMenuPad.pressed & PAD_OK) {
        list = gRecordLists[m->list];
        if (test_collection_entry_purchased_bit(list[m->pick].who, list[m->pick].bit)) {
            switch (m->list) {
            case 0:
                m->screen = 4;
                break;
            case 1:
                m->screen = 5;
                break;
            case 2:
                m->screen = 6;
                break;
            case 3:
                m->screen = 7;
                break;
            }
            m->step = 0;
            m->sub = 0;
        } else if (gCollectionListSizes[m->list] > 0
                && test_collection_entry_available_bit(list[m->pick].who, list[m->pick].bit)) {
            m->screen = 3;
            m->step = 0;
            m->sub = 0;
        }
        request_bank_twelve_sound_by_event(1);
    } else if (gMenuPad.pressed & PAD_BACK) {
        m->screen = 8;
        m->step = 0;
        request_bank_twelve_sound_by_event(7);
    }
}

extern RecordPics *gSoundTracks[];
void draw_collection_grid_of_sixteen(MenuState *m);
void build_purchased_sound_collection_rows(MenuState *m);
void draw_collection_sound_browser_track_rows(MenuState *m);
void draw_collection_animated_modal_frame(MenuFade *f, u8 k);
u8 animate_collection_modal_open_or_close(MenuFade *f, s32 in);
s32 start_ADXT_archive_member(s32 n, s32 fid, s32 ptid);

/* COLLECTION screen 7, the sound player: a window lists the music and voices the player has bought. Up and down pick
   one, left and right pick its track; O plays it, X closes the window (and puts the menu's music back if something
   played: unk30[4] notes that; unk30[3] is cleared when it opens and not used here). A sound with moves plays at once,
   without the music's fade. Runs every frame while it is open.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void run_collection_purchased_soundtrack(MenuState *m) {
    s32 pad;
    RecordPics *r;

    switch (m->step) {
    case 0:
        /* Step 0: build the list of what was bought; wait 5 frames. */
        m->step++;
        m->sub = 0;
        m->wait = 5;
        m->unk30[3] = 0;
        m->unk30[4] = 0;
        m->unlit = 0;
        build_purchased_sound_collection_rows(m);
        break;
    case 1:
        /* Step 1: the wait. */
        if (--m->wait <= 0) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 2:
        /* Step 2: open the window. */
        if (m->sub == 0) {
            m->sub++;
            m->unk30[0] = 0;
        }
        if (animate_collection_modal_open_or_close((MenuFade *)m, 0)) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 3:
        /* Step 3: the player chooses (sub 0); a chosen sound fades the menu music and plays (subs 1 to 3). */
        switch (m->sub) {
        case 0:
            pad = gMenuPad.pressed | gMenuPad.repeat;
            if (pad & 1) {
                if (m->cursor > 0) {
                    m->cursor--;
                    request_bank_twelve_sound_by_event(0);
                } else {
                    m->cursor = 0;
                }
                if (m->first > m->cursor) {
                    if (--m->first < 0) {
                        m->first = 0;
                    }
                }
            } else if (pad & 2) {
                if (m->cursor < m->lines - 1) {
                    m->cursor++;
                    request_bank_twelve_sound_by_event(0);
                } else {
                    m->cursor = m->lines - 1;
                }
                if (m->first + 4 <= m->cursor) {
                    m->first++;
                }
            }
            r = gSoundTracks[(s16)gSoundRows[m->cursor].id];
            pad = gMenuPad.pressed | gMenuPad.repeat;
            if (pad & 4) {
                request_bank_twelve_sound_by_event(2);
                if (--gSoundRowPages[m->cursor].page < 0) {
                    gSoundRowPages[m->cursor].page = r->pages - 1;
                }
            } else if (pad & 8) {
                request_bank_twelve_sound_by_event(2);
                if (++gSoundRowPages[m->cursor].page >= r->pages) {
                    gSoundRowPages[m->cursor].page = 0;
                }
            }
            if (gMenuPad.pressed & PAD_OK) {
                request_bank_twelve_sound_by_event(1);
                m->unk30[4] = 1;
                r = gSoundTracks[(s16)gSoundRows[m->cursor].id];
                if (r->moves == 0) {
                    m->sub++;
                    m->unlit = 1;
                    configure_stream_channel_level_ramp(0, 0, 0xA);
                    m->wait = 0xF;
                } else {
                    play_collection_picture_sound(r->pic[gSoundRowPages[m->cursor].page]);
                }
            } else if (gMenuPad.pressed & PAD_BACK) {
                request_bank_twelve_sound_by_event(7);
                m->step++;
                m->sub = 0;
                m->wait = 5;
            }
            break;
        case 1:
            if (--m->wait <= 0) {
                m->sub++;
                play_collection_picture_sound(gSoundTracks[(
                        s16)gSoundRows[m->cursor].id]->pic[gSoundRowPages[m->cursor].page]);
            }
            break;
        case 2:
            if (gMenuPad.pressed & 0x30) {
                m->sub++;
                m->wait = 0xF;
                configure_stream_channel_level_ramp(0, 0, 0x14);
            }
            break;
        case 3:
            if (--m->wait <= 0) {
                m->sub = 0;
                m->unlit = 0;
            }
            break;
        }
        break;
    case 4:
        /* Step 4: after 5 frames, stop what is playing. */
        if (--m->wait <= 0) {
            m->step++;
            m->sub = 0;
            if (m->unk30[4]) {
                play_collection_picture_sound(0);
            }
        }
        break;
    case 5:
        /* Step 5: close the window; put the menu's music back if a sound was played. */
        if (m->sub == 0) {
            m->sub++;
            m->unk30[0] = 0;
        }
        if (animate_collection_modal_open_or_close((MenuFade *)m, 1)) {
            if (m->unk30[4]) {
                start_ADXT_archive_member(0, 0x43, 0);
            }
            return_collection_to_interactive((u8 *)m);
        }
        break;
    }
    draw_collection_background_and_heading(m);
    draw_collection_grid_of_sixteen(m);
    draw_collection_reward_points_decimal((MenuNum *)m);
    draw_collection_sound_browser_track_rows(m);
    draw_collection_animated_modal_frame((MenuFade *)m, 4);
}

s16 gCostumeUnlocks[32][5] = {
    { 0, 0, -1, -1, -1 },
    { 0, 1, -1, -1, -1 },
    { 0, 2, -1, -1, -1 },
    { 0, 3, -1, -1, -1 },
    { 0, 4, -1, -1, -1 },
    { 0, 5, -1, -1, -1 },
    { 0, 6, -1, -1, -1 },
    { 0, 7, -1, -1, -1 },
    { 1, 5, -1, -1, -1 },
    { 1, 6, -1, -1, -1 },
    { 1, 7, -1, -1, -1 },
    { 22, -1, -1, -1, -1 },
    { 25, -1, -1, -1, -1 },
    { 57, 58, 59, 60, -1 },
    { 61, 62, 63, -1, -1 },
    { 56, -1, -1, -1, -1 },
    { 41, -1, -1, -1, -1 },
    { 29, 30, -1, -1, -1 },
    { 10, -1, -1, -1, -1 },
    { 78, 79, 80, -1, -1 },
    { 81, 82, -1, -1, -1 },
    { 46, 47, -1, -1, -1 },
    { 48, 49, -1, -1, -1 },
    { 67, -1, -1, -1, -1 },
    { 11, -1, -1, -1, -1 },
    { 28, -1, -1, -1, -1 },
    { 83, -1, -1, -1, -1 },
    { 64, 65, -1, -1, -1 },
    { 6, -1, -1, -1, -1 },
    { 68, 69, 70, 71, 84 },
    { 85, 86, 87, 88, 89 },
    { 0, 0, 0, 0, 0 },
};


/* COLLECTION screen 9, leaving: turns what the player bought into the game's unlocks. Each costume bought (list 1) sets
   its bit in the save (from entry 12, 0xC, on a set of up to five bits); each of the four extras bought (list 4:
   entries 0xAB, 0xAC, 0xAF and 0xB0) sets one unlock bit in the save (gSystemSave.unlockBytes; what each opens is not
   traced here). Then, when anything was bought this visit, it saves to the memory card, and the COLLECTION closes. Runs
   once, when the player leaves the COLLECTION.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void apply_purchased_collection_unlocks(MenuState *m) {
    RecordEntry *list;
    u16 *bit;
    RecordEntry *e;
    u16 i;
    u16 k;
    s16 n;
    s32 v;
    u16 *id;

    switch (m->step) {
    case 0:
        /* Costumes: one bit each, or for entries 0xC on a set of up to five bits (gCostumeUnlocks). */
        list = gRecordLists[1];
        for (i = 0; i < 31; i++) {
            e = &list[i];
            bit = &e->bit;      /* Code note: bit and id read through stored places, as in the original */
            if (test_collection_entry_purchased_bit(e->who, e->bit)) {
                if (*bit < 0xC) {
                    gSystemSave.costumeBits[gCostumeUnlocks[e->id][1]] |= (u8)(1 << gCostumeUnlocks[e->id][0]);
                } else {
                    for (id = &e->id, k = 0; k < 5; k++) {
                        v = gCostumeUnlocks[*id][k];
                        if (v < 0) {
                            break;
                        }
                        n = v;
                        gSystemSave.extraCharacters[n >> 5] |= 1 << (n % 32);
                    }
                }
            }
        }
        /* The four extras: each sets one unlock bit in the save. */
        list = gRecordLists[4];
        for (i = 0; i < 4; i++) {
            e = &list[i];
            bit = &e->bit;
            if (test_collection_entry_purchased_bit(e->who, e->bit)) {
                switch (*bit) {
                case 0xAB:
                    gSystemSave.unlockBytes[7] |= 4;
                    break;
                case 0xAC:
                    gSystemSave.unlockBytes[7] |= 8;
                    break;
                case 0xAF:
                    gSystemSave.unlockBytes[3] |= 4;
                    break;
                case 0xB0:
                    gSystemSave.unlockBytes[3] |= 1;
                    break;
                }
            }
        }
        /* Stop the music and the message drawing, and save if anything was bought. */
        if (m->bought) {
            m->step++;
        } else {
            m->step = 3;
        }
        m->wait = 0xA;
        stop_three_stream_channels();
        load_start_sound_bank();
        unregister_render_callback(draw_queued_messages);
        Fade_ResetAll();
        break;
    case 1:
        /* Step 1: after 10 frames, open the memory card screen to save. */
        if (--m->wait == 0) {
            Card_SetUpScreen(2, 1);
            m->step++;
        }
        break;
    case 2:
        /* Step 2: wait for the save. */
        if (!SaveScreen_Run()) {
            m->step++;
        }
        break;
    case 3:
        /* Step 3: close the COLLECTION (its state becomes 1). */
        m->unk0++;
        m->step = 0;
        break;
    }
}

/* Out: 1 when COLLECTION entry `bit` has been bought by save slot `who` (-1 counts as slot 0), from gSystemSaveSeen;
   else 0.
   Code note: kept private to this file (static), as the original's callers need.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
static s32 test_collection_entry_purchased_bit(s8 who, u16 bit) {
    u8 w;
    u32 word;

    if (who == -1) {
        w = 0;
    } else {
        w = who;
    }
    word = gSystemSaveSeen[w][(u32)bit >> 5];
    if (word & (1 << (bit & 0x1F))) {
        return 1;
    }
    return 0;
}

/* Draws a box for each of n layout items with a colour at each corner (c0 to c3), so the colour fades across it. The
   COLLECTION uses it for the red glow of the chosen line.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void MenuText_DrawGradientBoxes(MenuText *t, MenuFont *unused, s32 n, u32 c0, u32 c1, u32 c2, u32 c3) {
    Box4 b;
    s32 i;
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *p0;
    u32 *p1;
    u32 *p2;
    u32 *p3;

    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], p0 = &b.c[0], p1 = &b.c[1], p2 = &b.c[2], p3 = &b.c[3];
         i < n; i++, t++) {
        b.r[0] = t->x;
        *y0 = t->y;
        *x1 = b.r[0] + t->w;
        *y1 = *y0 + t->h;
        *p0 = c0;
        *p1 = c1;
        *p2 = c2;
        *p3 = c3;
        Sprite2D_DrawGradientRect(&b);
    }
}

/* Draws the COLLECTION's "Return to top menu?" window: the frame (mode 1), or the frame with the question, Yes, No and
   the cursor (mode 2).
   Runs every frame while that window is up.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void draw_collection_return(MenuState *m) {
    MenuText t;
#ifdef VERSION_F1_PAL
    char **text;
#endif

    switch ((u8)m->unk35) {
    case 1:
        draw_collection_layout_sprites(&gCollectionLayout[116], gCollectionFonts, 9, -1);
        break;
    case 2:
        draw_collection_layout_sprites(&gCollectionLayout[116], gCollectionFonts, 9, -1);
        t = gCollectionLayout[63];
        t.y = 0xDC;
        if (m->unk5 != 0) {
            t.x += 0x80;
        }
        draw_collection_layout_sprites(&t, gCollectionFonts, 1, -1);
#ifdef VERSION_F1_PAL
        text = Collection_GetText();
#endif
        create_text_message_unless_suppressed(0, 0x80, 0xC8, 1, 0x14, COLLECTION_TEXT(2));
        create_text_message_unless_suppressed(0, 0xEE, 0xDC, 1, 0x14, COLLECTION_TEXT(3));
        create_text_message_unless_suppressed(0, 0x16E, 0xDC, 1, 0x14, COLLECTION_TEXT(4));
        break;
    }
}

/* match: this function needs optimization level 4, as in the original. */
#pragma push
#pragma optimization_level 4
/* Draws a COLLECTION window's white cover while it opens or closes: it starts as a thin line and grows (or shrinks) in
   width and height with the cover's counters, more see-through as its alpha (how solid it is, 0 clear to 128 solid)
   falls. Window k's place and size come from gWindowRects. Every COLLECTION window calls it each frame it is drawn.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void draw_collection_animated_modal_frame(MenuFade *f, u8 k) {
    MenuText t;
    u16 cw;
    u16 ch;
    u16 h;
    u16 x;
    u16 w;

    if (f->alpha != 0) {
        cw = gWindowRects[k].w;
        if (f->hold >= 4) {
            w = 0;
        } else {
            w = cw - (u16)(((u32)cw >> 2) * f->hold);
        }
        x = (u16)(((u32)cw >> 1) + gWindowRects[k].x) - ((u32)w >> 1);
        ch = gWindowRects[k].h;
        if (f->wait >= 3) {
            h = 2;
        } else {
            h = ch - (u16)(ch / 3 * f->wait);
        }
        t.y = (u16)(((u32)ch >> 1) + gWindowRects[k].y) - ((u32)h >> 1);
        t.w = w;
        t.x = x;
        t.h = h;
        t.id = 0;
        t.kind = 1;
        t.flip = 0;
        draw_collection_layout_sprites(&t, gCollectionFonts, 1, (f->alpha << 24) | 0xFFFFFF);
    }
}
#pragma pop

s32 Collection_FirstPlayPage(void);
s32 format_single_play_battle(void);
s32 format_single_play_scenario_clear(void);
s32 format_single_play_special_achievement(void);
s32 format_single_play_special_item(void);

/* Writes single play records page `kind` (0 basic, 1 battle and teamwork, 2 scenario, 3 special, 4 SP items) and sizes
   the scroll bar: 13 lines fit on screen; the bar is 200 dots long in all.
   Runs when the player opens or changes a page.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void build_single_play_record_page(MenuList *l, s32 kind) {
    s32 n;
    f32 r;

    switch (kind) {
    case 0:
        n = Collection_FirstPlayPage();
        break;
    case 1:
        n = format_single_play_battle();
        break;
    case 2:
        n = format_single_play_scenario_clear();
        break;
    case 3:
        n = format_single_play_special_achievement();
        break;
    case 4:
        n = format_single_play_special_item();
        break;
    }
    if (n <= 13) {
        r = 0.0f;
    } else {
        r = 13.0f / n;
    }
    if (n - 13 <= 0) {
        l->bar = 200.0f;
        l->step = 0.0f;
    } else {
        l->bar = 200.0f * r;
        l->step = (200.0f - l->bar) / ((f32)(n - 1) - 12.0f);
    }
    l->lines = (s16)n;
}

/* Draws a scroll bar's handle as a stack of 8-dot pieces (layout picture 103) at x. The handle has shown - total
   pieces (at least 1) and starts pos x (height - the handle's height) / total dots below y, so it moves down the bar
   as the list scrolls.
   Called every frame by the grid and the movie, sound and costume windows.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void draw_collection_segmented_scrollbar(void *w, s16 x, s16 y, s16 shown, s16 total, s16 pos, s16 height) {
    MenuText t = gCollectionLayout[103];
    s16 n;
    s16 i;
    s16 *ty;

    t.x = x;
    n = shown - total;
    if (n <= 0) {
        n = 1;
    }
    ty = &t.y;
    *ty = pos * ((f32)(height - n * 8) / total);
    *ty += y;
    for (i = 0; i < n; i++) {
        draw_collection_layout_sprites(&t, gCollectionFonts, 1, -1);
        *ty += 8;
    }
}

extern char *gCollectionDigits[];          /* its digits (full width) */
char *gSoundNames[18] = {
    "\203I\201[\203v\203j\203\223\203O", "\201@  \224\255\201@\201@\220\266",
    "\201@\201@\227\353\201@\201@\211\272", "\201@\201@\221\203\201@\201@\214A",
    "\201@\201@\215\226\201@\201@\211\212", "\201@\201@\214\210\201@\201@\210\323",
    "\201@\201@\220\355\201@\201@\223\254", " \202d\202s\202b\201@\202a\202f\202l",
    " \203P\203r\203\223\201@ VOICE", " \203}\201[\203N\201@ VOICE",
    "\201@\203W\203\200\201@  VOICE", "\203W\203\207\201[\203W  VOICE",
    "\203f\203r\203b\203g  VOICE", "\203A\203\212\203b\203T  VOICE",
    " \203\210\201[\203R\201@ VOICE", "\203V\203\223\203f\203B  VOICE",
    " \202d\202s\202b   VOICE", 0,
};

MenuText gPictureSprites[62] = {
    { 0, 0, 0, 128, 32, 281, 384 },
    { 1, 0, 0, 128, 32, 281, 384 },
    { 2, 0, 0, 128, 32, 281, 384 },
    { 3, 0, 0, 128, 32, 281, 384 },
    { 4, 0, 0, 128, 32, 281, 384 },
    { 5, 0, 0, 128, 32, 281, 384 },
    { 6, 0, 0, 128, 32, 281, 384 },
    { 7, 0, 0, 128, 32, 281, 384 },
    { 8, 0, 0, 128, 32, 281, 384 },
    { 9, 0, 0, 128, 32, 281, 384 },
    { 10, 0, 0, 128, 32, 281, 384 },
    { 11, 0, 0, 128, 32, 281, 384 },
    { 12, 0, 0, 128, 32, 281, 384 },
    { 13, 0, 0, 128, 32, 281, 384 },
    { 14, 0, 0, 128, 32, 281, 384 },
    { 15, 0, 0, 128, 32, 281, 384 },
    { 16, 0, 0, 128, 32, 281, 384 },
    { 17, 0, 0, 128, 32, 281, 384 },
    { 18, 0, 0, 128, 32, 281, 384 },
    { 19, 0, 0, 128, 32, 281, 384 },
    { 20, 0, 0, 128, 32, 281, 384 },
    { 21, 0, 0, 128, 32, 281, 384 },
    { 22, 0, 0, 128, 32, 281, 384 },
    { 23, 0, 0, 128, 32, 281, 384 },
    { 24, 0, 0, 38, 128, 563, 208 },
    { 25, 0, 0, 38, 128, 563, 208 },
    { 26, 0, 0, 38, 128, 563, 208 },
    { 27, 0, 0, 128, 32, 246, 384 },
    { 28, 0, 0, 124, 32, 316, 384 },
    { 29, 0, 0, 96, 32, 475, 384 },
    { 30, 0, 0, 128, 32, 246, 384 },
    { 31, 0, 0, 38, 112, 563, 256 },
    { 32, 0, 0, 96, 32, 475, 384 },
    { 33, 0, 0, 96, 32, 352, 384 },
    { 34, 0, 0, 96, 32, 416, 384 },
    { 35, 0, 0, 124, 32, 316, 384 },
    { 36, 0, 0, 128, 32, 246, 384 },
    { 37, 0, 0, 38, 128, 563, 224 },
    { 38, 0, 0, 124, 32, 316, 384 },
    { 39, 0, 0, 38, 128, 563, 224 },
    { 40, 0, 0, 38, 112, 563, 256 },
    { 41, 0, 0, 38, 32, 563, 384 },
    { 42, 0, 0, 0, 96, 640, 256 },
    { 43, 0, 0, 0, 96, 640, 256 },
    { 44, 0, 0, 0, 96, 640, 256 },
    { 45, 0, 0, 0, 96, 640, 256 },
    { 46, 0, 0, 0, 96, 640, 256 },
    { 47, 0, 0, 0, 96, 640, 256 },
    { 48, 0, 0, 0, 96, 640, 256 },
    { 49, 0, 0, 0, 96, 640, 256 },
    { 50, 0, 0, 0, 96, 640, 256 },
    { 51, 0, 0, 0, 96, 640, 256 },
    { 52, 0, 0, 0, 96, 640, 256 },
    { 53, 0, 0, 0, 96, 640, 256 },
    { 54, 0, 0, 0, 96, 640, 256 },
    { 55, 0, 0, 0, 96, 640, 256 },
    { 56, 0, 0, 0, 96, 640, 256 },
    { 57, 0, 0, 0, 96, 640, 256 },
    { 58, 0, 0, 0, 96, 640, 256 },
    { 59, 0, 0, 0, 96, 640, 256 },
    { 60, 0, 0, 0, 96, 640, 256 },
    { 61, 0, 0, 0, 96, 640, 256 },
};
MenuFont gPictureFonts[62] = {
    { 2, 0, 0, 256, 384 },
    { 2, 256, 0, 256, 384 },
    { 10, 0, 0, 256, 384 },
    { 3, 0, 0, 256, 384 },
    { 3, 256, 0, 256, 384 },
    { 10, 256, 0, 256, 384 },
    { 4, 0, 0, 256, 384 },
    { 4, 256, 0, 256, 384 },
    { 11, 0, 0, 256, 384 },
    { 5, 0, 0, 256, 384 },
    { 5, 256, 0, 256, 384 },
    { 11, 256, 0, 256, 384 },
    { 6, 0, 0, 256, 384 },
    { 6, 256, 0, 256, 384 },
    { 12, 0, 0, 256, 384 },
    { 7, 0, 0, 256, 384 },
    { 7, 256, 0, 256, 384 },
    { 12, 256, 0, 256, 384 },
    { 8, 0, 0, 256, 384 },
    { 8, 256, 0, 256, 384 },
    { 13, 0, 0, 256, 384 },
    { 9, 0, 0, 256, 384 },
    { 9, 256, 0, 256, 384 },
    { 13, 256, 0, 256, 384 },
    { 14, 0, 0, 512, 208 },
    { 15, 0, 0, 512, 208 },
    { 15, 0, 208, 512, 208 },
    { 16, 0, 0, 224, 384 },
    { 16, 224, 0, 288, 384 },
    { 17, 0, 0, 432, 384 },
    { 22, 0, 0, 224, 384 },
    { 19, 0, 0, 512, 256 },
    { 20, 0, 0, 432, 384 },
    { 18, 0, 0, 320, 384 },
    { 21, 0, 0, 384, 384 },
    { 22, 224, 0, 288, 384 },
    { 23, 0, 0, 224, 384 },
    { 24, 0, 0, 512, 224 },
    { 23, 224, 0, 288, 384 },
    { 24, 0, 224, 512, 224 },
    { 19, 0, 256, 512, 256 },
    { 25, 0, 0, 512, 384 },
    { 26, 0, 0, 512, 256 },
    { 26, 0, 256, 512, 256 },
    { 27, 0, 0, 512, 256 },
    { 27, 0, 256, 512, 256 },
    { 28, 0, 0, 512, 256 },
    { 28, 0, 256, 512, 256 },
    { 29, 0, 0, 512, 256 },
    { 29, 0, 256, 512, 256 },
    { 30, 0, 0, 512, 256 },
    { 30, 0, 256, 512, 256 },
    { 31, 0, 0, 512, 256 },
    { 31, 0, 256, 512, 256 },
    { 32, 0, 0, 512, 256 },
    { 32, 0, 256, 512, 256 },
    { 33, 0, 0, 512, 256 },
    { 33, 0, 256, 512, 256 },
    { 34, 0, 0, 512, 256 },
    { 34, 0, 256, 512, 256 },
    { 35, 0, 0, 512, 256 },
    { 35, 0, 256, 512, 256 },
};

/* COLLECTION screen 4, drawn: the picture being viewed (its pieces), the arrows, and "page / pages". The name's "page
   fraction" is that "page / pages" counter. Runs every frame while the picture viewer is open.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void draw_record_page_fraction(MenuState *m) {
    MenuText t;
    s32 v;
    s16 *x;
    s16 x0;

    draw_collection_layout_sprites(&gPictureSprites[gPicturePages[m->picture].page[m->picturePage].id], gPictureFonts,
                  gPicturePages[m->picture].page[m->picturePage].n, -1);
    draw_collection_layout_sprites(&gCollectionLayout[84], gCollectionFonts, 2, -1);
    draw_collection_layout_sprites(&gCollectionLayout[86], gCollectionFonts, 2, -1);
    t = gCollectionLayout[102];
    x = &t.x;
    v = m->pageCount;
    x0 = *x;
    if (v <= 0) {
        v = 0;
    }
    do {
        t.id = v % 10 + 0x15;
        draw_collection_layout_sprites(&t, gCollectionFonts, 1, -1);
        *x -= 0x10;
        v /= 10;
    } while (v > 0);
    *x = x0 - 0x30;
    if (m->page <= 0) {
        v = 0;
    } else {
        v = m->page;
    }
    do {
        t.id = v % 10 + 0x15;
        draw_collection_layout_sprites(&t, gCollectionFonts, 1, -1);
        *x -= 0x10;
        v /= 10;
    } while (v > 0);
}

MenuText gCostumePictures[32] = {
    { 0, 0, 0, 76, 112, 256, 256 },
    { 1, 0, 0, 76, 112, 256, 256 },
    { 2, 0, 0, 76, 112, 256, 256 },
    { 3, 0, 0, 76, 112, 256, 256 },
    { 4, 0, 0, 76, 112, 256, 256 },
    { 5, 0, 0, 76, 112, 256, 256 },
    { 6, 0, 0, 76, 112, 256, 256 },
    { 7, 0, 0, 76, 112, 256, 256 },
    { 8, 0, 0, 76, 112, 256, 256 },
    { 9, 0, 0, 76, 112, 256, 256 },
    { 10, 0, 0, 76, 112, 256, 256 },
    { 11, 0, 0, 76, 112, 256, 256 },
    { 12, 0, 0, 76, 112, 256, 256 },
    { 13, 0, 0, 76, 112, 256, 256 },
    { 14, 0, 0, 76, 112, 256, 256 },
    { 16, 0, 0, 76, 112, 256, 256 },
    { 15, 0, 0, 76, 112, 256, 256 },
    { 17, 0, 0, 76, 112, 256, 256 },
    { 18, 0, 0, 76, 112, 256, 256 },
    { 19, 0, 0, 76, 112, 256, 256 },
    { 20, 0, 0, 76, 112, 256, 256 },
    { 21, 0, 0, 76, 112, 256, 256 },
    { 22, 0, 0, 76, 112, 256, 256 },
    { 23, 0, 0, 76, 112, 256, 256 },
    { 24, 0, 0, 76, 112, 256, 256 },
    { 25, 0, 0, 76, 112, 256, 256 },
    { 26, 0, 0, 76, 112, 256, 256 },
    { 27, 0, 0, 76, 112, 256, 256 },
    { 28, 0, 0, 76, 112, 256, 256 },
    { 29, 0, 0, 76, 112, 256, 256 },
    { 30, 0, 0, 76, 112, 256, 256 },
    { 0, 0, 0, 0, 0, 0, 0 },
};
MenuFont gCostumeFonts[32] = {
    { 37, 0, 0, 256, 256 },
    { 38, 0, 0, 256, 256 },
    { 39, 0, 0, 256, 256 },
    { 40, 0, 0, 256, 256 },
    { 41, 0, 0, 256, 256 },
    { 42, 0, 0, 256, 256 },
    { 43, 0, 0, 256, 256 },
    { 44, 0, 0, 256, 256 },
    { 45, 0, 0, 256, 256 },
    { 46, 0, 0, 256, 256 },
    { 47, 0, 0, 256, 256 },
    { 48, 0, 0, 256, 256 },
    { 49, 0, 0, 256, 256 },
    { 50, 0, 0, 256, 256 },
    { 51, 0, 0, 256, 256 },
    { 53, 0, 0, 256, 256 },
    { 52, 0, 0, 256, 256 },
    { 54, 0, 0, 256, 256 },
    { 55, 0, 0, 256, 256 },
    { 56, 0, 0, 256, 256 },
    { 57, 0, 0, 256, 256 },
    { 58, 0, 0, 256, 256 },
    { 59, 0, 0, 256, 256 },
    { 60, 0, 0, 256, 256 },
    { 61, 0, 0, 256, 256 },
    { 62, 0, 0, 256, 256 },
    { 63, 0, 0, 256, 256 },
    { 64, 0, 0, 256, 256 },
    { 65, 0, 0, 256, 256 },
    { 66, 0, 0, 256, 256 },
    { 67, 0, 0, 256, 256 },
    { 0, 0, 0, 0, 0 },
};
extern char *gSameTypeWarning[];

/* Draws the COLLECTION's "Obtain it?" window: the entry's description, its price in points, Yes and No with the cursor.
   When the player is short of points, the "Not enough points" box too. dispatch_collection_purchase_dialogue calls it
   every frame the window is up.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void draw_collection_purchase_yes_no_price(MenuState *m) {
#ifdef VERSION_F1_PAL
    char **text = Collection_GetText();
#endif
    MenuText t;
    char tmp[256];
    char **line;
    s32 cost;
    s16 y;
    s16 x;
    RecordEntry *list;

    switch ((u8)m->unk35) {
    case 1:
        draw_collection_layout_sprites(&gCollectionLayout[48], gCollectionFonts, 9, -1);
        break;
    case 2:
        draw_collection_layout_sprites(&gCollectionLayout[48], gCollectionFonts, 9, -1);
        t = gCollectionLayout[63];
        if (m->unk5) {
            t.x += 0x80;
        }
        draw_collection_layout_sprites(&t, gCollectionFonts, 1, -1);
        create_text_message_unless_suppressed(0, 0x80, 0xE8, 1, 0x14, COLLECTION_TEXT(6));
        create_text_message_unless_suppressed(0, 0xEE, 0xFC, 1, 0x14, COLLECTION_TEXT(3));
        create_text_message_unless_suppressed(0, 0x16E, 0xFC, 1, 0x14, COLLECTION_TEXT(4));
        list = gRecordLists[m->list];
        for (line = gEntryDescriptions[list[m->pick].bit], y = 0xA8; *line != NULL; line++, y += 0x14) {
            strcpy(gNumberText, gColourTags[0]);
            strcat(gNumberText + 4, *line);
            create_text_message_unless_suppressed(0, 0x78, y, 1, 0x14, gNumberText);
        }
        create_text_message_unless_suppressed(0, 0x1E0, 0xA8, 1, 0x14, COLLECTION_TEXT(13));
        cost = list[m->pick].cost;
        x = 0x1CC;
        if (cost <= 0) {
            cost = 0;
        }
        gNumberText[0] = 0;
        do {
            strcpy(tmp, gNumberText);
            strcpy(gNumberText, gCollectionDigits[(s16)(cost % 10)]);
            strcat(gNumberText, tmp);
            x -= JP_PAL_F1(0x14, 0xA);
            cost /= 10;
        } while (cost > 0);
        strcpy(tmp, gNumberText);
        strcpy(gNumberText, gColourTags[0]);
        strcat(gNumberText, tmp);
        create_text_message_unless_suppressed(0, x, 0xA8, 0, 0x14, gNumberText);
        break;
    }
    if (m->shortOfPoints) {
        draw_collection_layout_sprites(&gCollectionLayout[57], gCollectionFonts, 6, -1);
        create_text_message_unless_suppressed(0, JP_US_PAL_F1(JP_US(0x148, 0x12A), 0x12A, 0x10C), 0x114, 1, 0x14,
                                              COLLECTION_TEXT(1));
    }
}

/* COLLECTION screen 5, drawn: the window with the costume's picture and its description lines, and the warning lines
   for a costume of the same type. Runs every frame while that window is up.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void draw_collection_costume_preview(MenuState *m) {
    char **line;
    s16 y;

    switch ((u8)m->unk35) {
    case 1:
        draw_collection_layout_sprites(&gCollectionLayout[64], gCollectionFonts, 0xB, -1);
        draw_collection_layout_sprites(&gCollectionLayout[129], gCollectionFonts, 1, -1);
        draw_collection_layout_sprites(&gCostumePictures[m->pick], gCostumeFonts, 1, -1);
        break;
    case 2:
        draw_collection_layout_sprites(&gCollectionLayout[64], gCollectionFonts, 0xB, -1);
        draw_collection_layout_sprites(&gCollectionLayout[129], gCollectionFonts, 1, -1);
        draw_collection_layout_sprites(&gCostumePictures[m->pick], gCostumeFonts, 1, -1);
        for (line = gCostumeCaptions[m->pick], y = 0x74; *line != NULL; line++, y += 0x14) {
            create_text_message_unless_suppressed(0, 0x158, y, 1, 0x14, *line);
        }
        for (line = gCostumeNotes[m->pick], y = 0xEA; *line != NULL; line++, y += 0x14) {
            create_text_message_unless_suppressed(0, 0x158, y, 1, 0x14, *line);
        }
        for (line = COSTUME_NOTE, y = 0x138; *line != NULL; line++, y += 0x14) {
            create_text_message_unless_suppressed(0, 0x158, y, 1, 0x14, *line);
        }
        break;
    }
}

/* Draws the sound player's window: up to four lines from the first shown, each with its name and the track chosen, the
   chosen line glowing red, the scroll bar, and the help lines (play, close the window).
   Runs every frame while the sound player is open.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void draw_collection_sound_browser_track_rows(MenuState *m) {
    RecordLine *r;
    s16 total;
    MenuText t;
    u16 i;
    s16 n;
    char num[256];
    s16 x;
    s32 y;
    s8 k;
#ifdef VERSION_F1_PAL
    char **text;
#endif

    switch ((u8)m->unk35) {
    case 1:
        draw_collection_layout_sprites(&gCollectionLayout[88], gCollectionFonts, 0xB, -1);
        break;
    case 2:
        draw_collection_layout_sprites(&gCollectionLayout[88], gCollectionFonts, 3, -1);
        if (m->unlit == 0) {
            t = gCollectionLayout[105];
            t.y += (s16)((m->cursor - m->first) * 24);
            MenuText_DrawGradientBoxes(&t, gCollectionFonts, 1, 0, 0xFFFF0000, 0, 0xFFFF0000);
            t = gCollectionLayout[125];
            t.y += (s16)((m->cursor - m->first) * 24);
            MenuText_DrawGradientBoxes(&t, gCollectionFonts, 1, 0xFFFF0000, 0, 0xFFFF0000, 0);
        }
        draw_collection_layout_sprites(&gCollectionLayout[91], gCollectionFonts, 8, -1);
        total = m->lines - 4;
        if (total < 0) {
            total = 0;
        }
        draw_collection_segmented_scrollbar(m, 0x204, 0xB8, 7, total, m->first, 0x38);
        for (i = 0; i < 4; i++) {
            k = m->first + i;
            if (k >= m->lines) {
                break;
            }
#ifdef VERSION_F1_PAL
            /* the third language's names are longer */
            if (gOptions.language == 3) {
                r = &gSoundRows[k];
                y = i * 24 + 0xA9;
                create_text_message_unless_suppressed(0, 0x90, y, 1, 0x14, Sound_GetTrackNames()[(s16)r->id]);
            } else {
                r = &gSoundRows[k];
                y = i * 24 + 0xA9;
                create_text_message_unless_suppressed(0, 0xAE, y, 1, 0x14, Sound_GetTrackNames()[(s16)r->id]);
            }
#else
            r = &gSoundRows[k];
            y = i * 24 + 0xA9;
            create_text_message_unless_suppressed(0, 0xAE, y, 1, 0x14, gSoundNames[(s16)r->id]);
#endif
            n = r->unk2;
            x = 0x1AA;
            if (n < 0) {
                n = 0;
            }
            n++;
            gNumberText[0] = 0;
            do {
                strcpy(num, gNumberText);
                strcpy(gNumberText, gCollectionDigits[(s16)(n % 10)]);
                strcat(gNumberText, num);
                x -= JP_PAL_F1(0x14, 0xA);
                n /= 10;
            } while (n > 0);
            strcpy(num, gNumberText);
            strcpy(gNumberText, gCountColourTag[0]);
            strcat(gNumberText, num);
            create_text_message_unless_suppressed(0, x, y, 0, 0x14, gNumberText);
        }
        draw_collection_layout_sprites(COLLECTION_PROMPTS(110), gCollectionFonts, 4, -1);
#ifdef VERSION_F1_PAL
        text = Collection_GetText();
#endif
        create_text_message_unless_suppressed(0, 0x98, 0x108, 1, 0x12, COLLECTION_TEXT(7));
        create_text_message_unless_suppressed(0, JP_US_PAL_F1(0x128, 0x120, 0x134), 0x108, 1, 0x12, COLLECTION_TEXT(8));
        create_text_message_unless_suppressed(0, JP_WEST(0xBC, 0xB0), 0x118, 1, 0x12, COLLECTION_TEXT(18));
        create_text_message_unless_suppressed(0, JP_WEST(0x154, 0xA4), 0x118, 1, 0x12, COLLECTION_TEXT(10));
        break;
    }
}

/* The same for the second set of pages. */
s32 Records_FormatNetworkPlay(void);
s32 format_network_play_battle(void);
s32 format_network_play_scenario_clear(void);
s32 format_network_play_special_records(void);
s32 format_network_play_special_item(void);

/* Writes network play records page `kind` (0 basic, 1 battle and teamwork, 2 scenario, 3 special, 4 SP items) and sizes
   the scroll bar: 13 lines fit on screen; the bar is 200 dots long in all.
   Runs when the player opens or changes a page.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void build_network_play_record_page(MenuList *l, s32 kind) {
    s32 n;
    f32 r;

    switch (kind) {
    case 0:
        n = Records_FormatNetworkPlay();
        break;
    case 1:
        n = format_network_play_battle();
        break;
    case 2:
        n = format_network_play_scenario_clear();
        break;
    case 3:
        n = format_network_play_special_records();
        break;
    case 4:
        n = format_network_play_special_item();
        break;
    }
    if (n <= 13) {
        r = 0.0f;
    } else {
        r = 13.0f / n;
    }
    if (n - 13 <= 0) {
        l->bar = 200.0f;
        l->step = 0.0f;
    } else {
        l->bar = 200.0f * r;
        l->step = (200.0f - l->bar) / ((f32)(n - 1) - 12.0f);
    }
    l->lines = (s16)n;
}


#define RECORDS (&gDemoWork->records)

/* Main menu entry 3, the records screen (the player's play records from the memory card), one frame at a time.

   What the player sees: first a small menu of record kinds (single play, network play). Choosing one opens its
   page: a long list of the player's numbers (times, counts) in five categories. The player flips between the
   categories and scrolls the list, then goes back.
   When the game runs it: every frame while the Records screen is open.
   In: w, the title's task; pressed, the buttons that went down this frame; held, the buttons that repeat
   while held. Each button has its own on/off mark inside the number; the code checks one with "& CTRL_...".
   Out: nothing.

   The steps (RECORDS->step):
     0  the first frame; runs straight on into step 1
     1  the menu of record kinds
     2  the single play page
     3  the network play page (the same controls as step 2, with its own list)
     4  a third page that only goes back. The menu's cursor stops at kind 1, so the player cannot reach kind 2 or
        this step.
   The sounds (request_bank_twelve_sound_by_event): 1 is "back", 2 is "cursor", 4 is "confirm".
   The five categories: basic data, battle and teamwork, scenario play, special data, SP items. File 2's screen is
   Records_RunScreenF2 (collection_f2.c), which has two lists and no categories.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Records_RunScreen(DemoTask *w, u16 pressed, u16 held) {
    s32 pad;
    u8 *step = &RECORDS->step;

    switch (*step) {
    case 0:
        /* Step 0: nothing to set up. Go to step 1 in this same frame. */
        (*step)++;
#ifdef VERSION_F1_PAL
        /* The PAL disc has single-play records only, so it opens them without asking which. */
        RECORDS->page = 0;
        RECORDS->scroll = 0;
        RECORDS->step = 2;
        build_single_play_record_page((MenuList *)D_0023BE40, RECORDS->page);
        break;
#endif
        /* falls through */
    case 1:
        /* Step 1: the menu of record kinds. RECORDS->kind is the row the cursor is on. */
        if (pressed & PAD_BACK) {
            /* Cancel: back to the title's main menu, with the back sound. */
            request_bank_twelve_sound_by_event(1);
            set_active_font_no_shadow(0);
            return_to_main_menu(w);
            break;
        }
        if (pressed & PAD_OK) {
            /* Confirm: open the chosen kind's page at its first category, scrolled to the top, with the confirm
               sound. Each kind has a step of its own and builds its list of lines now. */
            request_bank_twelve_sound_by_event(4);
            RECORDS->page = 0;
            RECORDS->scroll = 0;
            switch (RECORDS->kind) {
            case 0:
                RECORDS->step = 2;
                build_single_play_record_page(&gDemoWork->list, RECORDS->page);
                break;
            case 1:
                RECORDS->step = 3;
                build_network_play_record_page(&gDemoWork->list, RECORDS->page);
                break;
            case 2:
                RECORDS->step = 4;
                build_single_play_record_page(&gDemoWork->list, RECORDS->page);
                break;
            }
        } else if ((held & CTRL_MENU_UP) && RECORDS->kind != 0) {
            /* Up: the cursor moves to the row above, with the cursor sound. It stops at the top row. */
            RECORDS->kind--;
            request_bank_twelve_sound_by_event(2);
        } else if ((held & CTRL_MENU_DOWN) && RECORDS->kind != 1) {
            /* Down: the row below. It stops at the second row. */
            request_bank_twelve_sound_by_event(2);
            RECORDS->kind++;
        }
        /* Draw the menu. */
        RecordsMenu_Draw(gDemoWork);
        break;
    case 2:
        /* Step 2: the single play page. RECORDS->page is the category on show (0 to 4) and RECORDS->scroll is the
           first line shown; a screenful is 13 lines. */
        if (pressed & PAD_BACK) {
#ifdef VERSION_F1_PAL
            request_bank_twelve_sound_by_event(1);
            set_active_font_no_shadow(0);
            return_to_main_menu(w);
            break;
#else
            /* Cancel: back to the menu of kinds, with the back sound. */
            *step = 1;
            request_bank_twelve_sound_by_event(1);
#endif
        }
        if (pressed & CTRL_MENU_NEXT_PAGE) {
            /* Next category (after the fifth comes the first again): build its lines and show them from the top. */
            request_bank_twelve_sound_by_event(2);
            RECORDS->page++;
            if (RECORDS->page >= 5) {
                RECORDS->page = 0;
            }
            build_single_play_record_page(&gDemoWork->list, RECORDS->page);
            RECORDS->scroll = 0;
        } else if (pressed & CTRL_MENU_PREV_PAGE) {
            /* Previous category (before the first comes the fifth). */
            request_bank_twelve_sound_by_event(2);
            if (RECORDS->page == 0) {
                RECORDS->page = 4;
            } else {
                RECORDS->page--;
            }
            build_single_play_record_page(&gDemoWork->list, RECORDS->page);
            RECORDS->scroll = 0;
        } else {
            /* Up or down, pressed or held: scroll one line, stopping at the top and when the last line is at the
               bottom of the 13 shown. The test is "not equal", so on a page shorter than 13 lines
               it would never stop. */
            pad = pressed | held;
            if ((pad & CTRL_MENU_UP) && RECORDS->scroll != 0) {
                request_bank_twelve_sound_by_event(2);
                RECORDS->scroll--;
            } else if ((pad & CTRL_MENU_DOWN) && RECORDS->scroll + 13 != RECORDS->lines) {
                request_bank_twelve_sound_by_event(2);
                RECORDS->scroll++;
            }
        }
        /* Draw the page (RecordsPage_Draw draws the records page). */
        RecordsPage_Draw(gDemoWork);
        break;
    case 3:
        /* Step 3: the network play page. The same as step 2, but its lines come from
           build_network_play_record_page. */
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            RECORDS->step = 1;
        }
        if (pressed & CTRL_MENU_NEXT_PAGE) {
            request_bank_twelve_sound_by_event(2);
            RECORDS->page++;
            if (RECORDS->page >= 5) {
                RECORDS->page = 0;
            }
            build_network_play_record_page(&gDemoWork->list, RECORDS->page);
            RECORDS->scroll = 0;
        } else if (pressed & CTRL_MENU_PREV_PAGE) {
            request_bank_twelve_sound_by_event(2);
            if (RECORDS->page == 0) {
                RECORDS->page = 4;
            } else {
                RECORDS->page--;
            }
            build_network_play_record_page(&gDemoWork->list, RECORDS->page);
            RECORDS->scroll = 0;
        } else {
            pad = pressed | held;
            if ((pad & CTRL_MENU_UP) && RECORDS->scroll != 0) {
                request_bank_twelve_sound_by_event(2);
                RECORDS->scroll--;
            } else if ((pad & CTRL_MENU_DOWN) && RECORDS->scroll + 13 != RECORDS->lines) {
                request_bank_twelve_sound_by_event(2);
                RECORDS->scroll++;
            }
        }
        RecordsPage_Draw(gDemoWork);
        break;
    case 4:
        /* Step 4 (not reachable, see above): a page that is only drawn. Cancel goes back to the menu, without a
           sound. */
        if (pressed & PAD_BACK) {
            *step = 1;
        }
        RecordsPage_Draw(gDemoWork);
        break;
    }
}

/* An "Obtain it?" step: opens the window (its cover goes from solid to clear), then goes to the next step.
   Runs every frame while the window opens.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void open_collection_purchase_modal_animation(MenuState *m) {
    if (m->sub == 0) {
        m->sub++;
        ((MenuFade *)m)->state = 0;
    }
    if (animate_collection_modal_open_or_close((MenuFade *)m, 0)) {
        m->step++;
        m->sub = 0;
    }
}

/* The last "Obtain it?" step: closes the window (its cover goes from clear to solid), then back to the grid.
   Runs every frame while the window closes.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void close_collection_purchase_modal(MenuState *m) {
    if (m->sub == 0) {
        m->sub++;
        ((MenuFade *)m)->state = 0;
    }
    if (animate_collection_modal_open_or_close((MenuFade *)m, 1)) {
        return_collection_to_interactive((u8 *)m);
    }
}

MenuText gGridHelpButtons[3] __attribute__((aligned(4))) = {
    { 73, 0, 0, 160, 424, 32, 16 },
    { 70, 0, 0, 336, 424, 16, 16 },
    { 71, 0, 0, 416, 424, 16, 16 },
};

/* Draws the COLLECTION grid's help line: three button pictures and their three words.
   Runs every frame while the grid is up.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void draw_collection_catalogue_navigation(MenuState *m) {
#ifdef VERSION_F1_PAL
    char **text;
#endif
    draw_collection_layout_sprites(gGridHelpButtons, gCollectionFonts, 3, -1);
#ifdef VERSION_F1_PAL
    text = Collection_GetText();
#endif
    create_text_message_unless_suppressed(0, JP_US_PAL_F1(0xC8, 0xC0, 0x82), JP_WEST(0x1A8, 0x1A0), 1, 0x12,
                                          COLLECTION_TEXT(15));
    create_text_message_unless_suppressed(0, JP_US_PAL_F1(0x160, 0x168, 0x15A), JP_WEST(0x1A8, 0x1A0), 1, 0x12,
                                          COLLECTION_TEXT(16));
    create_text_message_unless_suppressed(0, JP_US_PAL_F1(0x1B8, 0x1BE, 0x1D4), JP_WEST(0x1A8, 0x1A0), 1, 0x12,
                                          COLLECTION_TEXT(17));
}

extern void (*gGridSteps[])(MenuState *m);
void draw_collection_grid_of_sixteen(MenuState *m);

/* COLLECTION screen 2, the grid: runs its step (gGridSteps), draws the screen, and, for an entry on sale or bought, its
   description, "(obtained)" when bought, and its price in points (at most 999,999). Runs every frame while the grid is
   up.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void update_collection_catalogue(MenuState *m) {
    char **line;
    RecordEntry *list;
    s16 y;
    s16 x;
    s32 cost;
    u16 i;
    s32 limit;
    char out[64];
    char tmp[64];

    gGridSteps[m->step](m);
    draw_collection_background_and_heading(m);
    draw_collection_grid_of_sixteen(m);
    draw_collection_reward_points_decimal((MenuNum *)m);
    draw_collection_catalogue_navigation(m);
    list = gRecordLists[m->list];
    line = gEntryDescriptions[list[m->pick].bit];
    if (!test_collection_entry_available_bit(list[m->pick].who, list[m->pick].bit)
            && !test_collection_entry_purchased_bit(list[m->pick].who, list[m->pick].bit)) {
        return;
    }
    for (y = 0x12C; *line != NULL; line++, y += 0x14) {
        create_text_message_unless_suppressed(0, 0x1C, y, 1, 0x14, *line);
    }
    if (test_collection_entry_purchased_bit(list[m->pick].who, list[m->pick].bit)) {
        create_text_message_unless_suppressed(0, JP_WEST(JP_US(0x124, 0x98), 0x98), JP_US(0x168, 0x178), 1, 0x14,
                                              COLLECTION_BOUGHT);
    }
    cost = list[m->pick].cost;
    for (limit = 1, i = 0; i < 6; i++) {
        limit *= 10;
    }
    if (!(cost < limit)) {
        cost = limit - 1;
    }
    out[0] = 0;
    x = 0x120;
    do {
        strcpy(tmp, out);
        strcpy(out, gCollectionDigits[cost % 10]);
        strcat(out, tmp);
        x -= JP_PAL_F1(0x14, 0xA);
        cost /= 10;
    } while (cost > 0);
    strcat(out, COLLECTION_UNIT);
    create_text_message_unless_suppressed(0, x, 0x12C, 1, 0x14, out);
}

s32 start_ADXT_archive_member(s32 n, s32 fid, s32 ptid);
void build_purchased_picture_page_counts(MenuState *m);
void step_purchased_picture_pages(MenuState *m, s32 up);
void draw_collection_grid_of_sixteen(MenuState *m);
void draw_collection_purchase_yes_no_price(MenuState *m);
void draw_record_page_fraction(MenuState *m);
void set_collection_entry_purchased_bit(s8 who, u16 bit);
void draw_collection_animated_modal_frame(MenuFade *f, u8 k);
static s32 test_collection_entry_purchased_bit(s8 who, u16 bit);

/* The COLLECTION, one frame: counts the cursor's timer down and runs the current screen. On screens 2 to 7 it restarts
   the menu's movie every 0x1A5E0 frames (108,000: an hour).

   Screens (m->screen): 0 start; 1 fade in; 2 the grid; 3 "Obtain it?"; 4 picture viewer; 5 costume; 6 movie player; 7
   sound player; 8 "Return to top menu?"; 9 leave.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void dispatch_collection_state(u8 *s) {
    MenuState *m = (MenuState *)s;

    tick_collection_cursor_blink_countdown(m);
    gCollectionScreens[m->screen](s);
    if (m->screen >= 2 && m->screen < 8) {
        if (m->music) {
            m->frames++;
            if (!m->paused) {
                if (m->frames >= 0x1A5E0) {
                    Movie_StopAndDestroy();
                    m->paused = 1;
                }
            } else if (m->frames >= 0x1A5EA) {
                Movie_StartOptionsLoop();
                m->frames = 0;
                m->paused = 0;
            }
        } else {
            m->frames = 0;
            m->paused = 0;
        }
    }
}

/* COLLECTION screen 0: takes the player's points from the save, clears the marks of the loaded voice archives
   (clear_voice_archive_slot_bytes), starts the menu music, the message drawing and the movie, fades in, and waits 30
   frames, 1 second (screen 1). Runs once, when the COLLECTION opens.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void initialize_collection_menu_points(MenuState *m) {
    m->screen++;
    m->wait = 30;
    m->bought = 0;
    m->value = gSystemSave.value;
    clear_voice_archive_slot_bytes();
    start_ADXT_archive_member(0, 0x43, 0);
    start_message_queue();
    AreaFade_Start(8);
    Movie_StartOptionsLoop();
    m->music = 1;
    m->frames = 0;
}

/* COLLECTION screen 1: draws the grid while the 30 frames (1 second) of the fade in run, then goes to the grid (screen
   2). Runs every frame of that fade.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void advance_collection_opening_delay(MenuState *m) {
    if (--m->wait <= 0) {
        m->screen++;
    }
    draw_collection_background_and_heading(m);
    draw_collection_grid_of_sixteen(m);
    draw_collection_reward_points_decimal((MenuNum *)m);
    AreaFade_Start(8);
}

/* COLLECTION screen 3, "Obtain it?": runs its step (gObtainSteps: wait, open, the question, pay, short of points,
   close) and draws the grid with the window over it. Runs every frame while the question is up.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void dispatch_collection_purchase_dialogue(MenuState *m) {
    gObtainSteps[m->step](m);
    draw_collection_background_and_heading(m);
    draw_collection_grid_of_sixteen(m);
    draw_collection_reward_points_decimal((MenuNum *)m);
    if (m->step >= 2) {
        draw_collection_purchase_yes_no_price(m);
        draw_collection_animated_modal_frame((MenuFade *)m, 0);
    }
}

/* An "Obtain it?" step: the points count down by m->rate a frame (O skips to the end) to what is left after paying.
   Then the entry is marked as bought, and the window closes.
   Runs every frame while the points count down.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void animate_collection_points_deduction(MenuState *m) {
    RecordEntry *e;

    if ((m->value -= m->rate) <= m->low || (gMenuPad.pressed & PAD_OK)) {
        m->step = 6;
        m->wait = 10;
        gSystemSave.value = m->low;
        m->value = m->low;
        /* The bought entry. Code note: its place is worked out with whole numbers, as in the original. */
        e = (RecordEntry *)((s32)gRecordLists[m->list] + m->pick * (s32)sizeof(RecordEntry));
        set_collection_entry_purchased_bit(e->who, e->bit);
        m->bought = 1;
    }
    request_bank_twelve_sound_by_event(3);
}

void draw_collection_grid_of_sixteen(MenuState *m);
void draw_collection_costume_preview(MenuState *m);
u8 animate_collection_modal_open_or_close(MenuFade *f, s32 in);

/* An "Obtain it?" step, the question: left and right move between Yes and No. Yes with enough points pays (the count
   down's speed is the price / 37 a frame, at least 7, and 2 more when it ends in 0 or 1); without enough, "Not enough
   points" shows for 30 frames (1 second). No or X closes the window. Runs every frame while the question is up.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void handle_collection_purchase_yes_no(MenuState *m) {
    if (gMenuPad.pressed & 0xC) {
        m->unk5 ^= 1;
        request_bank_twelve_sound_by_event(0);
    }
    if (gMenuPad.pressed & PAD_OK) {
        if (m->unk5 == 0) {
            RecordEntry *list = gRecordLists[m->list];

            if (m->value >= list[m->pick].cost) {
                m->step++;
                m->low = gSystemSave.value - list[m->pick].cost;
                m->value = gSystemSave.value;
                m->rate = list[m->pick].cost / 37;
                if (m->rate < 7) {
                    m->rate = 7;
                } else if (m->rate % 10 < 2) {
                    m->rate += 2;
                }
                request_bank_twelve_sound_by_event(1);
            } else {
                m->step += 2;
                m->wait = JP_PAL_F1(30, 45);
                m->shortOfPoints = 1;
                request_bank_twelve_sound_by_event(8);
            }
        } else {
            m->step = 6;
            m->sub = 0;
            m->wait = 5;
            request_bank_twelve_sound_by_event(7);
        }
    } else if (gMenuPad.pressed & PAD_BACK) {
        m->step = 6;
        m->sub = 0;
        m->wait = 5;
        request_bank_twelve_sound_by_event(7);
    }
}

/* COLLECTION screen 5, a costume bought: opens a window with its picture and description, waits for X, closes it. Runs
   every frame while it is open.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void run_collection_costume_information_modal(MenuState *m) {
    switch (m->step) {
    case 0:
        m->step++;
        m->wait = 5;
        m->unk30[3] = 0;
        break;
    case 1:
        if (--m->wait <= 0) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 2:
        if (m->sub == 0) {
            m->sub++;
            m->unk30[0] = 0;
        }
        if (animate_collection_modal_open_or_close((MenuFade *)m, 0)) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 3:
        if (gMenuPad.pressed & PAD_BACK) {
            m->step++;
            m->sub = 0;
            m->wait = 5;
            request_bank_twelve_sound_by_event(7);
        }
        break;
    case 4:
        if (--m->wait <= 0) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 5:
        if (m->sub == 0) {
            m->sub++;
            m->unk30[0] = 0;
        }
        if (animate_collection_modal_open_or_close((MenuFade *)m, 1)) {
            return_collection_to_interactive((u8 *)m);
        }
        break;
    }
    draw_collection_background_and_heading(m);
    draw_collection_grid_of_sixteen(m);
    draw_collection_reward_points_decimal((MenuNum *)m);
    draw_collection_costume_preview(m);
    draw_collection_animated_modal_frame((MenuFade *)m, 2);
}

void run_collection_prerecorded_movie(MenuState *m);
void draw_collection_grid_of_sixteen(MenuState *m);
void build_purchased_movie_groups(MenuState *m);
void draw_collection_movie_group_or_clip_list(MenuState *m);
void draw_collection_return(MenuState *m);
void draw_collection_animated_modal_frame(MenuFade *f, u8 k);
u8 animate_collection_modal_open_or_close(MenuFade *f, s32 in);
s32 start_ADXT_archive_member(s32 n, s32 fid, s32 ptid);

char *gMovieGroupNames[8] = {
    "<p1>\203I\201[\203v\203j\203\223\203O", "<p1>\224\255\201@\201@\220\266",
    "<p1>\227\353\201@\201@\211\272", "<p1>\221\203\201@\201@\214A",
    "<p1>\215\226\201@\201@\211\212", "<p1>\214\210\201@\201@\210\323",
    "<p1>\203G\203s\203\215\201[\203O", 0,
};
extern char *gMovieNames[];      /* per record in a group: its name */
void draw_collection_segmented_scrollbar(void *w, s16 x, s16 y, s16 shown, s16 total, s16 pos, s16 height);
void MenuText_DrawGradientBoxes(MenuText *t, MenuFont *unused, s32 n, u32 c0, u32 c1, u32 c2, u32 c3);

/* Draws the movie player's window: while choosing a scenario (steps 3 and 10), four scenario names with the cursor and
   scroll bar; while choosing a movie (step 8), four of that scenario's movies. Help lines below.
   run_collection_purchased_movie_group calls it every frame the window is up.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void draw_collection_movie_group_or_clip_list(MenuState *m) {
    MenuText t;
    s16 total;
    s32 from;
    u16 i;
    s32 first;
    u16 k;
    s32 id;
    s32 n;
#ifdef VERSION_F1_PAL
    char **text;
#endif

    switch ((u8)m->unk35) {
    case 1:
        draw_collection_layout_sprites(&gCollectionLayout[99], gCollectionFonts, 3, -1);
        break;
    case 2:
        draw_collection_layout_sprites(&gCollectionLayout[99], gCollectionFonts, 3, -1);
        if (m->step == 3 || m->step == 0xA) {
            total = m->groupCount - 4;
            if (total < 0) {
                total = 0;
            }
            draw_collection_segmented_scrollbar(m, 0x204, 0xB8, 7, total, m->firstGroup, 0x38);
            first = m->firstGroup;
            for (i = 0; i < 4; i++) {
                id = gMovieGroups[first + i].id;
                if (id == -1) {
                    break;
                }
                create_text_message_unless_suppressed(0, 0x12E, i * 24 + 0xA8, 1, 0x14, MOVIE_GROUP_NAMES[(s16)id]);
            }
            t = gCollectionLayout[105];
            t.y += (s16)((m->movieGroup - m->firstGroup) * 24);
            MenuText_DrawGradientBoxes(&t, gCollectionFonts, 1, 0, 0xFFFF0000, 0, 0xFFFF0000);
            t = gCollectionLayout[125];
            t.y += (s16)((m->movieGroup - m->firstGroup) * 24);
            MenuText_DrawGradientBoxes(&t, gCollectionFonts, 1, 0xFFFF0000, 0, 0xFFFF0000, 0);
            draw_collection_layout_sprites(COLLECTION_PROMPTS(106), gCollectionFonts, 2, -1);
#ifdef VERSION_F1_PAL
            text = Collection_GetText();
#endif
            create_text_message_unless_suppressed(0, 0x98, 0x108, 1, 0x14, COLLECTION_TEXT(11));
            create_text_message_unless_suppressed(0, JP_US_PAL_F1(0x128, 0x120, 0x98), JP_PAL_F1(0x108, 0x118), 1,
                                                  0x14, COLLECTION_TEXT(8));
        } else if (m->step == 8) {
            total = gMovieGroupLists[m->movieGroup].n - 4;
            if (total < 0) {
                total = 0;
            }
            draw_collection_segmented_scrollbar(m, 0x204, 0xB8, 7, total, m->firstMovie, 0x38);
            from = m->firstMovie;
            for (k = 0; k < 4; k++) {
                n = from + k;
                if (!(n < gMovieGroups[m->movieGroup].count)) {
                    break;
                }
#ifdef VERSION_F1_PAL
                id = gMovieGroups[m->movieGroup].line[n];
                create_text_message_unless_suppressed(0, 0x100, k * 24 + 0xA8, 1, 0x14, MOVIE_NAMES[(s16)id]);
#else
                create_text_message_unless_suppressed(0, 0x100, k * 24
                        + 0xA8, 1, 0x14, MOVIE_NAMES[gMovieGroups[m->movieGroup].line[n]]);
#endif
            }
            t = gCollectionLayout[105];
            t.y += (s16)((m->groupMovie - m->firstMovie) * 24);
            MenuText_DrawGradientBoxes(&t, gCollectionFonts, 1, 0, 0xFFFF0000, 0, 0xFFFF0000);
            t = gCollectionLayout[125];
            t.y += (s16)((m->groupMovie - m->firstMovie) * 24);
            MenuText_DrawGradientBoxes(&t, gCollectionFonts, 1, 0xFFFF0000, 0, 0xFFFF0000, 0);
            draw_collection_layout_sprites(COLLECTION_PROMPTS(108), gCollectionFonts, 4, -1);
#ifdef VERSION_F1_PAL
            text = Collection_GetText();
#endif
            create_text_message_unless_suppressed(0, 0x98, 0x108, 1, 0x12, COLLECTION_TEXT(7));
            create_text_message_unless_suppressed(0, JP_US_PAL_F1(0x128, 0x120, 0x134), 0x108, 1, 0x12,
                                                  COLLECTION_TEXT(12));
            create_text_message_unless_suppressed(0, JP_WEST(0xE0, 0xB0), 0x118, 1, 0x12, COLLECTION_TEXT(9));
            create_text_message_unless_suppressed(0, JP_WEST(0x154, 0xA4), 0x118, 1, 0x12,
                                                  COLLECTION_TEXT(JP_PAL_F1(10, 19)));
        }
        break;
    }
}

/* COLLECTION screen 6, the movie player: the movies bought, grouped by scenario (opening, Outbreak, Below Freezing
   Point, The Hive, Hellfire, Decisions Decisions, epilogue). The window opens on the movie list of the scenario chosen
   (step 8): up and down move, O plays the movie (run_collection_prerecorded_movie), X goes to the scenario list (step
   3). There O opens that scenario's movies and X closes the window. Runs every frame while it is open.

   Steps: 0 build the lists; 1 wait 5 frames; 2 open the window; 3 the scenario list; 8 the movie list; 9 play the
   movie; 10 wait 5 frames; 11 close the window (and put the menu's music back after a movie played).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void run_collection_purchased_movie_group(MenuState *m) {
    s32 pad;

    switch (m->step) {
    case 0:
        /* Step 0: build the lists of movies bought; wait 5 frames. */
        m->step++;
        m->sub = 0;
        m->wait = 5;
        m->unk30[3] = 0;
        m->unk30[4] = 0;
        build_purchased_movie_groups(m);
        break;
    case 1:
        /* Step 1: the wait. */
        if (--m->wait <= 0) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 2:
        if (m->sub == 0) {
            m->sub++;
            m->unk30[0] = 0;
        }
        /* Step 2: open the window, then go to the movie list. */
        if (animate_collection_modal_open_or_close((MenuFade *)m, 0)) {
            m->step = 8;
            m->sub = 0;
        }
        break;
    case 3:
        /* Step 3: the scenario list. Up and down move (keeping four rows in view); O opens its movies, X closes. */
        pad = gMenuPad.pressed | gMenuPad.repeat;
        if (pad & 1) {
            if (m->movieGroup > 0) {
                m->movieGroup--;
                request_bank_twelve_sound_by_event(0);
            } else {
                m->movieGroup = 0;
            }
            if (m->firstGroup > m->movieGroup) {
                if (--m->firstGroup < 0) {
                    m->firstGroup = 0;
                }
            }
        } else if (pad & 2) {
            if (m->movieGroup < m->groupCount - 1) {
                m->movieGroup++;
                request_bank_twelve_sound_by_event(0);
            } else {
                m->movieGroup = m->groupCount - 1;
            }
            if (m->firstGroup + 4 <= m->movieGroup) {
                m->firstGroup++;
            }
        }
        if (gMenuPad.pressed & PAD_OK) {
            m->step = 8;
            m->firstMovie = 0;
            m->groupMovie = 0;
            request_bank_twelve_sound_by_event(1);
        } else if (gMenuPad.pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(7);
            m->step = 10;
            m->sub = 0;
            m->wait = 5;
        }
        break;
    case 8:
        /* Step 8: the movie list. Up and down move; O plays the movie, X goes to the scenario list. */
        pad = gMenuPad.pressed | gMenuPad.repeat;
        if (pad & 1) {
            if (m->groupMovie > 0) {
                m->groupMovie--;
                request_bank_twelve_sound_by_event(0);
            } else {
                m->groupMovie = 0;
            }
            if (m->firstMovie > m->groupMovie) {
                if (--m->firstMovie < 0) {
                    m->firstMovie = 0;
                }
            }
        } else if (pad & 2) {
            if (m->groupMovie < gMovieGroupLists[m->movieGroup].n - 1) {
                m->groupMovie++;
                request_bank_twelve_sound_by_event(0);
            } else {
                m->groupMovie = gMovieGroupLists[m->movieGroup].n - 1;
            }
            if (m->firstMovie + 4 <= m->groupMovie) {
                m->firstMovie++;
            }
        }
        if (gMenuPad.pressed & PAD_OK) {
            m->step++;
            m->sub = 0;
            m->unk30[4] = 1;
            request_bank_twelve_sound_by_event(1);
        } else if (gMenuPad.pressed & PAD_BACK) {
            m->step = 3;
            m->sub = 0;
            request_bank_twelve_sound_by_event(7);
        }
        break;
    case 9:
        /* Step 9: play the movie. */
        run_collection_prerecorded_movie(m);
        break;
    case 10:
        /* Step 10: wait 5 frames. */
        if (--m->wait <= 0) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 11:
        /* Step 11: close the window; after a movie, start the menu's music again (file 67, 0x43). */
        if (m->sub == 0) {
            m->sub++;
            m->unk30[0] = 0;
        }
        if (animate_collection_modal_open_or_close((MenuFade *)m, 1)) {
            if (m->unk30[4] != 0) {
                start_ADXT_archive_member(0, 0x43, 0);
            }
            return_collection_to_interactive((u8 *)m);
        }
        break;
    }
    if (m->step != 9) {
        draw_collection_background_and_heading(m);
        draw_collection_grid_of_sixteen(m);
        draw_collection_reward_points_decimal((MenuNum *)m);
        draw_collection_movie_group_or_clip_list(m);
        draw_collection_animated_modal_frame((MenuFade *)m, 3);
    }
}

/* Plays the movie the player chose in the movie player: stops the menu's movie and music, starts the cut scene
   (DemoCut_Start), waits for it to start (150 frames, 5 seconds, at most) and to end (O or X stops it), then restarts
   the menu's movie and goes back to the list of movies.
   Runs every frame from the player's pick until the movie ends.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void run_collection_prerecorded_movie(MenuState *m) {
    s32 id = gMovieGroupLists[m->movieGroup].id[m->groupMovie];

    switch (m->sub) {
    case 0:
        /* Sub 0: stop the menu's music and movie; wait 10 frames. */
        stop_three_stream_channels();
        Movie_StopAndDestroy();
        m->music = 0;
        m->frames = 0;
        m->sub++;
        m->wait = 10;
        break;
    case 1:
        if (--m->wait == 0) {
            m->sub++;
        }
        break;
    case 2:
        /* Sub 2: start the cut scene; a missing one goes straight to the end. */
        if (DemoCut_Start(id) == -1) {
            m->sub = 6;
        } else {
            m->sub++;
            m->wait = 0;
        }
        break;
    case 3:
        /* Sub 3: wait for it to start; after 150 frames give up. */
        if (is_demo_stream_ready()) {
            m->sub++;
        } else {
            m->wait++;
            if (m->wait > 0x96) {
                Title_StopDemoMusicAndMovie();
                m->wait = 10;
                m->sub = 4;
            }
        }
        break;
    case 4:
        /* Sub 4: it plays until it ends or O or X is pressed. */
        if (is_demo_cutscene_done()) {
            m->wait = 10;
            m->sub++;
        } else if (gMenuPad.pressed & 0x30) {
            Title_StopDemoMusicAndMovie();
            m->wait = 10;
            m->sub++;
        }
        break;
    case 5:
        /* Sub 5: restart the menu's movie. */
        if (--m->wait == 0) {
            m->sub++;
            m->wait = 0x10;
            Movie_StartOptionsLoop();
            m->music = 1;
        }
        break;
    case 6:
        /* Sub 6: back to the list of movies (step 8). */
        if (--m->wait == 0) {
            gOptionsScenario[0] = 0xFFFF;
            m->step = 8;
            m->sub = 0;
        }
        break;
    }
}

/* COLLECTION screen 8, "Return to top menu?": a window with Yes and No (No chosen first). Yes fades everything out and
   leaves (screen 9); No or X closes the window.
   Runs every frame while the question is up.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void run_collection_exit_yes_no_modal(MenuState *m) {
    switch (m->step) {
    case 0:
        m->step++;
        m->sub = 0;
        m->unk5 = 1;
        m->wait = 5;
        break;
    case 1:
        if (--m->wait <= 0) {
            m->step++;
        }
        break;
    case 2:
        /* Step 2: open the window. */
        if (m->sub == 0) {
            m->sub++;
            m->unk30[0] = 0;
        }
        if (animate_collection_modal_open_or_close((MenuFade *)m, 0)) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 3:
        /* Step 3: the question. */
        if (gMenuPad.pressed & 0xC) {
            m->unk5 ^= 1;
            request_bank_twelve_sound_by_event(0);
        }
        if (gMenuPad.pressed & PAD_OK) {
            if (m->unk5 != 0) {
                m->step++;
                m->sub = 0;
                m->wait = 5;
                request_bank_twelve_sound_by_event(7);
            } else {
                m->step = 6;
                m->sub = 0;
                m->wait = 30;
                configure_stream_channel_level_ramp(0, 0, 10);
                request_bank_twelve_sound_by_event(1);
                AreaFade_Start(7);
            }
        } else if (gMenuPad.pressed & PAD_BACK) {
            m->step++;
            m->sub = 0;
            m->wait = 5;
            request_bank_twelve_sound_by_event(7);
        }
        break;
    case 4:
        if (--m->wait <= 0) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 5:
        /* Step 5: close the window, back to the grid. */
        if (m->sub == 0) {
            m->sub++;
            m->unk30[0] = 0;
        }
        if (animate_collection_modal_open_or_close((MenuFade *)m, 1)) {
            return_collection_to_interactive((u8 *)m);
        }
        break;
    case 6:
        /* Step 6: after 30 frames, close the movie and leave (screen 9). */
        if (--m->wait <= 0) {
            m->screen = 9;
            m->step = 0;
            m->sub = 0;
            Movie_StopAndDestroy();
        }
        break;
    }
    draw_collection_background_and_heading(m);
    draw_collection_grid_of_sixteen(m);
    draw_collection_reward_points_decimal((MenuNum *)m);
    draw_collection_return(m);
    draw_collection_animated_modal_frame((MenuFade *)m, 1);
}

/* COLLECTION screen 4, the picture viewer: shows the pictures bought, one page at a time. Right and left turn the page
   (running on to the next or the one before), X goes back to the grid. Runs every frame while it is open.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void run_collection_purchased_picture_viewer(MenuState *m) {
    switch (m->step) {
    case 0:
        m->step++;
        build_purchased_picture_page_counts(m);
        break;
    case 1:
        if (gMenuPad.pressed & 8) {
            request_bank_twelve_sound_by_event(4);
            step_purchased_picture_pages(m, 0);
        } else if (gMenuPad.pressed & 4) {
            request_bank_twelve_sound_by_event(4);
            step_purchased_picture_pages(m, 1);
        } else if (gMenuPad.pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(7);
            return_collection_to_interactive((u8 *)m);
        }
        break;
    }
    draw_record_page_fraction(m);
}

#ifdef VERSION_F1_PAL
/* The PAL save as far as these screens read it. */
typedef struct {
    u8 unk0[0x237C];
    u32 seen[8];            /* 0x237C: the records bought, one set for all characters */
    u32 unk239C;            /* 0x239C: the record page's money */
} PalSave;
#define PAL_SAVE ((PalSave *)&gSystemSave)
#endif

/* Marks COLLECTION entry `bit` as bought for save slot `who` (-1: for all three).
   Runs when the player buys an entry.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void set_collection_entry_purchased_bit(s8 who, u16 bit) {
#ifndef VERSION_F1_PAL
    u16 i;

#endif

    if (who == -1) {
#ifdef VERSION_F1_PAL
        PAL_SAVE->seen[(u32)bit >> 5] |= 1 << (bit & 0x1F);
#else
        for (i = 0; i < 3; i++) {
            gSystemSave.seen[i][(u32)bit >> 5] |= 1 << (bit & 0x1F);
        }
#endif
    } else {
        gSystemSaveSeen[who][bit / 32] |= 1 << (bit & 0x1F);
    }
}

RecordEntry gCollectionPictures[62] = {
    { 0, 0, 0xC, 500, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 0, { 0x00, 0x00 } },
    { 0, 0, 0xD, 500, { 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 1, { 0x00, 0x00 } },
    { 0, 0, 0xE, 1000, { 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 2, { 0x00, 0x00 } },
    { 0, 0, 0xF, 500, { 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 3, { 0x00, 0x00 } },
    { 0, 0, 0x10, 500, { 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 4, { 0x00, 0x00 } },
    { 0, 0, 0x11, 1000, { 0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 5, { 0x00, 0x00 } },
    { 0, 0, 0x12, 500, { 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 6, { 0x00, 0x00 } },
    { 0, 0, 0x13, 500, { 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 7, { 0x00, 0x00 } },
    { 0, 0, 0x14, 1000, { 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 8, { 0x00, 0x00 } },
    { 0, 0, 0x15, 500, { 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 9, { 0x00, 0x00 } },
    { 0, 0, 0x16, 500, { 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 10, { 0x00, 0x00 } },
    { 0, 0, 0x17, 1000, { 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 11, { 0x00, 0x00 } },
    { 0, 0, 0x18, 500, { 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 12, { 0x00, 0x00 } },
    { 0, 0, 0x19, 500, { 0x0D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 13, { 0x00, 0x00 } },
    { 0, 0, 0x1A, 1000, { 0x0E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 14, { 0x00, 0x00 } },
    { 0, 0, 0x1B, 500, { 0x0F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 15, { 0x00, 0x00 } },
    { 0, 0, 0x1C, 500, { 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 16, { 0x00, 0x00 } },
    { 0, 0, 0x1D, 1000, { 0x11, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 17, { 0x00, 0x00 } },
    { 0, 0, 0x1E, 500, { 0x12, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 18, { 0x00, 0x00 } },
    { 0, 0, 0x1F, 500, { 0x13, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 19, { 0x00, 0x00 } },
    { 0, 0, 0x20, 1000, { 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 20, { 0x00, 0x00 } },
    { 0, 0, 0x21, 500, { 0x15, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 21, { 0x00, 0x00 } },
    { 0, 0, 0x22, 500, { 0x16, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 22, { 0x00, 0x00 } },
    { 0, 0, 0x23, 1000, { 0x17, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 23, { 0x00, 0x00 } },
    { 0, 0, 0x24, 1000, { 0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 24, { 0x00, 0x00 } },
    { 0, 0, 0x25, 2000, { 0x19, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 25, { 0x00, 0x00 } },
    { 0, 0, 0x26, 2000, { 0x1A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 26, { 0x00, 0x00 } },
    { 0, 0, 0x27, 500, { 0x1B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 27, { 0x00, 0x00 } },
    { 0, 0, 0x28, 500, { 0x1C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 28, { 0x00, 0x00 } },
    { 0, 0, 0x29, 500, { 0x1D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 29, { 0x00, 0x00 } },
    { 0, 0, 0x2A, 500, { 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 30, { 0x00, 0x00 } },
    { 0, 0, 0x2B, 500, { 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 31, { 0x00, 0x00 } },
    { 0, 0, 0x2C, 500, { 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 32, { 0x00, 0x00 } },
    { 0, 0, 0x2D, 500, { 0x21, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 33, { 0x00, 0x00 } },
    { 0, 0, 0x2E, 500, { 0x22, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 34, { 0x00, 0x00 } },
    { 0, 0, 0x2F, 500, { 0x23, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 35, { 0x00, 0x00 } },
    { 0, 0, 0x30, 500, { 0x24, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 36, { 0x00, 0x00 } },
    { 0, 0, 0x31, 2000, { 0x25, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 37, { 0x00, 0x00 } },
    { 0, 0, 0x32, 2000, { 0x26, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 38, { 0x00, 0x00 } },
    { 0, 0, 0x33, 2000, { 0x27, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 39, { 0x00, 0x00 } },
    { 0, 0, 0x34, 2000, { 0x28, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 40, { 0x00, 0x00 } },
    { 0, 0, 0x35, 2000, { 0x29, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 41, { 0x00, 0x00 } },
    { 0, 0, 0x36, 1500, { 0x2A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 42, { 0x00, 0x00 } },
    { 0, 0, 0x37, 1500, { 0x2B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 43, { 0x00, 0x00 } },
    { 0, 0, 0x38, 1500, { 0x2C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 44, { 0x00, 0x00 } },
    { 0, 0, 0x39, 1500, { 0x2D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 45, { 0x00, 0x00 } },
    { 0, 0, 0x3A, 1500, { 0x2E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 46, { 0x00, 0x00 } },
    { 0, 0, 0x3B, 1500, { 0x2F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 47, { 0x00, 0x00 } },
    { 0, 0, 0x3C, 1500, { 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 48, { 0x00, 0x00 } },
    { 0, 0, 0x3D, 1500, { 0x31, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 49, { 0x00, 0x00 } },
    { 0, 0, 0x3E, 1500, { 0x32, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 50, { 0x00, 0x00 } },
    { 0, 0, 0x3F, 1500, { 0x33, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 51, { 0x00, 0x00 } },
    { 0, 0, 0x40, 1500, { 0x34, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 52, { 0x00, 0x00 } },
    { 0, 0, 0x41, 1500, { 0x35, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 53, { 0x00, 0x00 } },
    { 0, 0, 0x42, 1500, { 0x36, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 54, { 0x00, 0x00 } },
    { 0, 0, 0x43, 1500, { 0x37, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 55, { 0x00, 0x00 } },
    { 0, 0, 0x44, 1500, { 0x38, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 56, { 0x00, 0x00 } },
    { 0, 0, 0x45, 1500, { 0x39, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 57, { 0x00, 0x00 } },
    { 0, 0, 0x46, 1500, { 0x3A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 58, { 0x00, 0x00 } },
    { 0, 0, 0x47, 1500, { 0x3B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 59, { 0x00, 0x00 } },
    { 0, 0, 0x48, 1500, { 0x3C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 60, { 0x00, 0x00 } },
    { 0, 0, 0x49, 1500, { 0x3D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 61, { 0x00, 0x00 } },
};

/* Counts the pages of all the pictures bought (some have more than one) for "page / pages", and opens the viewer on the
   entry the cursor was on (or the first one bought).
   Runs when the picture viewer opens.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void build_purchased_picture_page_counts(MenuState *m) {
    u16 pages = 0;
    u16 before = 0;
    s32 here = 0;
    s32 found = 0;
    u16 i;
    u16 n;
    RecordEntry *e;

    m->page = 0;
    m->picturePage = 0;
    n = gCollectionListSizes[0];
    for (i = 0; i < n; i++) {
        e = &gCollectionPictures[i];
        if (test_collection_entry_purchased_bit(e->who, e->bit)) {
            pages += gPicturePages[e->id].count;
            if (!found) {
                m->picture = i;
                found = 1;
            }
            if (!here) {
                if (i == m->pick) {
                    here = 1;
                    m->page = before + 1;
                    m->picture = m->pick;
                } else {
                    before += gPicturePages[e->id].count;
                }
            }
        }
    }
    m->pageCount = pages;
}

/* Turns the picture viewer one page back (`up` set) or on. Past the last page of a picture it goes to the next picture
   bought (or before the first, to the last page of the one before), going round the list.
   Runs when the player turns a page in the picture viewer.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void step_purchased_picture_pages(MenuState *m, s32 up) {
    RecordEntry *e;
    u16 k;
    s16 j;
    u16 n;

    if (up) {
        e = &gCollectionPictures[m->picture];
        if (--m->picturePage < 0) {
            n = gCollectionListSizes[0];
            for (k = 0; k < n; k++) {
                j = m->picture - 1 - k;
                if (j < 0) {
                    j += (s16)n;
                }
                e = &gCollectionPictures[j];
                if (test_collection_entry_purchased_bit(e->who, e->bit)) {
                    m->picture = j;
                    break;
                }
            }
            m->picturePage = (s16)gPicturePages[e->id].count - 1;
        }
        if (--m->page <= 0) {
            m->page = m->pageCount;
        }
    } else {
        e = &gCollectionPictures[m->picture];
        if (++m->picturePage >= (s16)gPicturePages[e->id].count) {
            n = gCollectionListSizes[0];
            for (k = 0; k < n; k++) {
                j = (m->picture + 1 + k) % n;
                e = &gCollectionPictures[j];
                if (test_collection_entry_purchased_bit(e->who, e->bit)) {
                    m->picture = j;
                    break;
                }
            }
            m->picturePage = 0;
        }
        if (++m->page > m->pageCount) {
            m->page = 1;
        }
    }
}


/* Builds the movie player's lists: the scenarios that have movies bought (up to seven groups), each with its movies,
   and puts the cursor on the movie the grid's cursor was on, with four lines shown.
   Runs when the movie player opens.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void build_purchased_movie_groups(MenuState *m) {
    RecordEntry *e;
    RecordPlace *pl;
    s16 g;
    u16 k;
    s32 at;
    s16 n;
    s16 groups;
    u16 i;
    u16 j;
    RecordGroup *p;
    s16 *c;
    u16 total;

    for (i = 0; i < 7; i++) {
        gMovieGroups[i].id = -1;
        gMovieGroups[i].count = 0;
    }
    m->movieGroup = 0;
    m->groupMovie = 0;
    m->firstGroup = 0;
    m->firstMovie = 0;
    total = gCollectionMovieCount[0];
    for (i = 0; i < total; i++) {
        e = &gCollectionMovies[i];
        if (test_collection_entry_purchased_bit(e->who, e->bit)) {
            g = -1;
            for (k = 0; k < 7; k++) {
                s16 grp = gMovieGroupPlaces[e->id].group;
                s16 id = gMovieGroups[k].id;

                if (id == grp || id == -1) {
                    g = k;
                    gMovieGroups[g].id = grp;
                    break;
                }
            }
            if (g >= 0) {
                p = &gMovieGroups[g];
                c = &p->count;
                n = *c;
                if (i == m->pick) {
                    m->movieGroup = g;
                    m->groupMovie = n;
                }
                for (j = 0; (at = j) < (pl = &gMovieGroupPlaces[e->id])->n; j++) {
                    p->line[n++] = pl->line[at];
                }
                *c = n;
            }
        }
    }
    for (i = 0; i < 7; i++) {
        if (gMovieGroups[i].id == -1) {
            break;
        }
    }
    groups = i;
    if (groups < 4) {
        m->firstGroup = 0;
    } else if (groups - m->movieGroup >= 4) {
        m->firstGroup = m->movieGroup;
    } else {
        m->firstGroup = groups - 4;
    }
    m->groupCount = groups;
    n = gMovieGroups[m->movieGroup].count;
    if (n < 4) {
        m->firstMovie = 0;
    } else if (n - m->groupMovie >= 4) {
        m->firstMovie = m->groupMovie;
    } else {
        m->firstMovie = n - 4;
    }
}


/* Builds the sound player's list of the music and voices bought, and puts the cursor on the one the grid's cursor was
   on, with four lines shown.
   Runs when the sound player opens.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void build_purchased_sound_collection_rows(MenuState *m) {
    u16 i;
    u16 n;

    m->cursor = 0;
    for (n = 0, i = 0; i < 16; i++) {
        if (test_collection_entry_purchased_bit(gCollectionSounds[i].who, gCollectionSounds[i].bit)) {
            gSoundRows[n].id = gCollectionSounds[i].id;
            gSoundRows[n].unk2 = 0;
            if (i == m->pick) {
                m->cursor = n;
            }
            n++;
        }
    }
    m->lines = n;
    if (n < 4) {
        m->first = 0;
    } else if (n - m->cursor >= 4) {
        m->first = m->cursor;
    } else {
        m->first = n - 4;
    }
}

MenuText D_0055D40C __attribute__((aligned(4))) = { 66, 0, 0, 336, 308, 228, 68 };
MenuText gGridCellPicture = { 0, 0, 0, 24, 136, 56, 40 };         /* a cell's picture */
MenuFont gGridFonts[179] = {
    { 0, 0, 192, 56, 40 },
    { 0, 56, 192, 56, 40 },
    { 0, 112, 192, 56, 40 },
    { 0, 168, 192, 56, 40 },
    { 0, 224, 192, 56, 40 },
    { 0, 280, 192, 56, 40 },
    { 0, 336, 192, 56, 40 },
    { 0, 392, 192, 56, 40 },
    { 0, 448, 192, 56, 40 },
    { 0, 0, 232, 56, 40 },
    { 0, 56, 232, 56, 40 },
    { 0, 112, 232, 56, 40 },
    { 0, 168, 232, 56, 40 },
    { 0, 224, 232, 56, 40 },
    { 0, 280, 232, 56, 40 },
    { 0, 336, 232, 56, 40 },
    { 0, 392, 232, 56, 40 },
    { 0, 448, 232, 56, 40 },
    { 0, 0, 272, 56, 40 },
    { 0, 56, 272, 56, 40 },
    { 0, 112, 272, 56, 40 },
    { 0, 168, 272, 56, 40 },
    { 0, 224, 272, 56, 40 },
    { 0, 280, 272, 56, 40 },
    { 0, 336, 272, 56, 40 },
    { 0, 392, 272, 56, 40 },
    { 0, 448, 272, 56, 40 },
    { 0, 0, 312, 56, 40 },
    { 0, 56, 312, 56, 40 },
    { 0, 112, 312, 56, 40 },
    { 0, 168, 312, 56, 40 },
    { 0, 224, 312, 56, 40 },
    { 0, 280, 312, 56, 40 },
    { 0, 336, 312, 56, 40 },
    { 0, 392, 312, 56, 40 },
    { 0, 448, 312, 56, 40 },
    { 0, 0, 352, 56, 40 },
    { 0, 56, 352, 56, 40 },
    { 0, 112, 352, 56, 40 },
    { 0, 168, 352, 56, 40 },
    { 0, 224, 352, 56, 40 },
    { 0, 280, 352, 56, 40 },
    { 0, 336, 352, 56, 40 },
    { 0, 392, 352, 56, 40 },
    { 0, 448, 352, 56, 40 },
    { 0, 0, 392, 56, 40 },
    { 0, 56, 392, 56, 40 },
    { 0, 112, 392, 56, 40 },
    { 0, 168, 392, 56, 40 },
    { 0, 224, 392, 56, 40 },
    { 0, 280, 392, 56, 40 },
    { 0, 336, 392, 56, 40 },
    { 0, 392, 392, 56, 40 },
    { 0, 448, 392, 56, 40 },
    { 0, 0, 432, 56, 40 },
    { 0, 56, 432, 56, 40 },
    { 0, 112, 432, 56, 40 },
    { 0, 168, 432, 56, 40 },
    { 0, 224, 432, 56, 40 },
    { 0, 280, 432, 56, 40 },
    { 0, 336, 432, 56, 40 },
    { 0, 392, 432, 56, 40 },
    { 0, 448, 432, 56, 40 },
    { 0, 0, 472, 56, 40 },
    { 0, 56, 472, 56, 40 },
    { 0, 112, 472, 56, 40 },
    { 0, 168, 472, 56, 40 },
    { 0, 224, 472, 56, 40 },
    { 0, 280, 472, 56, 40 },
    { 0, 336, 472, 56, 40 },
    { 0, 392, 472, 56, 40 },
    { 0, 448, 472, 56, 40 },
    { 1, 0, 0, 56, 40 },
    { 1, 56, 0, 56, 40 },
    { 1, 112, 0, 56, 40 },
    { 1, 168, 0, 56, 40 },
    { 1, 224, 0, 56, 40 },
    { 1, 280, 0, 56, 40 },
    { 1, 336, 0, 56, 40 },
    { 1, 392, 0, 56, 40 },
    { 1, 448, 0, 56, 40 },
    { 1, 0, 40, 56, 40 },
    { 1, 56, 40, 56, 40 },
    { 1, 112, 40, 56, 40 },
    { 1, 168, 40, 56, 40 },
    { 1, 224, 40, 56, 40 },
    { 1, 280, 40, 56, 40 },
    { 1, 336, 40, 56, 40 },
    { 1, 392, 40, 56, 40 },
    { 1, 448, 40, 56, 40 },
    { 1, 0, 80, 56, 40 },
    { 1, 56, 80, 56, 40 },
    { 1, 112, 80, 56, 40 },
    { 1, 168, 80, 56, 40 },
    { 1, 224, 80, 56, 40 },
    { 1, 280, 80, 56, 40 },
    { 1, 336, 80, 56, 40 },
    { 1, 392, 80, 56, 40 },
    { 1, 448, 80, 56, 40 },
    { 1, 0, 120, 56, 40 },
    { 1, 56, 120, 56, 40 },
    { 1, 112, 120, 56, 40 },
    { 1, 168, 120, 56, 40 },
    { 1, 224, 120, 56, 40 },
    { 1, 280, 120, 56, 40 },
    { 1, 336, 120, 56, 40 },
    { 1, 392, 120, 56, 40 },
    { 1, 448, 120, 56, 40 },
    { 1, 0, 160, 56, 40 },
    { 1, 56, 160, 56, 40 },
    { 1, 112, 160, 56, 40 },
    { 1, 168, 160, 56, 40 },
    { 1, 224, 160, 56, 40 },
    { 1, 280, 160, 56, 40 },
    { 1, 336, 160, 56, 40 },
    { 1, 392, 160, 56, 40 },
    { 1, 448, 160, 56, 40 },
    { 1, 0, 200, 56, 40 },
    { 1, 56, 200, 56, 40 },
    { 1, 112, 200, 56, 40 },
    { 1, 168, 200, 56, 40 },
    { 1, 224, 200, 56, 40 },
    { 1, 280, 200, 56, 40 },
    { 1, 336, 200, 56, 40 },
    { 1, 392, 200, 56, 40 },
    { 1, 448, 200, 56, 40 },
    { 1, 0, 240, 56, 40 },
    { 1, 56, 240, 56, 40 },
    { 1, 112, 240, 56, 40 },
    { 1, 168, 240, 56, 40 },
    { 1, 224, 240, 56, 40 },
    { 1, 280, 240, 56, 40 },
    { 1, 336, 240, 56, 40 },
    { 1, 392, 240, 56, 40 },
    { 1, 448, 240, 56, 40 },
    { 1, 0, 280, 56, 40 },
    { 1, 56, 280, 56, 40 },
    { 1, 112, 280, 56, 40 },
    { 1, 168, 280, 56, 40 },
    { 1, 224, 280, 56, 40 },
    { 1, 280, 280, 56, 40 },
    { 1, 336, 280, 56, 40 },
    { 1, 392, 280, 56, 40 },
    { 1, 448, 280, 56, 40 },
    { 1, 0, 320, 56, 40 },
    { 1, 56, 320, 56, 40 },
    { 1, 112, 320, 56, 40 },
    { 1, 168, 320, 56, 40 },
    { 1, 224, 320, 56, 40 },
    { 1, 280, 320, 56, 40 },
    { 1, 336, 320, 56, 40 },
    { 1, 392, 320, 56, 40 },
    { 1, 448, 320, 56, 40 },
    { 1, 0, 360, 56, 40 },
    { 1, 56, 360, 56, 40 },
    { 1, 112, 360, 56, 40 },
    { 1, 168, 360, 56, 40 },
    { 1, 224, 360, 56, 40 },
    { 1, 280, 360, 56, 40 },
    { 1, 336, 360, 56, 40 },
    { 1, 392, 360, 56, 40 },
    { 1, 448, 360, 56, 40 },
    { 1, 0, 400, 56, 40 },
    { 1, 56, 400, 56, 40 },
    { 1, 112, 400, 56, 40 },
    { 1, 168, 400, 56, 40 },
    { 1, 224, 400, 56, 40 },
    { 1, 280, 400, 56, 40 },
    { 1, 336, 400, 56, 40 },
    { 1, 392, 400, 56, 40 },
    { 1, 448, 400, 56, 40 },
    { 1, 0, 440, 56, 40 },
    { 1, 56, 440, 56, 40 },
    { 1, 112, 440, 56, 40 },
    { 1, 168, 440, 56, 40 },
    { 1, 224, 440, 56, 40 },
    { 1, 280, 440, 56, 40 },
    { 1, 392, 440, 56, 40 },
    { 1, 448, 440, 56, 40 },
};

void draw_collection_category_tabs(MenuState *m);

/* Draws the COLLECTION grid: the list's tabs, its name, the scroll bar, the blinking cursor, and sixteen cells (two
   rows of eight) from the first row shown. Each cell shows its picture (a lock while it is not on sale), its number, a
   mark when bought, and its price. The grid and its windows call it every frame.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void draw_collection_grid_of_sixteen(MenuState *m) {
    MenuText icon;
    MenuText frame;
    MenuText number;
    MenuText mark;
    MenuText price;
    u16 i;
    s16 k;
    u16 j;
    s16 *px;
    u16 *flag;
    s16 left;
    s32 div;
    s32 n;
    RecordEntry *e;

    draw_collection_layout_sprites(&gCollectionLayout[6], gCollectionFonts, 3, -1);
    draw_collection_category_tabs(m);
    draw_collection_layout_sprites(&gCollectionLayout[9], gCollectionFonts, 4, -1);
    draw_collection_layout_sprites(&gCollectionLayout[m->list + 0x11], gCollectionFonts, 1, -1);
    draw_collection_layout_sprites(&gCollectionLayout[13], gCollectionFonts, 4, -1);
    if ((s16)gCollectionListSizes[m->list] > 0) {
        s32 count = (s16)gCollectionListSizes[m->list];
        s16 n = count;
        s16 rows = n / 8 + !!(n % 8) - 2;

        if (rows < 0) {
            rows = 0;
        }
        draw_collection_segmented_scrollbar(m, 0x25C, 0x8E, 0xC, rows, m->top / 8, 0x60);
    }
    if (gCollectionListSizes[m->list] > 0 && !(m->timer & 1)) {
        MenuText cursor = gCollectionLayout[47];
        s32 at = m->pick - m->top;

        if (at / 8 != 0) {
            cursor.y += 0x48;
        }
        cursor.x += (s16)(at % 8 * 0x48);
        draw_collection_layout_sprites(&cursor, gCollectionFonts, 1, -1);
    }
    icon = gGridCellPicture;
    frame = gCollectionLayout[43];
    number = gCollectionLayout[44];
    mark = gCollectionLayout[45];
    price = gCollectionLayout[46];
    for (i = 0, k = m->top; i < 16; i++, k++) {

        if (k >= gCollectionListSizes[m->list]) {
            break;
        }
        if (i == 8) {
            icon = gGridCellPicture;
            icon.y += 0x48;
            frame = gCollectionLayout[43];
            frame.y += 0x48;
            number = gCollectionLayout[44];
            number.y += 0x48;
            mark = gCollectionLayout[45];
            mark.y += 0x48;
            price = gCollectionLayout[46];
            price.y += 0x48;
        }
        /* The entry's place, in three steps. Code note: n holds its byte offset here and its number further down, as
           in the original. */
        e = gRecordLists[m->list];
        n = k * (s32)sizeof(RecordEntry);
        e = (RecordEntry *)((s32)e + n);
        flag = &e->bit;
        if (test_collection_entry_available_bit(e->who, e->bit) || test_collection_entry_purchased_bit(e->who, *flag)) {
            icon.id = *flag;
            draw_collection_layout_sprites(&icon, gGridFonts, 1, -1);
        } else {
            icon.id = 0x48;
            draw_collection_layout_sprites(&icon, gCollectionFonts, 1, -1);
        }
        icon.x += 0x48;
        if (test_collection_entry_purchased_bit(e->who, *flag)) {
            draw_collection_layout_sprites(&mark, gCollectionFonts, 1, -1);
        }
        mark.x += 0x48;
        draw_collection_layout_sprites(&frame, gCollectionFonts, 1, -1);
        frame.x += 0x48;
        n = k + 1;
        if (n >= 999) {
            n = 999;
        }
        div = 100;
        left = number.x;
        for (j = 0; j < 3; j++) {
            number.id = n / div % 10 + 0x24;
            draw_collection_layout_sprites(&number, gCollectionFonts, 1, -1);
            div /= 10;
            number.x += 8;
        }
        number.x = left + 0x48;
        px = &price.x;
        left = *px;
        if (test_collection_entry_available_bit(e->who, *flag) || test_collection_entry_purchased_bit(e->who, *flag)) {
            s32 cost = e->cost;

            price.id = 0x2E;
            draw_collection_layout_sprites(&price, gCollectionFonts, 1, -1);
            *px -= 8;
            do {
                price.id = cost % 10 + 0x24;
                draw_collection_layout_sprites(&price, gCollectionFonts, 1, -1);
                *px -= 8;
                cost /= 10;
            } while (cost > 0);
        }
        *px = left + 0x48;
    }
}

/* Draws the five list tabs, dim, then the chosen list's tab lit.
   Called every frame by the grid and the sound player.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void draw_collection_category_tabs(MenuState *m) {
    s8 i;

    for (i = 4; i >= 0; i--) {
        draw_collection_layout_sprites(&gCollectionLayout[gCategoryTabs[0][i][0]], gCollectionFonts, 1, 0xFF808080);
        draw_collection_layout_sprites(&gCollectionLayout[gCategoryTabs[0][i][1]], gCollectionFonts, 1, 0xFF808080);
    }
    draw_collection_layout_sprites(&gCollectionLayout[gCategoryTabs[1][m->list][0]], gCollectionFonts, 1, -1);
    draw_collection_layout_sprites(&gCollectionLayout[gCategoryTabs[1][m->list][1]], gCollectionFonts, 1, -1);
}
