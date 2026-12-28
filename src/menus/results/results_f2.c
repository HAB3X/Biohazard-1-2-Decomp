// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | menus > results > results_f2.c */
/* SINGLE.BIN, File 2 only: the results screen shown after an offline game. File 1's is in results_f1.c; both draw
   with the text-screen routines of sgltext.c (the work is gSglText). In the order of the file:
   - draw_single_item_list_page_f2 draws the screen: the chapter, the share of items found, the item list and the
     facts, with the facts boxes File 2 added;
   - run_results_screen_f2 runs it a frame at a time by the work's state: set up, the stats and item pages, each
     note found, then the close;
   - draw_single_stats_page_f2 draws one stats page (time, clear rank, people, points, percentages) with the
     gResults...Fmt formats. */
#include "common.h"
#include "capcom/render_state.h"
#include "sgltext.h"
#include "options.h"
#include "collection_f2.h"
#include "gamedecl.h"
#include "room_change_decls.h"
#include "engine_sound_decls.h"
#include "menus_decls.h"
#include "menus_results_decls.h"
#include "menus_results_types.h"
#include "src/engine/memory_cards/save_work.h"
#include "cri/string_2.h"
#include "results_f2_decls.h"
#include "enums/scenario.h"

/* Used by the US and PAL code below only. */
void Frame_RunSystemFrames(s32 n);
void set_text_no_shadow(s32 on);

/* The stats page's text colours (0xAARRGGBB): gResultsColours[0] white for the values, and the three words after it,
   each with a name of its own: pale orange for the headings, green for a row that is marked, dark grey for a heading
   that is switched on. */
/* GAME.BIN's Score_GetEventsFoundPercent and Players_CountInPlay (guessed names), which SINGLE.BIN's link knows only
   by address. */
#define Score_GetEventsFoundPercent func_00350C40
#define Players_CountInPlay func_003505D0

