// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | menus > collection > listscreen_f2.c */
/* File 2's COLLECTION shop: the screen where the player spends the points earned in play on extras, shown as five lists
   of 16 squares a page. List 2 is the movies (grouped by scenario, from the opening to the epilogue) and list 3 the
   music; lists 0 and 1 open their own viewers (CollectionPictures_Enter, CollectionPreview_Enter), list 4 has none.
   Each extra is either on sale (Collection flag row A) or obtained (row B). Shop_RunState runs the screen once a frame
   and Shop_DrawScreen draws it. Leaving asks "return to the title screen?", applies what was bought and saves.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "menu_ver.h"
#include "options.h"
#include "collection.h"
#include "vu0.h"
#include "collection_f2.h"
#include "gamedecl.h"
#include "room_change_decls.h"
#include "engine_files_and_disc_decls.h"
#include "engine_memory_cards_decls.h"
#include "engine_sound_decls.h"
#include "menus_decls.h"
#include "src/engine/memory_cards/save_work.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "capcom/libc.h"
#include "menus_collection_types.h"
#include "engine_drawing_decls.h"
#include "menus_collection_f2_decls.h"
#include "ctrl_bits.h"

/* Used by the US and PAL code below only. */
extern char gShopTwoTexts[];       /* two texts on one line */
char *localize_file_name(char *name);

extern u32 gShopPoints[];
extern s32 gOptionsWorkMemory[];        /* File 2's gOptions (Options) at 0x5C; include/options.h lacks File 2's
                                           layout */

void rescache_alloc_load_variantA(s32 id, void *data);
void release_char_motion_record(void *p);
void destroy_model_nodes_and_parts(void *p);
void CollectionSlot_Clear(void *p);
void draw_collection_layout_spritesF2(void *items, void *font, s32 n, u32 color);

/* A row of a list's 8-byte entries (D_00565520[list]). */
typedef struct {
    u16 unk0;
    u16 id;                 /* 0x2 */
    s16 picture;            /* 0x4: its picture in D_00565FE0 */
    u8 unk6[2];
} ShopItem;

extern s32 D_00565520[];        /* per list, its entries */
s32 measure_text_width(char *s);
void Shop_GoToState4(ShopWork *w, s32 sel);
void Shop_GoToState5(ShopWork *w, s32 sel);
void Shop_RunState(ShopWork *w);
void Shop_DrawScreen(void);
void Shop_ChangeList(ShopWork *w, s32 next);
void Shop_ReadPickedEntry(ShopWork *w);
void Shop_BrowseStep(ShopWork *w, u16 pad);
void Shop_BuyStep(ShopWork *w, u16 pad);
void Shop_ConfirmPurchase(ShopWork *w, u16 pad);
void Shop_CountPointsDown(ShopWork *w, u16 pad);
s32 Shop_AnimateWindow(ShopWork *w, s32 closing);
void Shop_DrawPrompts(ShopWork *w);
void Shop_DrawLeavePrompt(ShopWork *w);
void Shop_DrawBuyWindow(ShopWork *w);
void Shop_DrawGrowingBox(ShopWork *w, s32 k);
void Shop_MoviesStep(ShopWork *w, u16 pad);
void Shop_SoundPlayerStep(ShopWork *w, u16 pad);
void Shop_DrawSoundPlayer(ShopWork *w);
void Shop_LeaveStep(ShopWork *w, u16 pad);
void Shop_ApplyAndLeave(ShopWork *w, u16 pad);
void Shop_DrawMovieList(ShopWork *w);
#define PICTURE_GROUP_NAMES kShopMovieGroupNames
#define PROMPT_BOXES(jp, pal) &gCollectionLayout[jp]
#define LAST_LINE 2
#define SHOP_TEXT(first, n) (first)

/* The id of entry i of a shop list. The shop asks it while the player browses (Shop_BrowseStep, Shop_ReadPickedEntry).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline u16 ItemId(ShopItem *list, s32 i) {
    return list[i].id;
}

/* One movie in the shop (gShopMovies): on sale or obtained by its bit in Collection flag row 2 (list 2). */
typedef struct {
    u16 unk0;
    u16 id;                 /* 0x2: its bit in row 2 */
    u16 unk4;
    s16 show;               /* 0x6: its gShopMovieScenes entry */
} ShopUnlock;

