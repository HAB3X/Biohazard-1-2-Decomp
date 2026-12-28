/* FILE 2 ONLY | menus > title screen > own1_f2.c */
/* DEMO.BIN (File 2's front end program: the title screen, the collection and the shop): small steps of the title,
   collection and shop screens, the unlock flags they test (what the player has opened up by playing), and the drawing
   of their menu items. A screen's state is what it is showing; its step is a stage of that.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/render_state.h"
#include "collection.h"
#include "demoui.h"
#include "actor_step.h"
#include "game_setup.h"
#include "engine_movies_decls.h"
#include "engine_starting_up_decls.h"
#include "menus_collection_decls.h"
#include "menus_decls.h"
#include "shared_decls.h"
#include "menus_types.h"
#include "sce.h"
#include "src/engine/memory_cards/save_work.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "menus_title_screen_decls.h"
#include "boottask_f2_decls.h"
#include "engine_drawing_decls.h"
#include "menus_title_screen_f2_decls.h"
#include "own1_f2_externs.h"
s32 flReloadTexture(s32 n, s32 *handles);


/* A box in one colour. */

/* A box with a colour per corner. */

/* The title menu's work, as far as its texture list. */
typedef struct {
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    u8 unk0[0x28];
#else
    u8 unk0[0x20];
#endif
    s32 tex[1];         /* 0x20 */
} MenuWork2;

/* The start of the title screen's work (TitleWork in src/menus/title_screen/title.c). */
typedef struct {
    s8 state;           /* 0x00 */
    s8 sub;             /* 0x01 */
    s8 step;            /* 0x02 */
    s8 unk3;            /* 0x03 */
    u8 unk4[4];
    s16 unk8;           /* 0x08: timer */
    s16 unkA;           /* 0x0A */
    u8 unkC[0x5C - 0xC];
    s32 skip;           /* 0x5C: start was pressed */
    s32 unk60;          /* 0x60 */
} TitleHead;

MenuFont D_00565540[74] = {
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
    { 2, 0, 160, 232, 80 },
    { 2, 0, 0, 224, 160 },
    { 0, 448, 80, 8, 8 },
    { 0, 400, 80, 16, 16 },
    { 0, 416, 80, 16, 16 },
    { 0, 432, 80, 16, 16 },
    { 1, 336, 440, 56, 40 },
    { 0, 336, 136, 32, 17 },
};
#define SHOP_TEXT(first, n) (first)
Sprite2D D_00568AC4 __attribute__((aligned(4))) = {
    16, 408, 140, 24, 0xFFFFFFFF, 0, 56, 128, 80,
};
MenuFont D_0056A160[72] = {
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
    { 1, 144, 496, 15, 16 },
    { 1, 160, 496, 15, 16 },
    { 1, 176, 496, 15, 16 },
    { 1, 192, 496, 15, 16 },
    { 1, 208, 496, 15, 16 },
    { 1, 225, 496, 15, 16 },
    { 1, 241, 496, 14, 16 },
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
    { 2, 0, 0, 256, 136 },
    { 1, 80, 432, 6, 16 },
    { 0, 280, 432, 16, 16 },
    { 2, 0, 144, 160, 30 },
    { 5, 0, 0, 512, 448 },
    { 3, 0, 0, 256, 32 },
    { 3, 0, 32, 256, 32 },
    { 3, 0, 96, 256, 32 },
    { 3, 0, 64, 256, 32 },
    { 3, 0, 128, 256, 32 },
    { 3, 0, 160, 256, 32 },
    { 3, 0, 192, 256, 32 },
    { 3, 0, 224, 256, 32 },
    { 4, 0, 0, 256, 32 },
    { 4, 0, 32, 256, 32 },
    { 4, 0, 64, 256, 32 },
    { 0, 0, 0, 0, 0 },
};

s32 measure_text_width(char *s);
s32 disabled_feature_query_zero(s32 id);
void Title_LeaveSelectScreen(void *w);
void draw_collection_layout_spritesF2(MenuText2 *t, MenuFont *font, s32 n, u32 color);

/* Closes the COLLECTION and brings the main menu back: the player sees the COLLECTION's choice screen go and the main
   menu appear. CollectionChoice_RunTask calls it when the player backs out. Steps: load the main menu's letters (font
   6), load the start-up sounds (func_001DAC60, File 2's load_start_sound_bank), stop drawing the scrolling background
   and the choice screen each frame (draw callbacks: jobs the drawing code runs every frame), clear the screen fades,
   then return to the main menu.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Collection_ReturnToMainMenu(void *w) {
    load_font_and_start_text_list(6);
    func_001DAC60();
#ifndef VERSION_F2_PAL      /* PAL's screens take their own callbacks out */
    unregister_render_callback(draw_scrolling_menu_background);
    unregister_render_callback(CollectionChoice_Draw);