SglSprite D_007EEC10[44] = {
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

s32 measure_text_width(char *s);
ResultsInfo *get_results_heading_group(s32 a);
char *get_message_table_entry_text(u16 id);

/* Draws the results screen's item list page after an offline game, as File 1's draw_single_item_list_page: the frames
   and boxes, the scenario's name with the share of events found (a percentage), five lines of the item list, the facts
   found, and the chapter's two captions. Chapters 6 to 11 (scenarios with no facts) get eight empty boxes in place of
   the facts. It runs every frame while the screen is up (ResultsScreen_Draw). Positions are screen pixels; letter sizes
   in pixels.
   Name: worked out from what it does.

   How the games differ: File 2 writes the share's line by language (a full-width form for Japanese) and adds the boxes
   for chapters 6 to 11 and the two captions.

   Games: File 2 only.
   Versions: Japanese. */
void draw_single_item_list_page_f2(void) {
    s32 i;
    s32 place;
    s32 x;
    s32 y;
    s32 end;
    s32 chapter;
    char buf[256];
    SglBox box;
    s32 k;
    char *line;
    ResultsInfo *info;
    SglPos *pos;
    s32 w;
    s16 *py0;
    s16 *px1;
    s16 *py1;
#ifdef NETFRONT_REGIONAL
    u32 *color;
    s32 factPlace;
#else
    s32 factPlace;
    u32 *color;
#endif
    char *text;

    /* The background, the menu's frame and the page's pictures, with depth writes off (the depth buffer keeps what is
       in front; these lie flat on top). */
    flSetRenderState(RS_ZWRITE, 0);
    draw_single_sprites(D_0083ABB8, 1, 0x30000060, 0);
    draw_menu_backdrop_and_border();
    flSetRenderState(RS_ZWRITE, 0);
    draw_single_sprites(D_0083ABB8, 1, 0, 0);
    draw_single_sprites(gStatsFrameSprites, 0x16, 0xFFFFFFFF, 0);
    draw_single_sprites(D_007EEBB0, 2, D_0024AB30, 0);
    draw_single_sprites(D_007EEBC8, 6, D_0024AB34, 0);
    draw_single_sprites(D_007EEC10, 0x2C, 0xFFFFFFFF, 0);
    draw_animated_cursor();
    set_active_font_draw_order(-2);
    set_active_font_packed_rgba(0x80808080);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    /* The first line: the scenario's name and the share of events found, size 20. */
    info = get_results_heading_group(0);
    text = buf;   /* match: the pointer is a variable of its own, as the original. */
    if (D_003137DD[0] == 0) {
        sprintf(text, gResultsNamePercentFullWidthFmt, info->unk30, Score_GetEventsFoundPercent());
    } else {
        sprintf(text, gResultsNamePercentFmt, info->unk30, Score_GetEventsFoundPercent());
    }
    set_active_font_cursor_xy(D_007EEE40[0].x, D_007EEE40[0].y);
    draw_text_at_cursor(text);
    /* The item list: five lines from the top one, size 18, with an arrow above when there are lines above, and one
       below when there are more below. */
    if (gSglText->chapter >= 0) {
        set_font_square_size(0x12);
        i = gSglText->top;
        chapter = gSglText->chapter;
        for (place = 1, end = i + 5; i < end; place++, i++) {
            k = gSglText->items[i];
            if (k == -1) {
                break;
            }
            x = D_007EEE40[place].x;
            y = D_007EEE40[place].y;
            line = get_results_chapter_line(chapter, k);
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(line);
        }
        if (gSglText->top != 0) {
            draw_single_sprites(D_007EEE20, 1, 0xFFFFFFFF, 0);
        }
        if (gSglText->top + 5 < gSglText->nitems) {
            draw_single_sprites(D_007EEE2C, 1, 0xFFFFFFFF, 0);
        }
    }
    set_font_square_size(0x10);
    factPlace = 6;
    /* The facts, size 16: chapters 6 to 11 draw eight 160-pixel boxes (one a place); the others write each fact found
       (gWorldState.files). */
    if (gSglText->chapter >= 6 && gSglText->chapter < 12) {
#ifdef VERSION_F2_PAL
        for (k = 0; k < 8; k++, factPlace++) {
            x = D_007EEE40[factPlace].x;
            y = D_007EEE40[factPlace].y;
            if (x == 0x140) {
                x = 0x113;
            }
            y += 8;
            box.x0 = x;
            box.y0 = y;
            box.x1 = x + 0xA0;
            box.y1 = y;
            box.color = 0xFFFFFFFF;
            Sprite2D_DrawRectGame(&box);
        }
#else
        /* match: the box is written through pointers taken at the loop's start, as the original. */
        for (k = 0, py0 = &box.y0, px1 = &box.x1, py1 = &box.y1, color = &box.color; k < 8; k++, factPlace++) {
            x = D_007EEE40[factPlace].x;
            y = D_007EEE40[factPlace].y;
            if (x == 0x140) {
                x = 0x113;
            }
            y += 8;
            box.x0 = x;
            *py0 = y;
            *px1 = x + 0xA0;
            *py1 = y;
            *color = 0xFFFFFFFF;
            Sprite2D_DrawRectGame(&box);
        }
#endif
    } else {
        for (k = 0; k < D_00490109[0]; factPlace++, k++) {
            set_active_font_cursor_xy(D_007EEE40[factPlace].x, D_007EEE40[factPlace].y);
            draw_text_at_cursor(get_message_table_entry_text(gWorldState.files[k]));
        }
    }
    /* The chapter's title (size 32, in the title colour), then its caption (size 20) after it. */
    pos = &gStatsTitlePlace;
    if (gSglText->chapter >= 0 && gSglText->chapter < 12) {
        set_font_square_size(0x20);
        set_active_font_packed_rgba(gStatsTitleColour);
        set_active_font_cursor_xy(pos->x, pos->y);
        draw_text_at_cursor(func_001C1EC0(gSglText->chapter));
#ifndef NETFRONT_REGIONAL    /* the chapter's second name */
        draw_text_at_cursor(gResultsSpaceStr);
        set_font_square_size(0x14);
        w = measure_text_width(func_001C1EC0(gSglText->chapter));
        set_active_font_cursor_xy(pos->x + w * 16 + 0xA, pos->y + 8);
        draw_text_at_cursor(func_001C1EF0(gSglText->chapter));
#endif
    }
    flSetRenderState(RS_ZWRITE, 1);
}
#define PAGE_BUTTON 0x200

/* match: built at the compiler's level 4, as the original. */
#pragma push
#pragma optimization_level 4
/* Runs one frame of the results screen after an offline game (File 2's run_results_screen; the drawing function
   ResultsScreen_Draw draws it each frame). Returns 1 when the screen is done, else 0. States (gSglText->state): 0 set
   up, 1 the stats page and the item list, 2 each new note found, 3 close.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 run_results_screen_f2(void) {
    s32 i;
    s32 n;
    s32 k;
    s32 t;
    u32 bits;

#ifdef NETFRONT_REGIONAL
    set_text_no_shadow(1);
#endif

    gSglText->pressed = gMenuPad.pressed;
    gSglText->repeat = gMenuPadRepeat[0];
    switch (gSglText->state) {
    case 0:
        /* State 0: the chapter, the items found (from the score records' bits), the play time as hours, minutes and
           seconds (at most 999 hours), and the notes found; then the screen starts drawing. */
        i = func_34E4B0(gOptions.scenario);
        if (i == -1) {
            i = 0;
        }
        gSglText->chapter = i;
        n = 0;
        for (k = 0; k < 64; k++) {
            gSglText->items[k] = -1;
        }
        for (k = 0; k < 64; k++) {
            bits = gScoreRecords[0x12 + (k >> 5)];
            if (bits & (1 << (k & 0x1F))) {
                gSglText->items[n] = k;
                n++;
            }
        }
        gSglText->nitems = n;
        gSglText->top = 0;
        t = D_004912B8[0];
        gSglText->hours = t / 108000;
        if (gSglText->hours > 0x3E7) {
            gSglText->hours = 0x3E7;
            gSglText->minutes = 0x3B;
            gSglText->seconds = 0x3B;
        } else {
            t = t - gSglText->hours * 108000;
            gSglText->minutes = t / 1800;
#ifdef NETFRONT_REGIONAL
            t -= gSglText->minutes * 1800;
            gSglText->seconds = t / 30;
#else
            gSglText->seconds = (t - gSglText->minutes * 1800) / 30;
#endif
        }
        gSglText->nfound = 0;
        gSglText->note = 0;
        for (i = 0; i < 16; i++) {
            gSglText->found[i] = -1;
        }
        for (i = 0; i < 16; i++) {
            if (((u16 *)(gScoreRecords + 0x16))[0] & (1 << i)) {
                gSglText->found[i] = 1;
                gSglText->nfound++;
            }
        }
        if (gOptions.scenario == SCENARIO_END_OF_THE_ROAD) {
            request_stream_or_prior_transition(0, 0xA, 0);
        } else {
            request_stream_or_prior_transition(0, 9, 0);
        }
        gSglText->state++;
        gSglText->step = 0;
        gSglText->sub = 0;
        gSglText->wait = 0x1E;
        register_unique_render_callback_up(ResultsScreen_Draw);
        break;
    case 1:
        /* State 1: the pages, after a short wait. */
        if (gSglText->wait > 0) {
            gSglText->wait--;
        }
        switch (gSglText->sub) {
        case 0:
            /* The confirm button leaves the pages: to the first note found, or to the close when there is none. */
            if (gSglText->wait <= 0 && gSglText->pressed == PAD_OK) {
                request_bank_twelve_sound_by_event(3);
                if (gSglText->nfound == 0) {
                    gSglText->state = 3;
                } else {
                    for (i = 0; i < 16; i++) {
                        if (gSglText->found[i] != -1) {
                            gSglText->note = i;
                            break;
                        }
                    }
                    gSglText->sub++;
                }
                gSglText->timer = 10;
                configure_stream_channel_level_ramp(0, 0, 10);
            } else {
                /* Else the button whose bit is 0x200 (not named yet) turns between the stats page (step 0) and the item
                   list (step 1); on the list, up and down move it a line. */
                switch (gSglText->step) {
                case 0:
                    if (gSglText->pressed == PAGE_BUTTON) {
                        gSglText->step++;
                        gSglText->unk4 = 0;
                        request_bank_twelve_sound_by_event(4);
                    }
                    break;
                case 1:
                    if (gSglText->pressed == PAGE_BUTTON) {
                        gSglText->step--;
                        request_bank_twelve_sound_by_event(4);
                    }
                    if (gSglText->top + 5 < gSglText->nitems && (gSglText->repeat & 2)) {
                        gSglText->top++;
                        request_bank_twelve_sound_by_event(2);
                    } else if (gSglText->top != 0 && (gSglText->repeat & 1)) {
                        gSglText->top--;
                        request_bank_twelve_sound_by_event(2);
                    }
                    break;
                }
            }
            break;
        case 1:
            /* After the fade, on to the notes. */
            if (--gSglText->timer <= 0) {
                gSglText->state++;
                gSglText->step = 0;
            }
            break;
        }
        break;
    case 2:
        /* State 2: each note in turn: a sound as it opens, the confirm button closes it, then the next; after the last,
           the close. */
        switch (gSglText->step) {
        case 0:
            if (--gSglText->timer <= 0) {
                gSglText->step++;
                if (gSglText->nfound > 1) {
                    request_bank_twelve_sound_by_event(1);
                } else {
                    request_bank_twelve_sound_by_event(0);
                }
            }
            break;
        case 1:
            if (gSglText->pressed == PAD_OK) {
                gSglText->step++;
                gSglText->timer = 10;
                request_bank_twelve_sound_by_event(3);
            }
            break;
        case 2:
            if (--gSglText->timer <= 0) {
                gSglText->found[gSglText->note] = -1;
                for (i = 0; i < 16; i++) {
                    if (gSglText->found[i] != -1) {
                        gSglText->note = i;
                        break;
                    }
                }
                gSglText->nfound--;
                if (gSglText->nfound == 0) {
                    gSglText->state = 3;
                    gSglText->timer = 10;
                    stop_three_stream_channels();
                } else {
                    gSglText->step = 0;
                    gSglText->timer = 0;
                }
            }
            break;
        }
        break;
    case 3:
        if (--gSglText->timer == 0) {
#ifdef VERSION_F2_PAL
            Frame_RunSystemFrames(3);
#endif
            /* State 3: after 10 frames, stop drawing, free the pictures, done. */
            unregister_render_callback(ResultsScreen_Draw);
#ifdef NETFRONT_REGIONAL
            set_text_no_shadow(0);
#endif
            release_assets_by_key_range(0x2600, 5);
            gSglText = NULL;
            return 1;
        }
        break;
    }
    return 0;
}
#pragma pop