ShopUnlock gShopMovies[146] = {
    { 1, 0, 0, 0 },
    { 1, 1, 1, 1 },
    { 1, 2, 2, 2 },
    { 1, 3, 3, 3 },
    { 1, 4, 4, 4 },
    { 1, 5, 5, 5 },
    { 1, 6, 6, 6 },
    { 1, 7, 7, 7 },
    { 1, 8, 8, 8 },
    { 1, 9, 9, 9 },
    { 1, 10, 10, 10 },
    { 1, 11, 11, 11 },
    { 1, 12, 12, 12 },
    { 1, 13, 13, 13 },
    { 1, 14, 14, 14 },
    { 1, 15, 15, 15 },
    { 1, 16, 16, 16 },
    { 1, 17, 17, 17 },
    { 1, 18, 18, 18 },
    { 1, 19, 19, 19 },
    { 1, 20, 20, 20 },
    { 1, 21, 21, 21 },
    { 1, 22, 22, 22 },
    { 1, 23, 23, 23 },
    { 1, 24, 24, 24 },
    { 1, 25, 25, 25 },
    { 1, 26, 26, 26 },
    { 1, 27, 27, 27 },
    { 1, 28, 28, 28 },
    { 1, 29, 29, 29 },
    { 1, 30, 30, 30 },
    { 1, 31, 31, 31 },
    { 1, 32, 32, 32 },
    { 1, 33, 33, 33 },
    { 1, 34, 34, 34 },
    { 1, 35, 35, 35 },
    { 1, 36, 36, 36 },
    { 1, 37, 37, 37 },
    { 1, 38, 38, 38 },
    { 1, 39, 39, 39 },
    { 1, 40, 40, 40 },
    { 1, 41, 41, 41 },
    { 1, 42, 42, 42 },
    { 1, 43, 43, 43 },
    { 1, 44, 44, 44 },
    { 1, 45, 45, 45 },
    { 1, 46, 46, 46 },
    { 1, 47, 47, 47 },
    { 1, 48, 48, 48 },
    { 1, 49, 49, 49 },
    { 1, 50, 50, 50 },
    { 1, 51, 51, 51 },
    { 1, 52, 52, 52 },
    { 1, 53, 53, 53 },
    { 1, 54, 54, 54 },
    { 1, 55, 55, 55 },
    { 1, 56, 56, 56 },
    { 1, 57, 57, 57 },
    { 1, 58, 58, 58 },
    { 1, 59, 59, 59 },
    { 1, 60, 60, 60 },
    { 1, 61, 61, 61 },
    { 1, 62, 62, 62 },
    { 1, 63, 63, 63 },
    { 1, 64, 64, 64 },
    { 1, 65, 65, 65 },
    { 1, 66, 66, 66 },
    { 1, 67, 67, 67 },
    { 1, 68, 68, 68 },
    { 1, 69, 69, 69 },
    { 1, 70, 70, 70 },
    { 1, 71, 71, 71 },
    { 1, 72, 72, 72 },
    { 1, 73, 73, 73 },
    { 1, 74, 74, 74 },
    { 1, 75, 75, 75 },
    { 1, 76, 76, 76 },
    { 1, 77, 77, 77 },
    { 1, 78, 78, 78 },
    { 1, 79, 79, 79 },
    { 1, 80, 80, 80 },
    { 1, 81, 81, 81 },
    { 1, 82, 82, 82 },
    { 1, 83, 83, 83 },
    { 1, 84, 84, 84 },
    { 1, 85, 85, 85 },
    { 1, 86, 86, 86 },
    { 1, 87, 87, 87 },
    { 1, 88, 88, 88 },
    { 1, 89, 89, 89 },
    { 1, 90, 90, 90 },
    { 1, 91, 91, 91 },
    { 1, 92, 92, 92 },
    { 1, 93, 93, 93 },
    { 1, 94, 94, 94 },
    { 1, 95, 95, 95 },
    { 1, 96, 96, 96 },
    { 1, 97, 97, 97 },
    { 1, 98, 98, 98 },
    { 1, 99, 99, 99 },
    { 1, 100, 100, 100 },
    { 1, 101, 101, 101 },
    { 1, 102, 102, 102 },
    { 1, 103, 103, 103 },
    { 1, 104, 104, 104 },
    { 1, 105, 105, 105 },
    { 1, 106, 106, 106 },
    { 1, 107, 107, 107 },
    { 1, 108, 108, 108 },
    { 1, 109, 109, 109 },
    { 1, 110, 110, 110 },
    { 1, 111, 111, 111 },
    { 1, 112, 112, 112 },
    { 1, 113, 113, 113 },
    { 1, 114, 114, 114 },
    { 1, 115, 115, 115 },
    { 1, 116, 116, 116 },
    { 1, 117, 117, 117 },
    { 1, 118, 118, 118 },
    { 1, 119, 119, 119 },
    { 1, 120, 120, 120 },
    { 1, 121, 121, 121 },
    { 1, 122, 122, 122 },
    { 1, 123, 123, 123 },
    { 1, 124, 124, 124 },
    { 1, 125, 125, 125 },
    { 1, 126, 126, 126 },
    { 1, 127, 127, 127 },
    { 1, 128, 128, 128 },
    { 1, 129, 129, 129 },
    { 1, 130, 130, 130 },
    { 1, 131, 131, 131 },
    { 1, 132, 132, 132 },
    { 1, 133, 133, 133 },
    { 1, 134, 134, 134 },
    { 1, 135, 135, 135 },
    { 1, 136, 136, 136 },
    { 1, 137, 137, 137 },
    { 1, 138, 138, 138 },
    { 1, 139, 139, 139 },
    { 1, 140, 140, 140 },
    { 1, 141, 141, 141 },
    { 1, 142, 142, 142 },
    { 1, 143, 143, 143 },
    { 1, 144, 144, 144 },
    { 1, 145, 145, 145 },
};
ShopShow gShopMovieScenes[147] = {
    { 0, 0, 0, 0, 0 },
    { 1, 2, 0, 0, 0 },
    { 1, 40, 1, 0, 0 },
    { 1, 40, 2, 0, 0 },
    { 1, 40, 2, 0, 1 },
    { 1, 40, 2, 0, 2 },
    { 1, 40, 2, 0, 3 },
    { 1, 40, 2, 0, 4 },
    { 1, 40, 2, 0, 5 },
    { 1, 40, 2, 0, 6 },
    { 1, 40, 2, 0, 7 },
    { 1, 40, 3, 0, 0 },
    { 1, 40, 9, 0, 0 },
    { 1, 40, 10, 0, 0 },
    { 1, 40, 11, 0, 0 },
    { 1, 40, 4, 0, 0 },
    { 1, 40, 5, 0, 0 },
    { 1, 40, 6, 0, 0 },
    { 1, 40, 7, 0, 0 },
    { 1, 40, 8, 0, 0 },
    { 1, 40, 8, 0, 1 },
    { 1, 40, 8, 0, 2 },
    { 1, 40, 8, 0, 3 },
    { 1, 40, 8, 0, 4 },
    { 1, 40, 8, 0, 5 },
    { 1, 40, 8, 0, 6 },
    { 1, 40, 8, 0, 7 },
    { 2, 10, 0, 0, 0 },
    { 2, 10, 1, 0, 0 },
    { 2, 10, 2, 0, 0 },
    { 2, 10, 3, 0, 0 },
    { 2, 10, 4, 0, 0 },
    { 2, 10, 5, 0, 0 },
    { 2, 10, 6, 0, 0 },
    { 2, 10, 6, 0, 1 },
    { 2, 10, 6, 0, 2 },
    { 2, 10, 6, 0, 3 },
    { 2, 10, 6, 0, 4 },
    { 2, 10, 6, 0, 5 },
    { 2, 10, 6, 0, 6 },
    { 2, 10, 6, 0, 7 },
    { 2, 10, 7, 0, 0 },
    { 2, 10, 7, 0, 1 },
    { 2, 10, 7, 0, 2 },
    { 2, 10, 7, 0, 3 },
    { 2, 10, 7, 0, 4 },
    { 2, 10, 7, 0, 5 },
    { 2, 10, 7, 0, 6 },
    { 2, 10, 7, 0, 7 },
    { 2, 10, 8, 0, 0 },
    { 2, 10, 8, 0, 1 },
    { 2, 10, 8, 0, 2 },
    { 2, 10, 8, 0, 3 },
    { 2, 10, 8, 0, 4 },
    { 2, 10, 8, 0, 5 },
    { 2, 10, 8, 0, 6 },
    { 2, 10, 8, 0, 7 },
    { 3, 26, 0, 0, 0 },
    { 3, 26, 1, 0, 0 },
    { 3, 26, 2, 0, 0 },
    { 3, 26, 3, 0, 0 },
    { 3, 26, 4, 0, 0 },
    { 3, 26, 5, 0, 0 },
    { 3, 26, 6, 0, 0 },
    { 3, 26, 8, 0, 0 },
    { 3, 26, 9, 0, 0 },
    { 3, 26, 10, 0, 0 },
    { 3, 26, 13, 0, 0 },
    { 3, 26, 13, 0, 1 },
    { 3, 26, 13, 0, 2 },
    { 3, 26, 13, 0, 3 },
    { 3, 26, 13, 0, 4 },
    { 3, 26, 13, 0, 5 },
    { 3, 26, 13, 0, 6 },
    { 3, 26, 13, 0, 7 },
    { 3, 26, 11, 0, 0 },
    { 3, 26, 11, 0, 1 },
    { 3, 26, 11, 0, 2 },
    { 3, 26, 11, 0, 3 },
    { 3, 26, 11, 0, 4 },
    { 3, 26, 11, 0, 5 },
    { 3, 26, 11, 0, 6 },
    { 3, 26, 11, 0, 7 },
    { 4, 15, 0, 0, 0 },
    { 4, 15, 1, 0, 0 },
    { 4, 15, 2, 0, 0 },
    { 4, 15, 3, 0, 0 },
    { 4, 15, 3, 0, 1 },
    { 4, 15, 3, 0, 2 },
    { 4, 15, 3, 0, 3 },
    { 4, 15, 3, 0, 4 },
    { 4, 15, 3, 0, 5 },
    { 4, 15, 3, 0, 6 },
    { 4, 15, 3, 0, 7 },
    { 4, 15, 4, 0, 0 },
    { 4, 15, 4, 0, 1 },
    { 4, 15, 4, 0, 2 },
    { 4, 15, 4, 0, 3 },
    { 4, 15, 4, 0, 4 },
    { 4, 15, 4, 0, 5 },
    { 4, 15, 4, 0, 6 },
    { 4, 15, 4, 0, 7 },
    { 5, 6, 1, 0, 0 },
    { 5, 2, 1, 0, 0 },
    { 5, 6, 2, 0, 0 },
    { 5, 6, 3, 0, 0 },
    { 5, 6, 12, 0, 0 },
    { 5, 6, 4, 0, 0 },
    { 5, 6, 4, 0, 1 },
    { 5, 6, 4, 0, 2 },
    { 5, 6, 4, 0, 3 },
    { 5, 6, 4, 0, 4 },
    { 5, 6, 4, 0, 5 },
    { 5, 6, 4, 0, 6 },
    { 5, 6, 4, 0, 7 },
    { 5, 6, 11, 0, 0 },
    { 5, 6, 5, 0, 0 },
    { 5, 6, 6, 0, 0 },
    { 5, 6, 7, 0, 0 },
    { 5, 6, 8, 0, 0 },
    { 5, 6, 9, 0, 0 },
    { 5, 6, 10, 1, 0 },
    { 5, 6, 10, 1, 1 },
    { 5, 6, 10, 1, 2 },
    { 5, 6, 10, 1, 3 },
    { 5, 6, 10, 1, 4 },
    { 5, 6, 10, 1, 5 },
    { 5, 6, 10, 1, 6 },
    { 5, 6, 10, 1, 7 },
    { 5, 6, 9, 2, 0 },
    { 5, 6, 9, 2, 1 },
    { 5, 6, 9, 2, 2 },
    { 5, 6, 9, 2, 3 },
    { 5, 6, 9, 2, 4 },
    { 5, 6, 9, 2, 5 },
    { 5, 6, 9, 2, 6 },
    { 5, 6, 9, 2, 7 },
    { 6, 1, 1, 0, 0 },
    { 6, 1, 2, 0, 0 },
    { 6, 1, 2, 0, 1 },
    { 6, 1, 2, 0, 2 },
    { 6, 1, 2, 0, 3 },
    { 6, 1, 2, 0, 4 },
    { 6, 1, 2, 0, 5 },
    { 6, 1, 2, 0, 6 },
    { 6, 1, 2, 0, 7 },
    { 0, 0, 0, 0, 0 },
};
extern s16 *D_00568440[];       /* per unlocked item: its settings */
s32 SaveScreen_RunF2(void);
void Collection_FreeModels(s32 keep);
void Shop_GroupMovies(ShopWork *w);
void Shop_PlayMovie(ShopWork *w, u16 pad);

void func_0054D140(ShopWork *w, s32 id);
extern char *kShopHideWindowKey[];
void Shop_DrawScrollBar(void *list, s16 x, s16 y, s32 rows, s32 steps, s32 pos, s32 h);

extern char *kShopBackKey[];
extern char *kShopMovieGroupNames[];      /* the groups' names */

/* Loads the shop's pictures from PRIZE.TEX: each packed picture is unpacked and kept in the picture slots from 0x2600
   (9,728) on. It also clears the chosen scenario (no scenario). Runs when the COLLECTION opens (Collection_Start).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Collection_LoadPictures(void) {
    u8 *out;
    s32 n;
    u8 *file;
    s32 *entry;
    s32 i;
    char buf[256];

    gOptions.scenario = 0xFFFF;
#ifdef VERSION_F2_PAL
    strcpy(buf, localize_file_name(D_0056BC40));
#else
    sprintf(buf, D_0056BC40);
#endif
    file = (u8 *)gOptionsWorkMemory[0];
    if (gfx_decode_image_dispatch(buf, file, 0x10001, 0) > 0) {
        n = ((s32 *)file)[1];
        out = (u8 *)((u32)gOptionsWorkMemory[0] + 0x180000);
        for (entry = (s32 *)(file + 8), i = 0; i < n; entry += 2, i++) {
            lz_decompress_halfwords(file + *entry, out);
            rescache_alloc_load_variantA(i + 0x2600, out);
        }
    }
}

/* Frees the COLLECTION's 3D models and their textures (and the models' motions when keep is 0), so a movie has room.
   Runs before the shop plays a movie (Shop_PlayMovie) and when the model viewer or the COLLECTION closes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Collection_FreeModels(s32 keep) {
    s32 i;

    if (keep == 0) {
        release_char_motion_record(gCollectionWork->motionMem);
    }
    for (i = 0; i < 8; i++) {
        ModelSlot *slot = gCollectionWork->slots + i;

        if (slot != NULL) {
            destroy_model_nodes_and_parts(slot);
            CollectionSlot_Clear(gCollectionWork->slots + i);
        }
    }
    release_assets_by_key_range(0x1000, 0x40);
    release_assets_by_key_range(0x1400, 0x40);
    flCompact();
}

/* Puts the COLLECTION's camera back where it starts: 550 game units back, 105 up, looking at a point 100 units in front
   at the same height. Runs when the model viewer opens (Viewer_Start, CollectionPreview_Run).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Collection_ResetView(void) {
    gCollectionWork->eye[0] = 0.0f;
    gCollectionWork->eye[1] = 0.0f;
    gCollectionWork->eye[2] = 550;
    gCollectionWork->dist = flvecCalcDistance(gCollectionWork->eye, D_00568730);
    gCollectionWork->eye[1] = 105.0f;
    gCollectionWork->unk20CC[0] = gCollectionWork->eye[0];
    gCollectionWork->unk20CC[1] = 105.0f;
    gCollectionWork->unk20CC[2] = gCollectionWork->eye[2] - 100.0f;
    gCollectionWork->cameraOffset[0] = 0.0f;
    gCollectionWork->cameraOffset[1] = 0.0f;
    gCollectionWork->cameraOffset[2] = 0.0f;
}

/* The shop's first steps, once a frame: starts on list 0 with the player's points (at most 999,999,999), then runs the
   screen (Shop_RunState).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Shop_CountPoints(void) {
    switch (gShopWork->step) {
    case 0:
        gShopWork->step++;
        gShopWork->next = 0;
        gShopWork->timer = 30;
        gShopWork->done = 0;
        gShopWork->list = 0;
        gShopWork->points = gShopPoints[0] > 999999999U ? 999999999U : gShopPoints[0];
    case 1:
        Shop_RunState(gShopWork);
        break;
    }
}

/* Runs the shop screen once a frame, by its state (next): 0 open it (its drawing turned on, the fade started); 1 wait
   10 frames; 2 browse the lists; 3 buy; 4 the movies; 5 the music; 6 the "leave?" question; 7 leave.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Shop_RunState(ShopWork *w) {
    /* The buttons pressed this frame, or held long enough to repeat. */
    u16 pad = gMenuPad.pressed | gMenuPad.repeat;

    switch (w->next) {
    case 0:
        /* State 0: open on the current list. */
        w->next++;
        w->sub = 0;
        w->timer = 10;
        w->entries = D_00565520[w->list];
        switch (w->list) {
        case 0:
            w->n = gCollectionWork->unk2254;
            break;
        }
        register_unique_render_callback_up(Shop_DrawScreen);
        w->draw = 1;
        AreaFade_Start(8);
        break;
    case 1:
        if (--w->timer <= 0) {
            w->next++;
        }
        break;
    case 2:
        Shop_BrowseStep(w, pad);
        break;
    case 3:
        Shop_BuyStep(w, pad);
        break;
    case 4:
        Shop_MoviesStep(w, pad);
        break;
    case 5:
        Shop_SoundPlayerStep(w, pad);
        break;
    case 6:
        Shop_LeaveStep(w, pad);
        break;
    case 7:
        Shop_ApplyAndLeave(w, pad);
        break;
    }
}