#endif
    Fade_ResetAll();
    return_to_main_menu(w);
}

/* Opens the COLLECTION's movie player (the shop's state 4) at its first step, when the player confirms the movie list
   while browsing (Shop_BrowseStep).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Shop_GoToState4(ShopWork *w) {
    w->next = 4;
    w->sub = 0;
    w->subStep = 0;
}

/* Opens the COLLECTION's sound player (the shop's state 5) at its first step, when the player confirms the music list
   while browsing (Shop_BrowseStep).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Shop_GoToState5(ShopWork *w) {
    w->next = 5;
    w->sub = 0;
    w->subStep = 0;
}

/* Takes the shop back to browsing its lists (state 2), at that state's step 2, once a window has closed: after the
   movie player, the sound player or the "leave?" question (their steps call it).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Shop_BackToState2(ShopWork *w) {
    w->next = 2;
    w->sub = 2;
    w->subStep = 0;
}

/* Turns mark n of list `row` on (on 1) or off in the COLLECTION's second table of marks (gCollectionFlags: one on/off
   mark per entry, a row per list). The shop's point count calls it with on 1 when the player buys an entry, so the
   entry is marked as bought.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Collection_SetFlag(s32 row, s32 n, s32 on) {
    if (on == 1) {
        Collection_SetFlagBit(row, n);
        return;
    }
    Collection_ClearFlag(row, n);
}

/* Draws the shop's title, every frame the shop or a 3D preview is open: five pictures from the layout table
   D_005658CE, then the title text (D_00568480's first line) in 24-dot letters (0x18), centred left to right, 42 dots
   (0x2A) from the top.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Shop_DrawTitle(void) {
    draw_collection_layout_spritesF2(D_005658CE, gCollectionFonts, 5, -1);
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    set_font_square_size(0x18);
    set_active_font_cursor_xy((0x280 - measure_text_width(SHOP_TEXT(D_00568480, 0)[0]) * 0x18 / 2) / 2, 0x2A);
    func_001B5090(SHOP_TEXT(D_00568480, 0)[0]);
}

/* Unlocks bought extra n (0 to 10) when the player leaves the shop (Shop_ApplyAndLeave). Extras 0 and 1 set bits 2
   and 3 of the second unlock byte (func_0054D8C0); 2, 3 and 4 set the values 4, 1 and 8 in the first unlock byte
   (func_0054D8F0); 5 to 10 set unlock marks 6 to 11 (Unlock_SetFlag). What each one unlocks in the game is not
   traced here.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Collection_UnlockEntry(u32 n) {
    switch (n) {
    case 0:
        func_0054D8C0(2);
        break;
    case 1:
        func_0054D8C0(3);
        break;
    case 2:
        func_0054D8F0(4);
        break;
    case 3:
        func_0054D8F0(1);
        break;
    case 4:
        func_0054D8F0(8);
        break;
    case 5:
        Unlock_SetFlag(6);
        break;
    case 6:
        Unlock_SetFlag(7);
        break;
    case 7:
        Unlock_SetFlag(8);
        break;
    case 8:
        Unlock_SetFlag(9);
        break;
    case 9:
        Unlock_SetFlag(0xA);
        break;
    case 10:
        Unlock_SetFlag(0xB);
        break;
    }
}

/* Sends File 2's title screen on to its attract movies (part 2 of the intro) at the first step, clearing the part's
   steps and counters. run_opening_movie_and_title calls it when nobody presses START on the title screen.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Title_RestartAtSub2(TitleHead *w) {
    w->sub = 2;
    w->step = 0;
    w->unk3 = 0;
    w->unk8 = 0;
    w->unkA = 0;
    w->unk60 = 0;
}

/* Draws two sprites (flat pictures) of the picture stored under number 0xB, smoothly sampled. run_attract_movies calls
   it every frame of File 2's attract movies; which picture 0xB is has not been checked.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Title_DrawPictureB(void) {
    s32 tex;

    tex = rescache_lookup_current(0xB);
    if (tex != 0) {
        begin_render_pass_once();
        flSetRenderState(RS_BLEND_OP, 0);
        flSetRenderState(RS_ALPHA_TEST, 5);
        flSetRenderState(RS_ALPHA_REF, 0);
        flSetRenderState(RS_TEX_FILTER, 0);
        flSetRenderState(RS_ZWRITE, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(RS_TEXTURE, tex);
        set_blend_mode(4, 5);
        Sprite2D_DrawTexRectScreen(&D_00568AB0);
        Sprite2D_DrawTexRectScreen(&D_00568AC4);
    }
}

/* Starts File 2's opening movie (func_0034E0C0) unless movies are switched off (switch 0xE): File 2's twin of
   start_opening_movie_if_enabled. run_opening_movie_and_title calls it as the intro's opening part starts.
   Games: File 2 only.
   Versions: Japanese. */