SglPos gStatsHeadingPlaces[12] = {
    { 80, 138 },
    { 80, 162 },
    { 80, 186 },
    { 80, 210 },
    { 80, 234 },
    { 80, 258 },
    { 86, 282 },
    { 288, 282 },
    { 200, 332 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
};
SglPos gStatsValuePlaces[12] = {
    { 464, 138 },
    { 464, 162 },
    { 464, 186 },
    { 464, 210 },
    { 474, 234 },
    { 424, 235 },
    { 464, 234 },
    { 464, 258 },
    { 348, 332 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
};

/* draw_single_stats_page_f2: draws the first page of the results screen, the one with the player's numbers.

   What the player sees: after an offline game ends, a page with the scenario's name at the top and rows of
   headings with a value beside each: who or what was played, the difficulty, how much was found (a percentage),
   the rank and time, counts, and the points total at the bottom.
   When the game runs it: every frame while that page is up (run_results_screen_f2 calls it).
   In and out: nothing; it reads the results work (gSglText) and draws.

   The parts, in order: 1 the background; 2 the boxes and small pictures; 3 the headings; 4 the nine values;
   5 the scenario's name and caption.
   "Chapter" below is gSglText->chapter: the scenario's place in File 2's list of twelve, 0 to 11. Scenarios 6 to 8
   show a points row in place of two other rows, and scenarios 6 to 11 have no "facts" row, so the code tests
   those two ranges again and again.
   Names not yet known are kept as addresses (D_...); each is explained where it is used.
   match: the locals are declared in this order, as the original's code needs.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. File 1's page is draw_single_stats_page (results_f1.c): the same idea with no chapter tests. */
void draw_single_stats_page_f2(void) {
    char **head;
    char **p8;
    SglPos *pos;
    StatsCopy copy;
    char *text;
    s32 x;
    s32 k;
    s32 i;
    s32 j;
    s32 y;
    SglPos *at;
    char buf[64];
    u16 id;

    /* Take a copy of the rank letters (gResultsRankLetters), used for the rank row below. */
    copy = gResultsRankLetters;
    /* Part 1, the background. Depth writing off (RS_ZWRITE 0: flat pictures need no depth). Draw the background
       picture dimmed, the menu's backdrop and border over it, then the picture again with colour 0. */
    flSetRenderState(RS_ZWRITE, 0);
    draw_single_sprites(D_0083ABB8, 1, 0x30000060, 0);
    draw_menu_backdrop_and_border();
    flSetRenderState(RS_ZWRITE, 0);
    draw_single_sprites(D_0083ABB8, 1, 0, 0);
    /* Part 2, the boxes and small pictures. First the page's frame: 0x16 (22) pieces at full colour (0xFFFFFFFF
       draws a picture untinted). */
    draw_single_sprites(gStatsFrameSprites, 0x16, 0xFFFFFFFF, 0);
    /* Then the page's 32 pictures (gStatsPageSprites), one at a time so that some can be left out. The first eight are
       tinted 0xFF2006C0; scenarios 6 to 8 leave out number 5. */
    for (i = 0; i < 8; i++) {
        if (i == 5 && gSglText->chapter >= 6 && gSglText->chapter <= 8) {
            continue;
        }
        draw_single_sprites(&gStatsPageSprites[i], 1, 0xFF2006C0, 0);
    }
    /* The other 24 are untinted; scenarios 6 to 8 leave out numbers 0x17 to 0x19 (23 to 25). */
    for (i = 8; i < 32; i++) {
        if (i >= 0x17 && i < 0x1A && gSglText->chapter >= 6 && gSglText->chapter <= 8) {
            continue;
        }
        draw_single_sprites(&gStatsPageSprites[i], 1, 0xFFFFFFFF, 0);
    }
    /* The blinking cursor, then one of two pictures chosen by the byte D_00491347 (what it records is not known), four
       more fixed pictures, and two marks that are drawn only when their switch is on: gResultsTimeMarked (the time
       row's mark) and gResultsPointsMarked (the points row's mark). The same two switches colour those rows' values
       below. */
    draw_animated_cursor();
    if (D_00491347[0] != 0) {
        draw_single_sprites(D_007EEACC, 1, 0xFFFFFFFF, 0);
    } else {
        draw_single_sprites(D_007EEAC0, 1, 0xFFFFFFFF, 0);
    }
    draw_single_sprites(gStatsFixedSprites, 4, 0xFFFFFFFF, 0);
    if (gResultsTimeMarked[0] != 0) {
        draw_single_sprites(gStatsTimeMarkSprite, 1, 0xFFFFFFFF, 0);
    }
    if (gResultsPointsMarked[0] != 0) {
        draw_single_sprites(gStatsPointsMarkSprite, 1, 0xFFFFFFFF, 0);
    }
    /* Part 3, the headings. Text goes in front of the pictures (draw order -2), in letters 0x14 (20) dots square, in
       the heading colour. head is the list of heading words in the player's language and gStatsHeadingPlaces
       the list of places on screen, one for each heading. */
    set_active_font_draw_order(-2);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(gResultsHeadingColour[0]);
    head = (char **)get_results_heading_group(0);
    pos = gStatsHeadingPlaces;
    /* The first six headings. Scenarios 6 to 8 put heading 0xD (13) where heading 4 goes; scenarios 6 to 11 skip
       heading 5 (its place is passed over). */
    for (i = 0; i < 6; i++) {
        if (i == 4 && gSglText->chapter >= 6 && gSglText->chapter <= 8) {
            k = 0xD;
        } else {
            if (i == 5 && gSglText->chapter >= 6 && gSglText->chapter <= 11) {
                pos++;
                continue;
            }
            k = i;
        }
        x = pos->x;
        y = pos->y;
        pos++;
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(head[k]);
    }
    /* Headings 6 and 7 are each drawn in the heading colour, or in dark grey when their switch
       is on (D_0038AE14 and D_0038AE15: bytes the game sets during play). */
    if (D_0038AE14[0] == 0) {
        set_active_font_packed_rgba(gResultsHeadingColour[0]);
    } else {
        set_active_font_packed_rgba(gResultsGreyColour[0]);
    }
#ifdef VERSION_F2_PAL
    set_active_font_cursor_xy(pos->x, pos++->y);
    head += 6;
    draw_text_at_cursor(*head);
    head++;
#else
    set_active_font_cursor_xy(pos[0].x, pos[0].y);
    draw_text_at_cursor(head[6]);
#endif
    if (D_0038AE15[0] == 0) {
        set_active_font_packed_rgba(gResultsHeadingColour[0]);
    } else {
        set_active_font_packed_rgba(gResultsGreyColour[0]);
    }
#ifdef VERSION_F2_PAL
    set_active_font_cursor_xy(pos->x, pos++->y);
    draw_text_at_cursor(*head);
    head++;
    p8 = head;
    head++;
#else
    set_active_font_cursor_xy(pos[1].x, pos[1].y);
    draw_text_at_cursor(head[7]);
    /* Heading 9 in bigger letters (0x18, 24 dots) and the value colour (white). p8 is where heading 8, the
       word for the rank row, is kept: the rank row below uses it. */
    p8 = head + 8;
#endif
    set_font_square_size(0x18);
    set_active_font_packed_rgba(gResultsColours[0]);
#ifdef VERSION_F2_PAL
    set_active_font_cursor_xy(pos->x, pos->y);
    draw_text_at_cursor(*head);
#else
    set_active_font_cursor_xy(pos[2].x, pos[2].y);
    draw_text_at_cursor(head[9]);
#endif
    /* Part 4, the nine values. gStatsValuePlaces lists where each goes. Each turn of the loop makes one value's text,
       then draws it; the letter size and colour start the same for all and a value may change them. */
    for (j = 0, at = gStatsValuePlaces; j < 9; j++) {
        x = at->x;
        y = at->y;
        at++;
        set_font_square_size(0x14);
        set_active_font_packed_rgba(gResultsColours[0]);
        switch (j) {
        case 0:
            /* Value 0, a name. When D_0047C8F8 holds a character number (it is kept one too high, so 0 can stand
               for "none"), look that character up and show its name; 0x3E7 (999) is the answer "not found", and
               then a fixed text (D_007F26D8) is shown. With no character number, show the scenario's name. */
            if (D_0047C8F8[0] != 0) {
                id = find_single_picture_index((u16)((D_0047C8F8[0] & 0xFFFF) - 1));
                if (id != 0x3E7) {
                    text = get_alternate_character_name(id);
                } else {
                    sprintf(text = buf, D_007F26D8);
                }
            } else {
                text = get_scenario_name(D_0047C8E0[0]);
            }
            break;
        case 1:
            /* Value 1, the difficulty the game was played at (labels 0xA (10) and up are the difficulty names). */
            text = get_mode_and_difficulty_label(gGameDifficulty[0] + 0xA);
            break;
        case 2:
            /* Value 2, a percentage of the scenario's events found (Score_GetEventsFoundPercent). D_003137DD picks the
               form of the text: 0 writes it in the wide Japanese digits, anything else in narrow ones. */
            text = buf;
            if (D_003137DD[0] == 0) {
                sprintf(text, gResultsPercentFullWidthFmt, Score_GetEventsFoundPercent());
            } else {
                sprintf(text, gResultsPercentFmt, Score_GetEventsFoundPercent());
            }
            break;
        case 3:
            /* Value 3, the rank and the time: the word for "rank", the rank's letter (gResultsRankNo picks it from the
               copied letters), then hours, minutes and seconds. Drawn in green when the
               time row's switch is on. */
            text = buf;
            sprintf(text, gResultsTimeFmt, p8[0], copy.v[gResultsRankNo[0]], gSglText->hours, gSglText->minutes,
                    gSglText->seconds);
            if (gResultsTimeMarked[0] != 0) {
                set_active_font_packed_rgba(gResultsMarkedColour[0]);
            }
            break;
        case 4:
            /* Value 4. Scenarios 6 to 8: this player's points. The others: how many players are still in the game
               (Players_CountInPlay). */
            if (gSglText->chapter >= 6 && gSglText->chapter <= 8) {
                text = buf;
                sprintf(text, gResultsNumberSpaceFmt, gWorldState.points[gGamePlayerNo[0]]);
            } else {
                text = buf;
                sprintf(text, gResultsNumberPaddedFmt, Players_CountInPlay());
            }
            break;
        case 5:
            /* Value 5, a slash ("/") in smaller letters between two numbers. Scenarios 6 to 8 show nothing here
               (an empty text). */
            if (gSglText->chapter >= 6 && gSglText->chapter <= 8) {
                buf[0] = 0;
                text = buf;
            } else {
                set_font_square_size(0x12);
                text = buf;
                sprintf(text, gResultsSlashStr);
            }
            break;
        case 6:
            /* Value 6, how many characters were in the game. Scenarios 6 to 8 show nothing here. */
            if (gSglText->chapter >= 6 && gSglText->chapter <= 8) {
                buf[0] = 0;
                text = buf;
            } else {
                text = buf;
                sprintf(text, gResultsPeopleFmt, gCharacterCount);
            }
            break;
        case 7:
            /* Value 7, how many facts were collected (D_00490109). Scenarios 6 to 11 show nothing here. */
            if (gSglText->chapter >= 6 && gSglText->chapter <= 11) {
                buf[0] = 0;
                text = buf;
            } else {
                text = buf;
                sprintf(text, gResultsNumberFmt, D_00490109[0]);
            }
            break;
        case 8:
            /* Value 8, the points total (gResultsPointsTotal), in bigger letters. Drawn in green when the
               points row's switch is on. */
            set_font_square_size(0x18);
            text = buf;
#ifdef VERSION_F2_PAL
            sprintf(text, gResultsPointsFmt, gResultsPointsTotal[0], ((char **)get_results_heading_group(0))[11]);
#else
            sprintf(text, gResultsPointsFmt, gResultsPointsTotal[0]);
#endif
            if (gResultsPointsMarked[0] != 0) {
                set_active_font_packed_rgba(gResultsMarkedColour[0]);
            }
            break;
        }
        /* Every value but the last is lined up by its right edge: move left 10 dots for each letter. */
        if (j != 8) {
            x -= strlen(text) * 10;
        }
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(text);
    }
    /* Part 5, the scenario's name in large letters (0x20, 32 dots) at the place gStatsTitlePlace and in the colour
       gStatsTitleColour, a space, then its English name in smaller letters just after it (the name's width is measured
       to find where) and 8 dots lower. func_001C1EC0 gives the name in the game's language and func_001C1EF0 the
       English one: for example the Japanese words for "first steps" and "roar" beside "training ground" and "wild
       things". */
    pos = &gStatsTitlePlace;
    if (gSglText->chapter >= 0 && gSglText->chapter <= 11) {
        s32 w;

        set_font_square_size(0x20);
        set_active_font_packed_rgba(gStatsTitleColour);
        set_active_font_cursor_xy(pos->x, pos->y);
        draw_text_at_cursor(func_001C1EC0(gSglText->chapter));
#ifndef NETFRONT_REGIONAL    /* the chapter's second name */
        draw_text_at_cursor(gResultsSpaceStr);
        set_font_square_size(0x14);
        w = measure_text_width(func_001C1EC0(gSglText->chapter));
        set_active_font_cursor_xy(pos->x + w * 16 + 0xA, pos->y + 8);
        draw_text_at_cursor(func_001C1EF0(gSglText->chapter));
#endif
    }
    /* Depth writing back on for whatever is drawn next. */
    flSetRenderState(RS_ZWRITE, 1);
}