/* Draws the shop screen each frame: its title, the list and the points, then what the state shows. While browsing: the
   prompts, and the picked extra's two lines of text, its cost and "(obtained)" when it is. When buying, in the movies,
   the music or the "leave?" question: that window, growing open.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Shop_DrawScreen(void) {
    char buf[32];
    ShopWork *w;
    s32 x;
    s32 y;

    /* Only while the shop is the COLLECTION's screen. */
    if (gCollectionWork->mode == 1 && (w = gShopWork) != NULL) {
        Shop_DrawTitle(w);
        if (w->draw != 0) {
            Shop_DrawList(w);
            Shop_DrawPoints(w);
            switch (w->next) {
            case 0:
            case 1:
            case 7:
                break;
            case 2:
                /* Browsing: the prompts, the picked extra's text and its cost. */
                Shop_DrawPrompts(w);
                if (w->unk2B8 != 0 || w->unk2BC != 0) {
                    set_active_font_draw_order(-2);
                    set_active_font_palette_index(0);
                    set_active_font_packed_rgba(0x80808080);
                    if (measure_text_width(w->text[0]) != 0) {
                        set_font_square_size(0x10);
                        set_active_font_cursor_xy(0x1C, 0x134);
                        draw_text_at_cursor(w->text[0]);
                        if (w->list != 1 && measure_text_width(w->text[1]) != 0) {
                            set_active_font_cursor_xy(0x1C, 0x144);
                            draw_text_at_cursor(w->text[1]);
                        }
                        /* Obtained: "(obtained)" in red, placed by the text's language (D_003137DD). */
                        if (w->unk2BC != 0) {
                            if (D_003137DD[0] == 0) {
                                x = 0x134;
                                y = 0x172;
                            } else {
                                x = 0x98;
                                y = 0x178;
                            }
                            set_active_font_packed_rgba(0x80000080);
                            set_active_font_cursor_xy(x, y);
                            draw_text_at_cursor(SHOP_TEXT(kShopObtained, 5)[0]);
                            set_active_font_packed_rgba(0x80808080);
                        }
                        sprintf(buf, D_0056BF10, w->cost, SHOP_TEXT(kShopListPtsUnit, 14)[0]);
                        set_active_font_cursor_xy(JP_PAL_F2(0x120, 0x128), 0x134);
                        draw_text_at_cursor(buf);
                    }
                }
                break;
            case 3:
                /* The windows, each over its growing box. */
                if (w->sub >= 2) {
                    Shop_DrawBuyWindow(w);
                    Shop_DrawGrowingBox(w, 0);
                }
                break;
            case 4:
                if (w->sub != 9) {
                    Shop_DrawMovieList(w);
                    Shop_DrawGrowingBox(w, 3);
                }
                break;
            case 5:
                Shop_DrawSoundPlayer(w);
                Shop_DrawGrowingBox(w, 4);
                break;
            case 6:
                if (w->sub != 9) {
                    Shop_DrawLeavePrompt(w);
                    Shop_DrawGrowingBox(w, 1);
                }
                break;
            }
        }
    }
}

/* Turns to the next list (when next is 1) or the previous one, round the five, with the change sound. The picked square
   stays in the new list's range, and the page shows it. Runs when the player presses a page button while browsing
   (Shop_BrowseStep).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Shop_ChangeList(ShopWork *w, s32 next) {
    s32 t;

    request_bank_twelve_sound_by_event(2);
    if (next == 0) {
        w->list--;
        if (w->list < 0) {
            w->list = 4;
        }
    } else {
        w->list++;
        if (w->list >= 5) {
            w->list = 0;
        }
    }
    /* How many extras the new list has. */
    switch (w->list) {
    case 0:
        w->n = gCollectionWork->unk2254;
        break;
    case 1:
        w->n = gCollectionWork->entryCount;
        break;
    case 3:
        w->n = gCollectionWork->unk2264;
        break;
    case 2:
        w->n = gCollectionWork->unk225C;
        break;
    case 4:
        w->n = gCollectionWork->unk226C;
        break;
    }
    w->text[0][0] = 0;
    w->text[1][0] = 0;
    /* Keep the pick in range and on the shown page (two rows of eight). */
    if (w->sel >= w->n) {
        w->sel = w->n - 1;
    }
    if (w->n < 0x10) {
        w->top = 0;
    } else {
        t = w->sel / 8 * 8;
        if (t + 8 >= w->n) {
            w->top = t - 8;
        } else {
            w->top = t;
        }
    }
    w->entries = D_00565520[w->list];
}

/* While browsing, reads the picked extra: its two lines of text, its cost, its id, and whether it is on sale (row A)
   and obtained (row B of the bought marks). An extra that is neither shows nothing. Each list keeps its extras in its
   own table. Runs each time the cursor moves while browsing, and when the picture or model viewer closes.
   Name: worked out from what it does.

   match: one copy of the cursor per case, and a pointer per list type, build the original's code.

   Games: File 2 only.
   Versions: Japanese. */
void Shop_ReadPickedEntry(ShopWork *w) {
    s32 id;
    s32 a;
    s32 b;
    CollectionFile *f;
    CollectionEntry *e;
    CollectionRow *r;

    switch (w->next) {
    case 2:
        w->text[0][0] = 0;
        w->text[1][0] = 0;
        w->cost = 0;
        w->pickedId = 0;
        w->unk2B8 = 0;
        w->unk2BC = 0;
        id = ItemId((ShopItem *)w->entries, w->sel);
        a = (s8)CollectionFlagsA_IsSetByte(w->list, id);
        b = (s8)CollectionFlagsB_IsSetByte(w->list, id);
        if (a != 0 || b != 0) {
            switch (w->list) {
            case 0:
                {
                u32 i = w->sel;

                if (i < gCollectionWork->unk2254) {
                    f = gCollectionWork->unk2250;

                    f += i;

                    decode_ff_xor_message_string(f->title, w->text[0]);
                    decode_ff_xor_message_string(f->text, w->text[1]);
                    w->cost = f->cost;
                    w->pickedId = id;
                    w->unk2B8 = a;
                    w->unk2BC = b;
                }
            }
                break;
            case 1:
                {
                u32 i = w->sel;

                if (i < gCollectionWork->entryCount) {
                    e = gCollectionWork->unk2248;

                    e += i;

                    decode_ff_xor_message_string(e->title, w->text[0]);
                    decode_ff_xor_message_string(e->text, w->text[1]);
                    w->cost = e->cost;
                    w->pickedId = id;
                    w->unk2B8 = a;
                    w->unk2BC = b;
                }
            }
                break;
            case 2:
                {
                u32 i = w->sel;

                if (i < gCollectionWork->unk225C) {
                    r = gCollectionWork->unk2258;

                    r += i;

                    decode_ff_xor_message_string(r->name, w->text[0]);
                    decode_ff_xor_message_string(r->text, w->text[1]);
                    w->cost = r->cost;
                    w->pickedId = id;
                    w->unk2B8 = a;
                    w->unk2BC = b;
                }
            }
                break;
            case 3:
                {
                u32 i = w->sel;

                if (i < gCollectionWork->unk2264) {
                    r = gCollectionWork->unk2260;

                    r += i;

                    decode_ff_xor_message_string(r->name, w->text[0]);
                    decode_ff_xor_message_string(r->text, w->text[1]);
                    w->cost = r->cost;
                    w->pickedId = id;
                    w->unk2B8 = a;
                    w->unk2BC = b;
                }
            }
                break;
            case 4:
                {
                u32 i = w->sel;

                if (i < gCollectionWork->unk226C) {
                    r = gCollectionWork->unk2268;

                    r += i;

                    decode_ff_xor_message_string(r->name, w->text[0]);
                    decode_ff_xor_message_string(r->text, w->text[1]);
                    w->cost = r->cost;
                    w->pickedId = id;
                    w->unk2B8 = a;
                    w->unk2BC = b;
                }
            }
                break;
            }
        }
        break;
    }
}