void func_0054FAA0(void) {
    if (disabled_feature_query_zero(0xE) == 0) {
        func_0034E0C0();
    }
}

/* Says whether unlock n is open in the second unlock byte (D_00311D55: eight on/off marks of what the player has
   opened up): not 0 when it is. The main menu's list calls it to decide which entries to show.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Title_GetSecondUnlockBit(s32 n) {
    return D_00311D55[0] & (1 << n);
}

/* Says whether the first mark (value 1) of the first unlock byte (D_00311D53) is on. The select screen's lists call
   it to decide what to offer; which unlock it is has not been traced.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Unlocks_TestBit0(void) {
    return D_00311D53[0] & 1;
}

/* Says whether the third mark (value 4) of the first unlock byte (D_00311D53) is on. The select screen's lists call
   it to decide what to offer; which unlock it is has not been traced.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Unlocks_TestBit2(void) {
    return D_00311D53[0] & 4;
}

/* Leaves File 2's select screen (scenario, character and difficulty choices): it stops the four jobs that draw its
   steps each frame (the scenario step, func_00554870 the character and partner steps, func_00557110 the difficulty
   step, func_00557DC0 the two-row lists), lets 3 frames pass, clears the screen fades and leaves.
   run_select_state_machineF2 calls it when the player backs out or a game starts.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void SelectScreen_Leave(void *w) {
    unregister_render_callback(draw_scenario_stepF2);
    unregister_render_callback(func_00554870);
    unregister_render_callback(func_00557110);
    unregister_render_callback(func_00557DC0);
    Frame_RunSystemFrames(3);
    Fade_ResetAll();
    Title_LeaveSelectScreen(w);
}

/* Hides element 89 (0x59) of the select screen, one of the pictures of its scenario step. run_scenario_stepF2 calls
   it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Select_HideElem89(SelectWork *w) {
    w->elems[89].visible = 0;
}

/* Shows element 89 (0x59) of the select screen, one of the pictures of its scenario step. run_scenario_stepF2 calls
   it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Select_ShowElem89(SelectWork *w) {
    w->elems[89].visible = 1;
}

/* Hides a group of the select screen's pictures: elements 185 to 221 and 234 (numbers 57 to 93 and 106 of its second
   group, which starts at element 128). The character, partner and step-15 choices call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Choice_HideGroup(SelectWork *w) {
    s32 i;
    UiElem *e = &w->elems[128 + 57];

    for (i = 57; i < 94; i++, e++) {
        e->visible = 0;
    }
    w->elems[128 + 106].visible = 0;
}

/* Hides element 212 of the select screen (number 84 of its second group, which starts at element 128). The character,
   partner and step-15 choices call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Choice_HideElem84(SelectWork *w) {
    w->elems[128 + 84].visible = 0;
}

/* Gets the memory card load screen ready, as func_00550C90 opens it from the single player menu: sets the background
   colour to 0, clears the 0xAD00 bytes (44,288) of working memory that D_0031381C points to, and keeps that place as
   the screen's working memory (D_0024B080).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Title_ClearScreenWork(void) {
    u8 *work;

    set_background_colour(0);
    work = D_0031381C[0];
    memset(work, 0, 0xAD00);
    D_0024B080 = (s32)work;
}

/* Stops the music and the movie before the COLLECTION plays a movie (Shop_PlayMovie). The music plays from the disc
   on stream channel 0; how it is stopped depends on gSceneMusicState: 0 nothing is stopped, 2 stop it the usual way,
   any other value clears the state and stops the channel at once. Then the movie player is closed.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Lists_StopMusicAndMovie(void) {
    s32 state = gSceneMusicState;

    if (state == 2) {
        stop_stream_channel(0);
    } else if (state != 0) {
        gSceneMusicState = 0;
        Stream_StopChannel(0);
    }
    Movie_Destroy();
}

/* Leaves the options or hard disk install screen: forgets the title menu's working memory (D_0024B08C), stops the
   three channels of sound played from the disc and loads the main menu's letters (font 6). Their screens call it as
   they close.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Lists_StopAudioAndFont(void) {
    D_0024B08C = 0;
    stop_three_stream_channels();
    load_font_and_start_text_list(6);
}

/* Draws n boxes (the items' places) shaded from four corner colours, every frame the COLLECTION's movie list or
   sound player shows. The second input is not used.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void draw_shaded_boxes(MenuText2 *t, s32 unused, s32 n, u32 c0, u32 c1, u32 c2, u32 c3) {
    Box4 b;
    s32 i;
#ifndef VERSION_F2_PAL
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *p0;
    u32 *p1;
    u32 *p2;
    u32 *p3;
#endif

#ifdef VERSION_F2_PAL
    for (i = 0; i < n; i++, t++) {
#else

    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], p0 = &b.c[0], p1 = &b.c[1], p2 = &b.c[2], p3 = &b.c[3];
         i < n; i++, t++) {
#endif
#ifdef VERSION_F2_PAL
        b.r[0] = t->x;
        b.r[1] = t->y;
        b.r[2] = b.r[0] + t->w;
        b.r[3] = b.r[1] + t->h;
        b.c[0] = c0;
        b.c[1] = c1;
        b.c[2] = c2;
        b.c[3] = c3;
#else
        b.r[0] = t->x;
        *y0 = t->y;
        *x1 = b.r[0] + t->w;
        *y1 = *y0 + t->h;
        *p0 = c0;
        *p1 = c1;
        *p2 = c2;
        *p3 = c3;
#endif
        Sprite2D_DrawGradientRect(&b);
    }
}

/* Draws n menu items: a picture item (kind 0) shows part of one of the menu's pictures, tinted color and mirrored when
   flip is set; any other kind is a plain rectangle of color. Item 59 (0x3B) is always left out. It runs every frame on
   File 2's options, records, hard disk install and data screens. File 2's take on File 1's MenuText_DrawList
   (collection_f1.c): the picture parts come from the table D_0056A160, the textures from the title menu's list
   (D_0024B08C).
   Name: worked out from what it does.
   @bug: the test that should turn smoothing on for pictures drawn at another width (ids below 3 and above 5, and below
   0x17 and above 0x1D) can never be true: no number is both below 3 and above 5. So every picture is drawn with point
   sampling (render state RS_TEX_FILTER 0x10000: each picture dot copied as it is, no smoothing), and the smoothing
   branch (0, bilinear: neighbouring dots blended) is never used.
   Games: File 2 only.
   Versions: Japanese. */
