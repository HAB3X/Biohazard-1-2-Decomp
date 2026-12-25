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
    u8 unk0[0x20];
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

/* Loads font 6, removes two draw callbacks, resets the fades and goes back to the main menu.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Collection_ReturnToMainMenu(void *w) {
    load_font_and_start_text_list(6);
    func_001DAC60();
    unregister_render_callback(draw_scrolling_menu_background);
    unregister_render_callback(CollectionChoice_Draw);
    Fade_ResetAll();
    return_to_main_menu(w);
}

/* Sends the shop to its state 4, at its first step.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Shop_GoToState4(ShopWork *w) {
    w->next = 4;
    w->sub = 0;
    w->subStep = 0;
}

/* Sends the shop to its state 5, at its first step.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Shop_GoToState5(ShopWork *w) {
    w->next = 5;
    w->sub = 0;
    w->subStep = 0;
}

/* Sends the shop to its state 2, at step 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Shop_BackToState2(ShopWork *w) {
    w->next = 2;
    w->sub = 2;
    w->subStep = 0;
}

/* Sets bit n of a row of the second flag table when on is 1, else clears it.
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

/* Draws five pictures and the shop's title text, centred at the top.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Shop_DrawTitle(void) {
    draw_collection_layout_spritesF2(D_005658CE, gCollectionFonts, 5, -1);
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    set_font_square_size(0x18);
    set_active_font_cursor_xy((0x280 - measure_text_width(D_00568480[0]) * 0x18 / 2) / 2, 0x2A);
    func_001B5090(D_00568480[0]);
}

/* Unlocks collection entry n (0 to 10): entries 0 to 4 pass a number to the function of their group (func_0054D8C0 or
   func_0054D8F0), entries 5 to 10 set unlock flags 6 to 11.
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

/* Sends the title screen to sub-state 2 and clears its steps and timers.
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

/* Draws two sprites of the picture loaded under key 0xB.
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

/* Runs func_0034E0C0 unless feature 0xE is on.
   Games: File 2 only.
   Versions: Japanese. */
void func_0054FAA0(void) {
    if (disabled_feature_query_zero(0xE) == 0) {
        func_0034E0C0();
    }
}

/* Returns bit n of the second unlock byte.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Title_GetSecondUnlockBit(s32 n) {
    return D_00311D55[0] & (1 << n);
}

/* Returns bit 0 of the first unlock byte.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Unlocks_TestBit0(void) {
    return D_00311D53[0] & 1;
}

/* Returns bit 2 of the first unlock byte.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Unlocks_TestBit2(void) {
    return D_00311D53[0] & 4;
}

/* Removes four draw callbacks, runs three system frames, resets the fades and leaves the select screen.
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

/* Hides the screen's element 0x59.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Select_HideElem89(SelectWork *w) {
    w->elems[89].visible = 0;
}

/* Shows the screen's element 0x59.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Select_ShowElem89(SelectWork *w) {
    w->elems[89].visible = 1;
}

/* Hides the choice screen's elements 0x39 to 0x5D and 0x6A (the choice screen's are elements 128 and up).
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

/* Hides the choice screen's element 0x54.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Choice_HideElem84(SelectWork *w) {
    w->elems[128 + 84].visible = 0;
}

/* Clears palette entry 0 and the 0xAD00-byte work area at D_0031381C, and keeps the area's address.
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

/* Stops stream channel 0 in the way the music's state asks for, then runs Movie_Destroy.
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

/* Drops the title menu's work, stops the three stream channels and loads font 6.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Lists_StopAudioAndFont(void) {
    D_0024B08C = 0;
    stop_three_stream_channels();
    load_font_and_start_text_list(6);
}

/* Draws n boxes (the items' places) shaded with four corner colours.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void draw_shaded_boxes(MenuText2 *t, s32 unused, s32 n, u32 c0, u32 c1, u32 c2, u32 c3) {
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

/* Draws n menu items: a picture item (kind 0) shows part of one of the menu's pictures, tinted color and mirrored when
   flip is set; any other kind is a plain rectangle of color. Item 0x3B is left out. File 2's take on File 1's title
   menu drawing (collection_f1.c MenuText_DrawList): fonts D_0056A160, textures from the demo work's list at 0x20.
   Name: worked out from what it does.

   @bug: the test that should turn smoothing off for pictures drawn at another width (ids below 3 and above 5, and below
   0x17 and above 0x1D) can never be true, so smoothing (bilinear filtering, state 0x63) is always on.

   Games: File 2 only.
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
            if (t->w != f->w && t->id < 3 && t->id > 5 && t->id < 0x17 && t->id > 0x1D) {
                flSetRenderState(RS_TEX_FILTER, 0);
            } else {
                /* A plain rectangle. */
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
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
            Sprite2D_DrawRectScreen(&b);
        }
    }
}

/* File 2's draw_collection_layout_sprites: n items of 0xE bytes, pictures from font, plain boxes (kind 1) or boxes
   drawn by draw_filled_rectangle (kind 2), then bilinear filtering back on.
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
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *c;

    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], c = &b.c[0]; i < n; i++, t++) {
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
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
            Sprite2D_DrawRectScreen(&b);
            break;
        case 2:
            /* Kind 2: a box drawn by draw_filled_rectangle. */
            set_blend_mode(4, 1);
            flSetRenderState(RS_ZWRITE, 1);
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
            draw_filled_rectangle(&b, -16);
            break;
        }
    }
    flSetRenderState(RS_TEX_FILTER, 0x10000);
}

/* draw_collection_layout_spritesF2 with the font's texture ids as given (not from 0x2600).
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
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *c;

    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], c = &b.c[0]; i < n; i++, t++) {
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
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
            Sprite2D_DrawRectScreen(&b);
            break;
        case 2:
            /* Kind 2: a box drawn by draw_filled_rectangle. */
            set_blend_mode(4, 1);
            flSetRenderState(RS_ZWRITE, 1);
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
            draw_filled_rectangle(&b, -16);
            break;
        }
    }
    flSetRenderState(RS_TEX_FILTER, 0x10000);
}