/* Browsing the lists, once a frame. Left and right move the pick by one, up and down by a row of eight (the page
   scrolls with it); the page buttons turn the list. Confirm opens an obtained extra in its viewer, or starts buying one
   on sale. Cancel asks whether to leave.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Shop_BrowseStep(ShopWork *w, u16 pad) {
    s32 i;
    u16 id;

    /* Read the picked extra. */
    Shop_ReadPickedEntry(w);
    /* Left and right: one square. */
    if (pad & CTRL_MENU_LEFT) {
        if (--w->sel < 0) {
            w->sel = 0;
        } else {
            request_bank_twelve_sound_by_event(0);
        }
        if (w->top > w->sel) {
            w->top -= 8;
        }
        return;
    } else if (pad & CTRL_MENU_RIGHT) {
        if (++w->sel >= w->n) {
            w->sel = w->n - 1;
        } else {
            request_bank_twelve_sound_by_event(0);
        }
        if (w->top + 0x10 <= w->sel) {
            w->top += 8;
        }
        return;
    } else if (pad & CTRL_MENU_UP) {
        /* Up and down: one row. */
        i = w->sel - 8;
        if (i < 0) {
            i = 0;
            if (w->sel / 8 * 8 == 0) {
                i = w->sel;
            } else {
                request_bank_twelve_sound_by_event(0);
            }
        } else {
            request_bank_twelve_sound_by_event(0);
        }
        w->sel = i;
        if (w->top > w->sel) {
            w->top -= 8;
        }
        return;
    } else if (pad & CTRL_MENU_DOWN) {
        i = w->sel + 8;
        if (i >= w->n) {
            i = w->n - 1;
            if (i / 8 * 8 == w->sel / 8 * 8) {
                i = w->sel;
            } else {
                request_bank_twelve_sound_by_event(0);
            }
        } else {
            request_bank_twelve_sound_by_event(0);
        }
        w->sel = i;
        if (w->top + 0x10 <= w->sel) {
            w->top += 8;
        }
        return;
    } else if (pad & CTRL_MENU_PREV_PAGE) {
        /* The page buttons: the other lists. */
        Shop_ChangeList(w, 0);
    } else if (pad & CTRL_MENU_NEXT_PAGE) {
        Shop_ChangeList(w, 1);
    } else {
        /* Confirm: an obtained extra opens in its list's viewer... */
        if (pad & PAD_OK) {
            id = ItemId((ShopItem *)w->entries, w->sel);
            if (CollectionFlagsB_IsSetByte(w->list, id)) {
                switch (w->list) {
                case 0:
                    request_bank_twelve_sound_by_event(1);
                    CollectionPictures_Enter(w->sel);
                    return;
                case 1:
                    request_bank_twelve_sound_by_event(1);
                    CollectionPreview_Enter(w->sel);
                    return;
                case 3:
                    request_bank_twelve_sound_by_event(1);
                    Shop_GoToState5(w, w->sel);
                    return;
                case 2:
                    request_bank_twelve_sound_by_event(1);
                    Shop_GoToState4(w, w->sel);
                    return;
                case 4:
                    return;
                }
            }
            /* ...one on sale starts buying it (state 3). */
            if (CollectionFlagsA_IsSetByte(w->list, id)) {
                request_bank_twelve_sound_by_event(1);
                w->next = 3;
                w->sub = 0;
                w->subStep = 0;
                return;
            }
        }
        /* Cancel: "return to the title screen?" (state 6). */
        if (gMenuPad.pressed & PAD_BACK) {
            w->next = 6;
            w->sub = 0;
            request_bank_twelve_sound_by_event(7);
        }
    }
}

/* Buying an extra, a step a frame (sub): 0-1 wait; 2 the window grows open; 3 the "get it?" question; 4 the points
   count down; 5 after "not enough points", ask again; 6 wait; 7 the window closes and browsing goes on.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Shop_BuyStep(ShopWork *w, u16 pad) {
    switch (w->sub) {
    case 0:
        w->sub++;
        w->timer = 1;
        w->unk80 = 0;
        break;
    case 1:
        if (--w->timer <= 0) {
            w->sub++;
            w->subStep = 0;
            w->cursor = 1;
        }
        break;
    case 2:
        if (w->subStep == 0) {
            w->subStep++;
            w->anim = 0;
        }
        if (Shop_AnimateWindow(w, 0) != 0) {
            w->sub++;
            w->subStep = 0;
        }
        break;
    case 3:
        Shop_ConfirmPurchase(w, pad);
        break;
    case 4:
        Shop_CountPointsDown(w, pad);
        break;
    case 5:
        if (--w->timer <= 0) {
            w->sub = 3;
            w->unk84 = 0;
        }
        break;
    case 6:
        if (--w->timer <= 0) {
            w->sub++;
            w->subStep = 0;
        }
        break;
    case 7:
        if (w->subStep == 0) {
            w->subStep++;
            w->anim = 0;
        }
        if (Shop_AnimateWindow(w, 1) != 0) {
            w->next = 2;
            w->sub = 2;
            w->subStep = 0;
        }
        break;
    }
}

/* The "get it?" question: left and right move between Yes and No. Yes buys the extra when the points cover its cost
   (the count-down speed comes from the cost), or shows "not enough points" for 30 frames. No or cancel closes it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Shop_ConfirmPurchase(ShopWork *w, u16 pad) {
    u32 v;

    if (pad & (CTRL_MENU_LEFT | CTRL_MENU_RIGHT)) {
        w->cursor ^= 1;
        request_bank_twelve_sound_by_event(0);
    }
    if (pad & PAD_OK) {
        if (w->cursor == 0) {
            if (w->points >= w->cost) {
                w->sub++;
                w->points = gShopPoints[0] > 999999999U ? 999999999U : gShopPoints[0];
                w->countEnd = w->points - w->cost;
                w->speed = w->cost / 37;
                if (w->speed < 7) {
                    w->speed = 7;
                } else if (w->speed % 10 < 2) {
                    w->speed += 2;
                }
                request_bank_twelve_sound_by_event(1);
            } else {
                w->sub += 2;
                w->timer = 30;
                w->unk84 = 1;
                request_bank_twelve_sound_by_event(8);
            }
        } else {
            w->sub = 6;
            w->subStep = 0;
            w->timer = 5;
            request_bank_twelve_sound_by_event(7);
        }
        return;
    }
    if (pad & PAD_BACK) {
        w->sub = 6;
        w->subStep = 0;
        w->timer = 5;
        request_bank_twelve_sound_by_event(7);
    }
}

/* Counts the points down, one step a frame, with a ticking sound; confirm jumps to the end. At the end the extra is
   obtained and the new points are kept.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Shop_CountPointsDown(ShopWork *w, u16 pressed) {
    w->points -= w->speed;
    if (w->points <= w->countEnd || (pressed & PAD_OK)) {
        w->sub = 6;
        w->timer = 10;
        gShopPoints[0] = w->countEnd;
        w->points = w->countEnd;
        Collection_SetFlag(w->list, w->pickedId, 1);
        w->done = 1;
    }
    request_bank_twelve_sound_by_event(3);
}

/* Opens a window (closing 0) or closes it (closing 1), a step a frame, with a box that covers it. Opening: the box
   grows across, then down, then fades out to show the window. Closing: the box fades in, then shrinks down, then
   across. Answers 1 when done. Runs each frame the buy, leave, movies or music window opens or closes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Shop_AnimateWindow(ShopWork *w, s32 closing) {
    s32 done = 0;

    /* Closing: fade the box in, shrink it down, then across. */
    if (closing != 0) {
        switch (w->anim) {
        case 0:
            w->anim++;
            w->unk70 = 0;
            w->unk74 = 0;
            w->alpha = 0;
            w->unk80 = 1;
            request_bank_twelve_sound_by_event(6);
            break;
        case 1:
            if (w->alpha >= 0xDF) {
                w->anim++;
                w->alpha = 0xFF;
                w->unk80 = 0;
            } else {
                /* Fade the box in, an eighth at a time. */
                w->alpha += 0x20;
            }
            break;
        case 2:
            if (++w->unk74 >= 3) {
                w->anim++;
                w->unk74 = 3;
            }
            break;
        case 3:
            if (++w->unk70 >= 4) {
                w->alpha = 0;
                done = 1;
            }
            break;
        }
    } else {
        /* Opening: grow the box across, then down, then fade it out. */
        switch (w->anim) {
        case 0:
            w->anim++;
            w->unk70 = 4;
            w->unk74 = 3;
            w->alpha = 0xFF;
            w->unk80 = 0;
            request_bank_twelve_sound_by_event(5);
            break;
        case 1:
            if (--w->unk70 <= 0) {
                w->anim++;
                w->unk70 = 0;
            }
            break;
        case 2:
            if (--w->unk74 <= 0) {
                w->anim++;
                w->unk74 = 0;
                w->unk80 = 1;
            }
            break;
        case 3:
            if (w->alpha <= 0x40) {
                w->alpha = 0;
                done = 1;
                w->unk80 = 2;
            } else {
                w->alpha -= 0x20;
            }
            break;
        }
    }
    return done;
}

#pragma push
#pragma opt_propagation off
/* Draws the three prompts along the bottom of the screen: "change list", "OK", "back".
   Name: worked out from what it does.

   Runs every frame while the shop is up (Shop_DrawScreen).

   match: built with one compiler setting off (constant propagation), as the original; with it on the code comes
   out different.

   Games: File 2 only.
   Versions: Japanese. */
void Shop_DrawPrompts(ShopWork *w) {
    char **prompt;

    draw_collection_layout_spritesF2(D_00565FA4, gCollectionFonts, 3, -1);
    prompt = SHOP_TEXT(kShopPrompts, 15);
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    set_font_square_size(0x12);
    set_active_font_cursor_xy(JP_US_PAL_F2(0xC8, 0xC0, 0x80), JP_WEST_F2(0x1A8, 0x1A0));
    draw_text_at_cursor(prompt[0]);
    set_active_font_cursor_xy(JP_US_PAL_F2(0x160, 0x168, 0x158), JP_WEST_F2(0x1A8, 0x1A0));
    draw_text_at_cursor(prompt[1]);
#ifdef VERSION_F2_PAL
    prompt += 2;
#endif
    set_active_font_cursor_xy(JP_US_PAL_F2(0x1B8, 0x1BE, 0x1DF), JP_WEST_F2(0x1A8, 0x1A0));
    draw_text_at_cursor(prompt[LAST_LINE]);
}
#pragma pop