void MenuText_DrawList(MenuText *t, s32 n, u32 color) {
    s32 tex;
    Box2D b;
    Sprite2D s;
    Sprite2D *sp;
    MenuFont *f;
    s32 i;
#ifndef VERSION_F2_PAL     /* match: PAL's compiler keeps the corners' addresses itself */
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *c;
#endif

    flSetRenderState(RS_ALPHA_TEST, 5);
    flSetRenderState(RS_ALPHA_REF, 0);
    flSetRenderState(RS_ZWRITE, 0);
#ifdef VERSION_F2_PAL
    for (i = 0; i < n; i++, t++) {
#else
    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], c = &b.c[0]; i < n; i++, t++) {
#endif
        /* A picture: find its part and texture, then draw it. */
        if (t->kind == 0) {
            f = &D_0056A160[t->id];
            sp = &s;
            if (t->id == 0x3B) {
                continue;
            }
            tex = ((MenuWork2 *)D_0024B08C)->tex[f->tex];
            if (tex == 0) {
                continue;
            }
            set_blend_mode(4, 5);
            /* Smoothing on (never reached, see @bug), else point sampling. */
            if (t->w != f->w && t->id < 3 && t->id > 5 && t->id < 0x17 && t->id > 0x1D) {
                flSetRenderState(RS_TEX_FILTER, 0);
            } else {
                flSetRenderState(RS_TEX_FILTER, 0x10000);
            }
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
#ifdef VERSION_F2_PAL
            b.r[0] = t->x;
            b.r[1] = t->y;
            b.r[2] = b.r[0] + t->w;
            b.r[3] = b.r[1] + t->h;
            b.c[0] = color;
#else
            /* A plain rectangle of colour. */
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
#endif
            Sprite2D_DrawRectScreen(&b);
        }
    }
}