/* Draws a scroll bar: a knob of (rows - steps) blocks, each 8 dots high (at least one block), at x. As the list moves
   from its top (pos 0) to its end (pos = steps), the knob moves down from y over the bar's height h less the knob's
   own length. The shop's list, movie and music windows draw one each frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Shop_DrawScrollBar(void *list, s16 x, s16 y, s32 rows, s32 steps, s32 pos, s32 h) {
    MenuText2 rec = gCollectionLayout[103];
    s32 i;
    s32 n;

    rec.x = x;
    n = (s16)rows - (s16)steps;
    if (n <= 0) {
        n = 1;
    }
    rec.y = (f32)pos * ((f32)((s16)h - n * 8) / (f32)steps);
    rec.y += y;
    for (i = 0; i < n; i++) {
        draw_collection_layout_spritesF2(&rec, gCollectionFonts, 1, -1);
        rec.y += 8;
    }
}

#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off
/* Draws the "return to the title screen?" window and, once it is open (its window step at 2), the cursor and Yes / No.
   The question's text table (kShopLeaveQuestion, read here as D_00568488) has one line: its second and third lines
   are kShopYesNo's two words, read past its end. Runs every frame while the shop is up (Shop_DrawScreen).
   Name: worked out from what it does.

   match: built with two compiler settings off (the #pragma lines above), as the original.

   Games: File 2 only.
   Versions: Japanese. */
void Shop_DrawLeavePrompt(ShopWork *w) {
    MenuText2 rec;
    char **msg;

    switch (w->unk80) {
    case 1:
        draw_collection_layout_spritesF2(D_00565F18, gCollectionFonts, 9, -1);
        break;
    case 2:
        draw_collection_layout_spritesF2(D_00565F18, gCollectionFonts, 9, -1);
        rec = gCollectionLayout[63];
        rec.y = 0xDC;
        if (w->cursor != 0) {
            rec.x += 0x80;
        }
        draw_collection_layout_spritesF2(&rec, gCollectionFonts, 1, -1);
        msg = SHOP_TEXT(D_00568488, 2);
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        set_font_square_size(0x14);
        set_active_font_cursor_xy((0x280 - measure_text_width(msg[0]) * 20 / 2) / 2, 0xC8);
        draw_text_at_cursor(msg[0]);
        set_active_font_cursor_xy(0xEE, 0xDC);
        draw_text_at_cursor(msg[1]);
#ifdef VERSION_F2_PAL
        msg += 2;
#endif
        set_active_font_cursor_xy(0x16E, 0xDC);
        draw_text_at_cursor(msg[LAST_LINE]);
        break;
    }
}
#pragma pop

/* Draws the five list tabs dim, then the picked list's tab lit. Runs every frame while the list shows (Shop_DrawList).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Shop_DrawTabs(ShopWork *w) {
    s8 i;

    for (i = 4; i >= 0; i--) {
        draw_collection_layout_spritesF2(&gCollectionLayout[D_00568870[0][i][0]], gCollectionFonts, 1, 0xFF808080);
        draw_collection_layout_spritesF2(&gCollectionLayout[D_00568870[0][i][1]], gCollectionFonts, 1, 0xFF808080);
    }
    draw_collection_layout_spritesF2(&gCollectionLayout[D_00568870[1][w->list][0]], gCollectionFonts, 1, -1);
    draw_collection_layout_spritesF2(&gCollectionLayout[D_00568870[1][w->list][1]], gCollectionFonts, 1, -1);
}

/* Draws the list: the window, the tabs, the list's title, the scroll bar and the cursor, then the page's 16 squares in
   two rows of eight. Each square shows its extra's picture once it is on sale or obtained (else a blank), a mark when
   obtained, its frame and its number (up to 999). Runs every frame while the shop is up (Shop_DrawScreen).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Shop_DrawList(ShopWork *w) {
    MenuText2 icon;
    MenuText2 frame;
    MenuText2 digit;
    MenuText2 mark;
    MenuText2 cursor;
    s32 k;
    s32 row;
    s32 bought;
    s32 opened;
    s32 j;
    s32 i;
    s32 div;
    ShopItem *e;
    s16 x;

    draw_collection_layout_spritesF2(&gCollectionLayout[6], gCollectionFonts, 3, -1);
    Shop_DrawTabs(w);
    draw_collection_layout_spritesF2(&gCollectionLayout[9], gCollectionFonts, 4, -1);
    draw_collection_layout_spritesF2(&gCollectionLayout[w->list + 0x11], gCollectionFonts, 1, -1);
    draw_collection_layout_spritesF2(&gCollectionLayout[13], gCollectionFonts, 4, -1);
    /* The scroll bar, by how many rows the list has. */
    if ((s16)w->n > 0) {
        s32 c = (s16)w->n;
        s32 rows = (s16)(c / 8 + !!(c % 8) - 2);

        if (rows < 0) {
            rows = 0;
        }
        Shop_DrawScrollBar(w, 0x25C, 0x8E, 0xC, rows, (s16)(w->top / 8), 0x60);
    }
    /* The cursor on the picked square. */
    if (D_00564938[w->list] > 0 && !(w->unk2C & 1)) {
        cursor = gCollectionLayout[47];
        k = w->sel - w->top;
        if (k / 8 != 0) {
            cursor.y += 0x48;
        }
        cursor.x += (s16)(k % 8 * 0x48);
        draw_collection_layout_spritesF2(&cursor, gCollectionFonts, 1, -1);
    }
    icon = D_00567240;
    frame = gCollectionLayout[43];
    digit = gCollectionLayout[44];
    mark = gCollectionLayout[45];
    i = w->top;
    e = (ShopItem *)w->entries;
    e += i;
    /* The 16 squares; the second row starts at the ninth. */
    for (row = 0; row < 16; row++, i++, e++) {
        if (!(i < w->n)) {
            break;
        }
        if (row == 8) {
            icon = D_00567240;
            icon.y += 0x48;
            frame = gCollectionLayout[43];
            frame.y += 0x48;
            digit = gCollectionLayout[44];
            digit.y += 0x48;
            mark = gCollectionLayout[45];
            mark.y += 0x48;
        }
        bought = CollectionFlagsA_IsSetByte(w->list, e->id);
        opened = CollectionFlagsB_IsSetByte(w->list, e->id);
        /* The picture: each list's pictures start at their own number. */
        if (opened != 0 || bought != 0) {
            icon.id = e->picture;
            switch (w->list) {
            case 0:
                icon.id += 1;
                break;
            case 1:
                icon.id += 0x92;
                break;
            case 2:
                icon.id += 0xDA;
                break;
            case 3:
                icon.id += 0x16C;
                break;
            case 4:
                icon.id += 0x17A;
                break;
            }
            draw_collection_layout_spritesF2(&icon, D_00565FE0, 1, -1);
        } else {
            icon.id = 0;
            draw_collection_layout_spritesF2(&icon, D_00565FE0, 1, -1);
        }
        icon.x += 0x48;
        if (opened != 0) {
            draw_collection_layout_spritesF2(&mark, gCollectionFonts, 1, -1);
        }
        mark.x += 0x48;
        draw_collection_layout_spritesF2(&frame, gCollectionFonts, 1, -1);
        frame.x += 0x48;
        /* The square's number, three digits. */
        k = i + 1;          /* match: the cursor's own variable holds the entry's number here, as the original */
        if (k >= 999) {
            k = 999;
        }
        x = digit.x;
        for (div = 100, j = 0; j < 3; j++) {
            digit.id = k / div % 10 + 0x24;
            draw_collection_layout_spritesF2(&digit, gCollectionFonts, 1, -1);
            div /= 10;
            digit.x += 8;
        }
        digit.x = x + 0x48;
    }
}

#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off
/* Draws the buying window: once open (its window step at 2), "get it?", Yes / No, the extra's two lines of text and its
   cost. When the points fall short, "not enough points" shows over it. Runs every frame while the shop is up
   (Shop_DrawScreen).
   Name: worked out from what it does.

   match: built with two compiler settings off (the #pragma lines above), as the original.
   @bug: in the C, the line's height (y) is set only when the first line shows; the original sets it either way, in
   the step the processor runs just after a jump, so the C reads differently from what the game does.

   Games: File 2 only.
   Versions: Japanese. */
void Shop_DrawBuyWindow(ShopWork *w) {
    char text[256];
#ifndef VERSION_F2_PAL
    char conv[256];
#endif
    MenuText2 rec;
    char **msg;
    s32 y;
    s32 cost;
    char *line;

    switch (w->unk80) {
    case 1:
        draw_collection_layout_spritesF2(&gCollectionLayout[48], gCollectionFonts, 9, -1);
        break;
    case 2:
        draw_collection_layout_spritesF2(&gCollectionLayout[48], gCollectionFonts, 9, -1);
        rec = gCollectionLayout[63];
        if (w->cursor != 0) {
            rec.x += 0x80;
        }
        draw_collection_layout_spritesF2(&rec, gCollectionFonts, 1, -1);
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        set_font_square_size(0x14);
        msg = SHOP_TEXT(kShopBuyQuestion, 6);
        set_active_font_cursor_xy((0x280 - measure_text_width(msg[0]) * 20 / 2) / 2, 0xE6);
        draw_text_at_cursor(msg[0]);
        msg = SHOP_TEXT(kShopYesNo, 3);
        set_active_font_cursor_xy(0xEE, 0xFA);
        draw_text_at_cursor(msg[0]);
        set_active_font_cursor_xy(0x16E, 0xFA);
        draw_text_at_cursor(msg[1]);
        set_font_square_size(0x10);
        line = w->text[0];
        if (measure_text_width(line) != 0) {
            y = 0xA8;
            set_active_font_packed_rgba(0x80008000);
            set_active_font_cursor_xy(0x6E, y);
            draw_text_at_cursor(line);
        }
        if (w->list != 1) {
            line = w->text[1];
            if (measure_text_width(line) != 0) {
                set_active_font_packed_rgba(0x80008000);
                set_active_font_cursor_xy(0x6E, (s16)((s16)y + 0x10));
                draw_text_at_cursor(line);
            }
        }
        set_font_square_size(0x14);
        set_active_font_cursor_xy(0x1E0, 0xA8);
        draw_text_at_cursor(SHOP_TEXT(kShopBuyPtsUnit, 13)[0]);
        cost = w->cost;
        if (cost <= 0) {
            cost = 0;
        }
        sprintf(text, D_0056BF60, cost);
#ifndef VERSION_F2_PAL
        Text_WidenToDoubleByte(text, conv);
#endif
        set_active_font_cursor_xy(JP_PAL_F2(0x140, 0x186), 0xA8);
        draw_text_at_cursor(JP_PAL_F2(conv, text));
        break;
    }
    set_active_font_packed_rgba(0x80808080);
    if (w->unk84 != 0) {
        draw_collection_layout_spritesF2(&gCollectionLayout[57], gCollectionFonts, 6, -1);
        set_active_font_cursor_xy(JP_WEST_F2(0x148, 0x12A), 0x114);
        draw_text_at_cursor(SHOP_TEXT(kShopNotEnoughPoints, 1)[0]);
    }
}
#pragma pop

/* match: built at the compiler's level 4, as File 1's draw_collection_animated_modal_frame, with the locals in
   this order, as the original. */
#pragma push
#pragma optimization_level 4
/* Draws window k's box as it grows or shrinks: unk70 runs from 0 (full width) to 4 (no width), a quarter less each
   step; unk74 runs from 0 (full height) to 3 (2 dots high), a third less each step; alpha is how solid it is (0
   none, 255 solid). Nothing shows at alpha 0. Runs every frame while the shop is up (Shop_DrawScreen).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Shop_DrawGrowingBox(ShopWork *w, s32 k) {
    u16 cw;
    s32 m;
    u16 ch;
    u16 x;
    u16 dw;
    MenuText2 t;
    u16 h;

    if (w->alpha != 0) {
        cw = D_00568890[k].w;
        if (w->unk70 >= 4) {
            dw = 0;
        } else {
            dw = cw - (u16)(((u32)cw >> 2) * w->unk70);
        }
        x = (u16)(((u32)cw >> 1) + D_00568890[k].x) - ((u32)dw >> 1);
        ch = D_00568890[k].h;
        m = w->unk74;
        if (m >= 3) {
            h = 2;
        } else {
            h = ch - (u16)(ch / 3 * m);
        }
        t.y = (u16)(((u32)ch >> 1) + D_00568890[k].y) - ((u32)h >> 1);
        t.w = dw;
        t.x = x;
        t.h = h;
        t.id = 0;
        t.kind = 1;
        t.flip = 0;
        draw_collection_layout_spritesF2(&t, gCollectionFonts, 1, (w->alpha << 24) | 0xFFFFFF);
    }
}
#pragma pop

/* Sorts the obtained movies (list 2) into their scenario groups (up to seven), in the order they come, keeping the
   picked movie picked. Then it sets which groups and rows show first (four at a time).
   Name: worked out from what it does.

   Runs when the player opens the movies window (Shop_MoviesStep).

   match: the locals each do two jobs (i counts two loops, slot holds the found group and later the count, c points
   at the group's id and then its count) and the two places are worked out in two different ways, as the original
   does; docs/MATCHING_HABITS.md, "MWCC's register rules", says why.

   Games: File 2 only.
   Versions: Japanese. */
void Shop_GroupMovies(ShopWork *w) {
    ShopUnlock *u;
    u16 count;
    u16 i;
    u16 j;
    u16 k;
    ShopGroup *g;
    s16 slot;
    s16 *c;
    s16 n;

    /* Start with no groups. */
    for (i = 0; i < 7; i++) {
        w->groups[i].id = -1;
        w->groups[i].n = 0;
    }
    w->group = 0;
    w->row = 0;
    w->groupTop = 0;
    w->rowTop = 0;
    u = gShopMovies;
    count = D_0056493C[0];
    /* Each obtained movie joins its scenario's group (a new group when it is the first). */
    for (i = 0; i < count; i++, u++) {
        if (Collection_IsFlagSet(2, u->id) != 0) {
            for (j = 0; j < 7; j++) {
                s8 grp;

                c = &w->groups[j].id;
                grp = gShopMovieScenes[u->show].group;
                if (*c == grp || *c == -1) {
                    *c = grp;
                    break;
                }
            }
            slot = (s16)j;
            if (slot != 7) {
                c = &w->groups[(s16)j].n;
                n = *c;
                if (i == w->sel) {
                    w->group = slot;
                    w->row = n;
                }
                w->groups[slot].rows[n] = u->show;
                *c = n + 1;
            }
        }
    }
    /* Count the groups, and scroll so the picked group and row show. */
    g = w->groups;
    for (k = 0; k < 7; k++, g++) {
        if (g->id == -1) {
            break;
        }
    }
    slot = k;
    if (slot < 4) {
        w->groupTop = 0;
    } else if (slot - w->group >= 4) {
        w->groupTop = w->group;
    } else {
        w->groupTop = slot - 4;
    }
    w->nGroups = slot;
    if (w->groups[w->group].n < 4) {
        w->rowTop = 0;
    } else if (w->groups[w->group].n - w->row >= 4) {
        w->rowTop = w->row;
    } else {
        w->rowTop = w->groups[w->group].n - 4;
    }
}

/* The movies' window, a step a frame (sub): 0-2 open it with the movies grouped by scenario, on the picked movie's
   group; 8 pick a movie; 9 play it; 3 (cancel from 8) pick a scenario; 10-11 close the window and go back to browsing.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Shop_MoviesStep(ShopWork *w, u16 pad) {
    switch (w->sub) {
    case 0:
        w->sub++;
        w->subStep = 0;
        w->timer = 5;
        w->alpha = 0;
        w->unk7C = 0;
        Shop_GroupMovies(w);
        break;
    case 1:
        if (--w->timer <= 0) {
            w->sub++;
            w->subStep = 0;
        }
        break;
    case 2:
        if (w->subStep == 0) {
            w->subStep++;
            w->anim = 0;
        }
        if (Shop_AnimateWindow(w, 0) != 0) {
            w->sub = 8;
            w->subStep = 0;
        }
        break;
    case 3:
        /* Step 3: up and down pick the scenario; confirm opens its movies; cancel closes. */
        if (pad & CTRL_MENU_UP) {
            if (w->group > 0) {
                w->group--;
                request_bank_twelve_sound_by_event(0);
            } else {
                w->group = 0;
            }
            if (w->groupTop > w->group) {
                if (--w->groupTop < 0) {
                    w->groupTop = 0;
                }
            }
        } else if (pad & CTRL_MENU_DOWN) {
            if (w->group < w->nGroups - 1) {
                w->group++;
                request_bank_twelve_sound_by_event(0);
            } else {
                w->group = w->nGroups - 1;
            }
            if (w->groupTop + 4 <= w->group) {
                w->groupTop++;
            }
        }
        if (gMenuPad.pressed & PAD_OK) {
            w->sub = 8;
            w->rowTop = 0;
            w->row = 0;
            request_bank_twelve_sound_by_event(1);
        } else if (gMenuPad.pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(7);
            w->sub = 10;
            w->subStep = 0;
            w->timer = 5;
        }
        break;
    case 8:
        /* Step 8: up and down pick the movie; confirm plays it (the screen's drawing stops); cancel goes back. */
        if (pad & CTRL_MENU_UP) {
            if (w->row > 0) {
                w->row--;
                request_bank_twelve_sound_by_event(0);
            } else {
                w->row = 0;
            }
            if (w->rowTop > w->row) {
                if (--w->rowTop < 0) {
                    w->rowTop = 0;
                }
            }
        } else if (pad & CTRL_MENU_DOWN) {
            if (w->row < w->groups[w->group].n - 1) {
                w->row++;
                request_bank_twelve_sound_by_event(0);
            } else {
                w->row = w->groups[w->group].n - 1;
            }
            if (w->rowTop + 4 <= w->row) {
                w->rowTop++;
            }
        }
        if (gMenuPad.pressed & PAD_OK) {
            unregister_render_callback(draw_scrolling_menu_background);
            unregister_render_callback(Shop_DrawScreen);
            w->sub++;
            w->subStep = 0;
            w->unk7C = 1;
            request_bank_twelve_sound_by_event(1);
        } else if (gMenuPad.pressed & PAD_BACK) {
            w->sub = 3;
            w->subStep = 0;
            request_bank_twelve_sound_by_event(7);
        }
        break;
    case 9:
        /* Step 9: play it. */
        Shop_PlayMovie(w, pad);
        break;
    case 10:
        if (--w->timer <= 0) {
            w->sub++;
            w->subStep = 0;
        }
        break;
    case 11:
        if (w->subStep == 0) {
            w->subStep++;
            w->anim = 0;
        }
        w->text[0][0] = 0;
        w->text[1][0] = 0;
        if (Shop_AnimateWindow(w, 1) != 0) {
            Shop_BackToState2(w);
        }
        break;
    }
}

#pragma push
#pragma opt_propagation off
/* Plays the picked movie with its subtitles, a step a frame, until it ends or the player presses confirm or cancel.
   Then the COLLECTION's screen comes back. Movie 0 stops by itself once the COLLECTION's clock passes 6,216 thirtieths
   of a second (about 207 seconds); movie 137 (0x89) is followed by a second one, set in a small table. Runs every
   frame while a movie from the movies window plays (Shop_MoviesStep).
   Name: worked out from what it does.

   match: built with one compiler setting off (constant propagation), as the original.

   Games: File 2 only.
   Versions: Japanese. */