/* File 2's draw_collection_layout_sprites: draws n layout items (14 bytes each, 0xE): kind 0 a part of a picture from
   font (the table of picture parts; the picture numbers are counted from the screen's group, 0x2600), smoothly
   sampled; kind 1 a plain box; kind 2 a box drawn by draw_filled_rectangle at depth -16 (a negative depth counts from
   the near end). At the end it sets point sampling (RS_TEX_FILTER 0x10000: no smoothing) for what is drawn next. The
   COLLECTION's and shop's screens call it every frame for their frames, lists, tabs and windows.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void draw_collection_layout_spritesF2(MenuText2 *t, MenuFont *font, s32 n, u32 color) {
    s32 tex;
    Box2D b;
    Sprite2D s;
    Sprite2D *sp;
    MenuFont *f;
    s32 i;
#ifndef VERSION_F2_PAL     /* match: PAL's compiler keeps the corners' addresses itself */
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *c;
#endif

#ifdef VERSION_F2_PAL
    for (i = 0; i < n; i++, t++) {
#else

    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], c = &b.c[0]; i < n; i++, t++) {
#endif
        switch (t->kind) {
        case 0:
            /* Kind 0: part of a picture. */
            sp = &s;
            f = &font[t->id];
            tex = rescache_lookup_current(f->tex + 0x2600);
            if (tex == 0) {
                break;
            }
            set_blend_mode(4, 5);
            flSetRenderState(RS_TEX_FILTER, 0);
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
            break;
        case 1:
            /* Kind 1: a plain box. */
            set_blend_mode(4, 5);
            flSetRenderState(RS_ZWRITE, 0);
#ifdef VERSION_F2_PAL
            b.r[0] = t->x;
            b.r[1] = t->y;
            b.r[2] = b.r[0] + t->w;
            b.r[3] = b.r[1] + t->h;
            b.c[0] = color;
#else
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
#endif
            Sprite2D_DrawRectScreen(&b);
            break;
        case 2:
            /* Kind 2: a box drawn by draw_filled_rectangle. */
            set_blend_mode(4, 1);
            flSetRenderState(RS_ZWRITE, 1);
#ifdef VERSION_F2_PAL
            b.r[0] = t->x;
            b.r[1] = t->y;
            b.r[2] = b.r[0] + t->w;
            b.r[3] = b.r[1] + t->h;
            b.c[0] = color;
#else
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
#endif
            draw_filled_rectangle(&b, -16);
            break;
        }
    }
    flSetRenderState(RS_TEX_FILTER, 0x10000);
}

/* The same as draw_collection_layout_spritesF2, except that the picture numbers in font are used as they are (not
   counted from the screen's group, 0x2600). The COLLECTION's choice screen calls it every frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Layout_DrawSpritesOwnTex(MenuText2 *t, MenuFont *font, s32 n, u32 color) {
    s32 tex;
    Box2D b;
    Sprite2D s;
    Sprite2D *sp;
    MenuFont *f;
    s32 i;
#ifndef VERSION_F2_PAL     /* match: PAL's compiler keeps the corners' addresses itself */
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *c;
#endif

#ifdef VERSION_F2_PAL
    for (i = 0; i < n; i++, t++) {
#else

    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], c = &b.c[0]; i < n; i++, t++) {
#endif
        switch (t->kind) {
        case 0:
            /* Kind 0: part of a picture. */
            sp = &s;
            f = &font[t->id];
            tex = rescache_lookup_current(f->tex);
            if (tex == 0) {
                break;
            }
            set_blend_mode(4, 5);
            flSetRenderState(RS_ZWRITE, 0);
            flSetRenderState(RS_TEX_FILTER, 0);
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
            break;
        case 1:
            /* Kind 1: a plain box. */
            set_blend_mode(4, 5);
            flSetRenderState(RS_ZWRITE, 0);
#ifdef VERSION_F2_PAL
            b.r[0] = t->x;
            b.r[1] = t->y;
            b.r[2] = b.r[0] + t->w;
            b.r[3] = b.r[1] + t->h;
            b.c[0] = color;
#else
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
#endif
            Sprite2D_DrawRectScreen(&b);
            break;
        case 2:
            /* Kind 2: a box drawn by draw_filled_rectangle. */
            set_blend_mode(4, 1);
            flSetRenderState(RS_ZWRITE, 1);
#ifdef VERSION_F2_PAL
            b.r[0] = t->x;
            b.r[1] = t->y;
            b.r[2] = b.r[0] + t->w;
            b.r[3] = b.r[1] + t->h;
            b.c[0] = color;
#else
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
#endif
            draw_filled_rectangle(&b, -16);
            break;
        }
    }
    flSetRenderState(RS_TEX_FILTER, 0x10000);
}