void Shop_PlayMovie(ShopWork *w, u16 pad) {
    ShopShow *e;

    switch (w->subStep) {
    case 0:
        /* Step 0: free the models, stop the music, start the subtitles. */
        Collection_FreeModels(0);
        D_0024B07C = w->groups[w->group].rows[w->row];
        Options_SetFrameWait(1);
        stop_three_stream_channels();
        w->unk98 = 0;
        w->unk9C = 0;
        w->subStep++;
        w->timer = 10;
        gCollectionWork->unk22E0 = 0;
        e = &gShopMovieScenes[D_0024B07C];
        MovieSubtitles_Start(e->a, e->b, e->c, e->d);
        break;
    case 1:
        if (--w->timer == 0) {
            w->subStep++;
        }
        break;
    case 2:
        /* Step 2: start the movie; when it cannot start, go back. */
        if (start_recorded_scene(&gShopMovieScenes[D_0024B07C].a) == -1) {
            w->subStep = 6;
        } else {
            w->subStep++;
            w->timer = 0;
        }
        break;
    case 3:
        /* Step 3: wait for it to be ready (at most 150 frames). */
        if (wait_scene_stream_ready() != 0) {
            w->subStep++;
        } else {
            w->timer++;
            if (w->timer > 0x96) {
                Lists_StopMusicAndMovie();
                w->timer = 10;
                w->subStep = 4;
            }
        }
        break;
    case 4:
        /* Step 4: play until it ends or a button stops it. */
        MovieSubtitles_Tick();
        if (finish_scene_when_movie_ends() != 0) {
            w->timer = 10;
            w->subStep++;
        } else if ((D_0024B07C == 0 && gCollectionWork->unk22E0 / 60 * 30 >= 0x1848)
                   || (gMenuPad.pressed & (PAD_OK | PAD_BACK))) {
            clear_message_queue();
            unregister_render_callback(draw_queued_messages);
            Lists_StopMusicAndMovie();
            w->timer = 10;
            w->subStep++;
        }
        break;
    case 5:
        /* Step 5: the second movie after 0x89. */
        if (--w->timer == 0) {
            if (D_0024B07C == 0x89) {
                e = &D_00249698;
                MovieSubtitles_Start(e->a, e->b, e->c, e->d);
                if (start_recorded_scene(&D_00249698.a) == -1) {
                    w->subStep++;
                    w->timer = 0x10;
                } else {
                    w->subStep = 3;
                    w->timer = 0;
                }
                D_0024B07C = -1;
            } else {
                w->subStep++;
                w->timer = 0x10;
            }
        }
        break;
    case 6:
        /* Step 6: bring the COLLECTION's screen and the models back. */
        if (--w->timer == 0) {
            clear_message_queue();
            unregister_render_callback(draw_queued_messages);
            load_font_and_start_text_list(7);
            register_unique_render_callback_up(draw_scrolling_menu_background);
            register_unique_render_callback_up(Shop_DrawScreen);
            gOptionsScenario[0] = 0xFFFF;
            select_room_archive(gOptionsScenario[0]);
            w->sub = 8;
            w->subStep = 0;
            Options_SetFrameWait(0);
            initialize_model_part_record_arena(0x400);
            gCollectionWork->motionLoaded = 0;
            Viewer_Start(0);
            gOptions.inGame = 0;
        }
        break;
    }
}
#pragma pop

/* Number i of a list of whole numbers (each 2 bytes). The sound player reads its music list with it
   (Shop_SoundPlayerStep).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline s16 At16(s16 *p, s32 i) {
    return p[i];
}

/* The music window, a step a frame (sub): 0-2 open it with its tracks listed (UnlockList_Build); 3 pick a track and its
   version, and play it; 4-5 close the window and go back to browsing. Tracks 0-5 are streamed music: the music playing
   fades out first, and a button stops the track.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Shop_SoundPlayerStep(ShopWork *w, u16 pad) {
    s16 *u;

    switch (w->sub) {
    case 0:
        w->sub++;
        w->subStep = 0;
        w->timer = 5;
        w->alpha = 0;
        w->unk7C = 0;
        w->unk90 = 0;
        UnlockList_Build(w);
        break;
    case 1:
        if (--w->timer <= 0) {
            w->sub++;
            w->subStep = 0;
        }
        break;
    case 2:
        if (w->subStep == 0) {
            w->subStep++;
            w->anim = 0;
        }
        if (Shop_AnimateWindow(w, 0) != 0) {
            w->sub++;
            w->subStep = 0;
        }
        break;
    case 3:
        /* Step 3: up and down pick a track; left and right its version; confirm plays it; cancel closes. */
        switch (w->subStep) {
        case 0:
            if (pad & CTRL_MENU_UP) {
                if (w->pick > 0) {
                    w->pick--;
                    request_bank_twelve_sound_by_event(0);
                } else {
                    w->pick = 0;
                }
                if (w->pickTop > w->pick) {
                    if (--w->pickTop < 0) {
                        w->pickTop = 0;
                    }
                }
            } else if (pad & CTRL_MENU_DOWN) {
                if (w->pick < w->nShown - 1) {
                    w->pick++;
                    request_bank_twelve_sound_by_event(0);
                } else {
                    w->pick = w->nShown - 1;
                }
                if (w->pickTop + 4 <= w->pick) {
                    w->pickTop++;
                }
            }
            u = D_00568440[w->shown[w->pick].id];
            if (pad & CTRL_MENU_LEFT) {
                request_bank_twelve_sound_by_event(2);
                if (--w->shown[w->pick].setting < 0) {
                    w->shown[w->pick].setting = u[0] - 1;
                }
            } else if (pad & CTRL_MENU_RIGHT) {
                request_bank_twelve_sound_by_event(2);
                if (++w->shown[w->pick].setting >= u[0]) {
                    w->shown[w->pick].setting = 0;
                }
            }
            if (gMenuPad.pressed & PAD_OK) {
                request_bank_twelve_sound_by_event(1);
                w->unk7C = 1;
                u = D_00568440[w->shown[w->pick].id];
                if (w->shown[w->pick].id < 6) {
                    w->subStep++;
                    w->unk90 = 1;
                    configure_stream_channel_level_ramp(0, 0, 0xA);
                    w->timer = 0xF;
                } else {
                    play_sound_table_entry(u[1], At16(u, w->shown[w->pick].setting + 2));
                }
            } else if (gMenuPad.pressed & PAD_BACK) {
                request_bank_twelve_sound_by_event(7);
                w->sub++;
                w->subStep = 0;
                w->timer = 5;
            }
            break;
        case 1:
            /* A streamed track: after the fade, play it. */
            if (--w->timer <= 0) {
                w->subStep++;
                u = D_00568440[w->shown[w->pick].id];
                play_sound_table_entry(u[1], At16(u, w->shown[w->pick].setting + 2));
            }
            break;
        case 2:
            /* Confirm or cancel stops it, with a fade. */
            if (gMenuPad.pressed & (PAD_OK | PAD_BACK)) {
                w->subStep++;
                w->timer = 0xF;
                configure_stream_channel_level_ramp(0, 0, 0x14);
            }
            break;
        case 3:
            if (--w->timer <= 0) {
                w->subStep = 0;
                w->unk90 = 0;
            }
            break;
        }
        break;
    case 4:
        /* Close: stop the track played. */
        if (--w->timer <= 0) {
            w->sub++;
            w->subStep = 0;
            if (w->unk7C != 0) {
                play_sound_table_entry(-1, 0);
            }
        }
        break;
    case 5:
        if (w->subStep == 0) {
            w->subStep++;
            w->anim = 0;
        }
        w->text[0][0] = 0;
        w->text[1][0] = 0;
        if (Shop_AnimateWindow(w, 1) != 0) {
            Shop_BackToState2(w);
        }
        break;
    }
}

/* Draws the music window: once open, the cursor's bar, four tracks from the first shown with their version numbers, the
   scroll bar, and the prompts ("play", "hide the window", "BGM playing", "STOP").
   Name: worked out from what it does.

   Runs every frame while the shop is up (Shop_DrawScreen); it draws only while the music window is open.

   match: one variable holds the width and then the name's place across, as the original.

   Games: File 2 only.
   Versions: Japanese. */
void Shop_DrawSoundPlayer(ShopWork *w) {
    char buf[256];
    MenuText2 rec;
    u32 i;
    s32 width;
    s32 n;
    s32 k;
    s32 idx;

    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    set_font_square_size(0x10);
    switch (w->unk80) {
    case 1:
        draw_collection_layout_spritesF2(&gCollectionLayout[88], gCollectionFonts, 0xB, -1);
        break;
    case 2:
        draw_collection_layout_spritesF2(&gCollectionLayout[88], gCollectionFonts, 3, -1);
        if (w->unk90 == 0) {
            rec = gCollectionLayout[105];
            rec.y += (s16)((w->pick - w->pickTop) * 0x18);
            draw_shaded_boxes(&rec, gCollectionFonts, 1, 0, 0xFFFF0000, 0, 0xFFFF0000);
            rec = gCollectionLayout[125];
            rec.y += (s16)((w->pick - w->pickTop) * 0x18);
            draw_shaded_boxes(&rec, gCollectionFonts, 1, 0xFFFF0000, 0, 0xFFFF0000, 0);
        }
        draw_collection_layout_spritesF2(&gCollectionLayout[91], gCollectionFonts, 8, -1);
        n = w->nShown - 4;
        if (n < 0) {
            n = 0;
        }
        Shop_DrawScrollBar(w, 0x204, 0xB8, 7, (s16)n, (s16)w->pickTop, 0x38);
        for (i = 0; i < 4; i++) {
            idx = w->pickTop + i;
            if (idx >= w->nShown) {
                break;
            }
            func_0054D140(w, w->shown[idx].id);
            strcpy(buf, w->text[0]);
            width = measure_text_width(buf);
            if (width != 0) {
                width = (0x280 - width * 8) / 2;
                set_active_font_cursor_xy(width - 0x3C, i * 0x18 + 0xAA);
                draw_text_at_cursor(buf);
            }
            k = w->shown[idx].setting;
            if (k < 0) {
                k = 0;
            }
            sprintf(buf, D_0056BFD8, k + 1);
            set_active_font_cursor_xy(0x186, i * 0x18 + 0xAA);
            draw_text_at_cursor(buf);
        }
        draw_collection_layout_spritesF2(PROMPT_BOXES(110, 0x84), gCollectionFonts, 4, -1);
        strcpy(buf, SHOP_TEXT(kShopPlayKey, 7)[0]);
        set_active_font_cursor_xy(0xA2, 0x108);
        draw_text_at_cursor(buf);
        strcpy(buf, SHOP_TEXT(kShopHideWindowKey, 8)[0]);
        set_active_font_cursor_xy(0x128, 0x108);
        draw_text_at_cursor(buf);
#ifdef VERSION_F2_PAL
        sprintf(buf, gShopTwoTexts, SHOP_TEXT(kShopBgmPlaying, 18)[0], SHOP_TEXT(kShopStopKey, 10)[0]);
        set_active_font_cursor_xy(0x88, 0x118);
#else
        strcpy(buf, SHOP_TEXT(kShopBgmPlaying, 18)[0]);
        set_active_font_cursor_xy(0xAA, 0x118);
        draw_text_at_cursor(buf);
        strcpy(buf, SHOP_TEXT(kShopStopKey, 10)[0]);
        set_active_font_cursor_xy(JP_US(0x154, 0x134), 0x118);
#endif
        draw_text_at_cursor(buf);
        break;
    }
}

/* The "return to the title screen?" question, a step a frame (sub): 0-2 open it; 3 Yes or No (left and right move); Yes
   fades the music and the screen out and leaves (state 7); No or cancel closes it (4-5).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Shop_LeaveStep(ShopWork *w, u16 pad) {
    switch (w->sub) {
    case 0:
        w->sub++;
        w->subStep = 0;
        w->cursor = 1;
        w->timer = 5;
        break;
    case 1:
        if (--w->timer <= 0) {
            w->sub++;
        }
        break;
    case 2:
        if (w->subStep == 0) {
            w->subStep++;
            w->anim = 0;
        }
        if (Shop_AnimateWindow(w, 0) != 0) {
            w->sub++;
            w->subStep = 0;
        }
        break;
    case 3:
        if (gMenuPad.pressed & (CTRL_MENU_LEFT | CTRL_MENU_RIGHT)) {
            w->cursor ^= 1;
            request_bank_twelve_sound_by_event(0);
        }
        if (gMenuPad.pressed & PAD_OK) {
            if (w->cursor != 0) {
                w->sub++;
                w->subStep = 0;
                w->timer = 5;
                request_bank_twelve_sound_by_event(7);
                return;
            }
            w->sub = 6;
            w->subStep = 0;
            w->timer = 0x1E;
            configure_stream_channel_level_ramp(0, 0, 0xA);
            request_bank_twelve_sound_by_event(1);
            AreaFade_Start(7);
        } else if (gMenuPad.pressed & PAD_BACK) {
            w->sub++;
            w->subStep = 0;
            w->timer = 5;
            request_bank_twelve_sound_by_event(7);
        }
        break;
    case 4:
        if (--w->timer <= 0) {
            w->sub++;
            w->subStep = 0;
        }
        break;
    case 5:
        if (w->subStep == 0) {
            w->subStep++;
            w->anim = 0;
        }
        if (Shop_AnimateWindow(w, 1) != 0) {
            Shop_BackToState2(w);
        }
        break;
    case 6:
        if (--w->timer <= 0) {
            w->next = 7;
            w->sub = 0;
            w->subStep = 0;
        }
        break;
    }
}

/* Leaves the shop. First it applies what was bought in lists 1 and 4 (pictures and files, and other extras). When
   something was bought it saves the game to the memory card, then fades out; else it leaves at once.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Shop_ApplyAndLeave(ShopWork *w, u16 pad) {
    s32 i;
    s32 j;

    switch (w->sub) {
    case 0:
        /* Step 0: unlock what was bought; save when anything was. */
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 32; j++) {
                if (Collection_IsFlagSet(1, j + i * 32)) {
                    if (j + i * 32 < 0x16) {
                        Collection_UnlockCostume(j + i * 32);
                    } else {
                        CollectionEntry_MarkUnlockedFiles(j + i * 32);
                    }
                }
            }
        }
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 32; j++) {
                if (Collection_IsFlagSet(4, j + i * 32)) {
                    Collection_UnlockEntry(j + i * 32);
                }
            }
        }
        if (w->done != 0) {
            w->sub++;
            unregister_render_callback(Shop_DrawScreen);
            unregister_render_callback(draw_scrolling_menu_background);
            unregister_render_callback(CollectionChoice_DrawText);
            register_unique_render_callback_up(draw_transition_panel_10);
            AreaFade_Start(8);
            w->timer = 0x10;
        } else {
            Collection_RequestExit();
        }
        break;
    case 1:
        /* Step 1: open the save screen. */
        if (--w->timer == 0) {
            load_font_and_start_text_list(6);
            Card_SetUpScreenF2(1, 1);
            w->sub++;
        }
        break;
    case 2:
        /* Step 2: save, then fade out. */
        if (SaveScreen_RunF2() == 0) {
            AreaFade_Start(7);
            w->timer = 0x14;
            w->sub++;
        }
        break;
    case 3:
        /* Step 3: leave the COLLECTION. */
        if (--w->timer <= 0) {
            unregister_render_callback(draw_transition_panel_10);
            Collection_RequestExit();
        }
        break;
    }
}

#pragma push
#pragma optimization_level 4
/* Draws the movies' window: once open, at step 3 (or 10) four scenario groups from the first shown, at step 8 four
   movies of the picked group; each with the cursor's bar, the scroll bar and the prompts.
   Name: worked out from what it does.

   Runs every frame while the shop is up (Shop_DrawScreen); it draws only while the movies window is open.

   match: built at the compiler's level 4, as the original.

   Games: File 2 only.
   Versions: Japanese. */
void Shop_DrawMovieList(ShopWork *w) {
    char buf[256];
    MenuText2 rec;
    s32 i;
    s32 width;
    s32 n;
    s32 top;
    s32 idx;

    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    set_font_square_size(0x10);
    switch (w->unk80) {
    case 1:
        draw_collection_layout_spritesF2(&gCollectionLayout[99], gCollectionFonts, 3, -1);
        break;
    case 2:
        draw_collection_layout_spritesF2(&gCollectionLayout[99], gCollectionFonts, 3, -1);
        /* Picking a scenario: the groups' names. */
        if (w->sub == 3 || w->sub == 10) {
            n = w->nGroups - 4;
            if (n < 0) {
                n = 0;
            }
            Shop_DrawScrollBar(w, 0x204, 0xB8, 7, (s16)n, (s16)w->groupTop, 0x38);
            top = w->groupTop;
            for (i = 0; i < 4; i++) {
                idx = top + i;
                if (w->groups[idx].id == -1) {
                    break;
                }
                strcpy(buf, PICTURE_GROUP_NAMES[w->groups[idx].id]);
                width = measure_text_width(buf);
                if (width != 0) {
                    width = (0x280 - width * 8) / 2;
                    set_active_font_cursor_xy(width - 0x14, i * 0x18 + 0xAA);
                    draw_text_at_cursor(buf);
                }
            }
            rec = gCollectionLayout[105];
            rec.y += (s16)((w->group - w->groupTop) * 0x18);
            draw_shaded_boxes(&rec, gCollectionFonts, 1, 0, 0xFFFF0000, 0, 0xFFFF0000);
            rec = gCollectionLayout[125];
            rec.y += (s16)((w->group - w->groupTop) * 0x18);
            draw_shaded_boxes(&rec, gCollectionFonts, 1, 0xFFFF0000, 0, 0xFFFF0000, 0);
            draw_collection_layout_spritesF2(&gCollectionLayout[106], gCollectionFonts, 2, -1);
            strcpy(buf, SHOP_TEXT(kShopOkKey, 11)[0]);
            set_active_font_cursor_xy(0xA2, 0x108);
            draw_text_at_cursor(buf);
            strcpy(buf, SHOP_TEXT(kShopHideWindowKey, 8)[0]);
            set_active_font_cursor_xy(JP_US_PAL_F2(0x128, 0x120, 0x13A), 0x108);
            draw_text_at_cursor(buf);
        } else if (w->sub == 8) {
            /* Picking a movie: the movies' names. */
            n = w->groups[w->group].n - 4;
            if (n < 0) {
                n = 0;
            }
            Shop_DrawScrollBar(w, 0x204, 0xB8, 7, (s16)n, (s16)w->rowTop, 0x38);
            top = w->rowTop;
            for (i = 0; i < 4; i++) {
                idx = top + i;
                if (!(idx < w->groups[w->group].n)) {
                    break;
                }
                func_0054DC70((u8 *)w, w->groups[w->group].rows[idx]);
                strcpy(buf, w->text[1]);
                width = measure_text_width(buf);
                if (width != 0) {
                    width = (0x280 - width * 8) / 2;
                    set_active_font_cursor_xy(width - 0x14, i * 0x18 + 0xAA);
                    draw_text_at_cursor(buf);
                }
            }
            rec = gCollectionLayout[105];
            rec.y += (s16)((w->row - w->rowTop) * 0x18);
            draw_shaded_boxes(&rec, gCollectionFonts, 1, 0, 0xFFFF0000, 0, 0xFFFF0000);
            rec = gCollectionLayout[125];
            rec.y += (s16)((w->row - w->rowTop) * 0x18);
            draw_shaded_boxes(&rec, gCollectionFonts, 1, 0xFFFF0000, 0, 0xFFFF0000, 0);
            draw_collection_layout_spritesF2(PROMPT_BOXES(108, 0x82), gCollectionFonts, 4, -1);
            strcpy(buf, SHOP_TEXT(kShopPlayKey, 7)[0]);
            set_active_font_cursor_xy(0xA2, 0x108);
            draw_text_at_cursor(buf);
            strcpy(buf, SHOP_TEXT(kShopBackKey, 12)[0]);
            set_active_font_cursor_xy(0x128, 0x108);
            draw_text_at_cursor(buf);
#ifdef VERSION_F2_PAL
            sprintf(buf, gShopTwoTexts, SHOP_TEXT(kShopPlaying, 9)[0], SHOP_TEXT(kShopStopKey, 10)[0]);
            set_active_font_cursor_xy(0x88, 0x118);
#else
            strcpy(buf, SHOP_TEXT(kShopPlaying, 9)[0]);
            set_active_font_cursor_xy(JP_US(0xE0, 0xC0), 0x118);
            draw_text_at_cursor(buf);
            strcpy(buf, SHOP_TEXT(kShopStopKey, 10)[0]);
            set_active_font_cursor_xy(JP_US(0x154, 0x134), 0x118);
#endif
            draw_text_at_cursor(buf);
        }
        break;
    }
}
#pragma pop
