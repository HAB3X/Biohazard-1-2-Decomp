// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | menus > results > results_f1.c */
/* SINGLE.BIN, File 1 only: the offline mode's stats page (the player's name, the mode, the time, the counts). */
#include "common.h"
#include "capcom/render_state.h"
#include "world_state.h"
#include "sgltext.h"
#include "options.h"
#include "collection_f2.h"
#include "gamedecl.h"
#include "engine_sound_decls.h"
#include "engine_text_decls.h"
#include "menus_character_select_decls.h"
#include "menus_results_decls.h"
#include "shared_decls.h"
#include "menus_results_types.h"
#include "game_enemies_neptune_shark_decls.h"
#include "src/engine/memory_cards/save_work.h"
#include "cri/string_2.h"
#include "online_game_session_decls.h"
#include "results_f1_decls.h"
#include "enums/scenario.h"

/* The seven counts the page reads by the setting (D_0023B9A8). */

SglSprite D_0083A9C0[8] = {
    { 101, 0, 0, 71, 140, 403, 16 },
    { 101, 0, 0, 71, 164, 403, 16 },
    { 101, 0, 0, 71, 188, 403, 16 },
    { 101, 0, 0, 71, 212, 403, 16 },
    { 101, 0, 0, 71, 236, 403, 16 },
    { 101, 0, 0, 71, 260, 403, 16 },
    { 101, 0, 0, 71, 284, 403, 16 },
    { 101, 0, 0, 191, 332, 377, 24 },
};
SglSprite D_0083AA20[24] = {
    { 27, 0, 0, 64, 136, 16, 24 },
    { 29, 0, 0, 80, 136, 384, 24 },
    { 28, 0, 0, 464, 136, 16, 24 },
    { 27, 0, 0, 64, 160, 16, 24 },
    { 29, 0, 0, 80, 160, 384, 24 },
    { 28, 0, 0, 464, 160, 16, 24 },
    { 27, 0, 0, 64, 184, 16, 24 },
    { 29, 0, 0, 80, 184, 384, 24 },
    { 28, 0, 0, 464, 184, 16, 24 },
    { 27, 0, 0, 64, 208, 16, 24 },
    { 29, 0, 0, 80, 208, 384, 24 },
    { 28, 0, 0, 464, 208, 16, 24 },
    { 27, 0, 0, 64, 232, 16, 24 },
    { 29, 0, 0, 80, 232, 384, 24 },
    { 28, 0, 0, 464, 232, 16, 24 },
    { 27, 0, 0, 64, 256, 16, 24 },
    { 29, 0, 0, 80, 256, 384, 24 },
    { 28, 0, 0, 464, 256, 16, 24 },
    { 27, 0, 0, 64, 280, 16, 24 },
    { 29, 0, 0, 80, 280, 384, 24 },
    { 28, 0, 0, 464, 280, 16, 24 },
    { 23, 0, 0, 184, 328, 16, 32 },
    { 25, 0, 0, 200, 328, 360, 32 },
    { 24, 0, 0, 560, 328, 16, 32 },
};
SglPos D_0083ABD0[12] = {
    { 80, 138 }, { 80, 162 }, { 80, 186 }, { 80, 210 }, { 80, 234 }, { 80, 258 },
    { 86, 282 }, { 288, 282 }, { 200, 332 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
};
SglPos D_0083AC00[12] = {
    { 464, 138 }, { 464, 162 }, { 464, 186 }, { 464, 210 }, { 474, 234 }, { 424, 235 },
    { 464, 234 }, { 464, 258 }, { 348, 332 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
};
char D_0083B6D0[] = "RANK %c  %02d:%02d:%02d";
char D_0083B6E8[] = "%1d       ";
char D_0083B700[] = "    %1d\220l";
char D_0083B718[] = "%8d pts.";
s32 D_0083B030[20] = {
    1, 35, 28, 2, 41, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* Draws the stats page: its pictures, the six headings and two more by whether they are on, and nine values.
   File 1 only. */
void draw_single_stats_page(void) {
    /* match: the declaration order sets the stack layout and the registers. */
    s32 i;
    SglPos *pos;
    char *text;
    SglPos *at;
    s32 j;
    u16 id;
    StatsCopy copy;
    s32 y;
    char buf[64];
    char **head;
    s32 x;

    copy = D_0023B9A8;                  /* the 7-byte copy is made through the register that holds copy's address */
    flSetRenderState(RS_ZWRITE, 0);
    draw_single_sprites(D_0083ABB8, 1, 0x30000060, 0);
    draw_menu_backdrop_and_border();
    flSetRenderState(RS_ZWRITE, 0);
    draw_single_sprites(D_0083ABB8, 1, 0, 0);
    draw_single_sprites(D_0083A8B0, 0x16, 0xFFFFFFFF, 0);
    draw_single_sprites(&D_0083A840[gSglText->chapter], 1, 0xFFFFFFFF, 1);
    draw_single_sprites(D_0083A9C0, 8, 0xFF2006C0, 0);
    draw_single_sprites(D_0083AA20, 0x18, 0xFFFFFFFF, 0);
    draw_animated_cursor();
    if (gGameOwnCharOut[0] != 0) {
        draw_single_sprites(D_0083AB4C, 1, 0xFFFFFFFF, 0);
    } else {
        draw_single_sprites(D_0083AB40, 1, 0xFFFFFFFF, 0);
    }
    draw_single_sprites(D_0083AB58, 4, 0xFFFFFFFF, 0);
    if (D_003896A6[0] != 0) {
        draw_single_sprites(D_0083AB9C, 1, 0xFFFFFFFF, 0);
    }
    if (D_003896A5[0] != 0) {
        draw_single_sprites(D_0083ABA8, 1, 0xFFFFFFFF, 0);
    }
    set_active_font_draw_order(-2);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(D_0083A834[0]);
    head = get_results_heading_group(0);
    pos = D_0083ABD0;
    for (i = 0; i < 6; i++) {
        x = pos->x;
        y = pos->y;
        pos++;
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(*head);
        head++;
    }
    if (D_00389694[0] == 0) {
        set_active_font_packed_rgba(D_0083A834[0]);
    } else {
        set_active_font_packed_rgba(D_0083A83C[0]);
    }
    set_active_font_cursor_xy(pos[0].x, pos[0].y);
    draw_text_at_cursor(head[0]);
    if (D_00389695[0] == 0) {
        set_active_font_packed_rgba(D_0083A834[0]);
    } else {
        set_active_font_packed_rgba(D_0083A83C[0]);
    }
    set_active_font_cursor_xy(pos[1].x, pos[1].y);
    draw_text_at_cursor(head[1]);
    set_font_square_size(0x18);
    set_active_font_packed_rgba(D_0083A830[0]);
    text = D_0023B998;
    set_active_font_cursor_xy(pos[2].x, pos[2].y);
    draw_text_at_cursor(text);
    at = D_0083AC00;
    for (j = 0; j < 9; j++) {
        s32 x;
        s32 y;
        x = at->x;
        y = at->y;
        at++;
        set_font_square_size(0x14);
        set_active_font_packed_rgba(D_0083A830[0]);
        switch (j) {
        case 0:
            if (D_00477984[0] != 0) {
                id = find_single_picture_index((u16)((D_00477984[0] & 0xFFFF) - 1));
                if (id != 0x3E7) {
                    text = get_alternate_character_name(id);
                } else {
                    /* match: text is set in the call, as the original sets it in the branch's delay slot. */
                    sprintf(text = buf, D_0083B6B8);
                }
            } else {
                text = get_scenario_name(D_00477968[0]);
            }
            break;
        case 1:
            text = get_mode_and_difficulty_label(gGameDifficulty[0] + 0xA);
            break;
        case 2:
            text = buf;
            sprintf(text, D_0083B6C0, Score_GetEventsFoundPercent());
            break;
        case 3:
            text = buf;
            sprintf(text, D_0083B6D0, copy.v[D_003896A7[0]], gSglText->hours, gSglText->minutes,
                    gSglText->seconds);
            if (D_003896A6[0] != 0) {
                set_active_font_packed_rgba(D_0083A838[0]);
            }
            break;
        case 4:
            text = buf;
            sprintf(text, D_0083B6E8, Players_CountInPlay());
            break;
        case 5:
            set_font_square_size(0x12);
            text = buf;
            sprintf(text, D_0083B6F8);
            break;
        case 6:
            text = buf;
            sprintf(text, D_0083B700, gCharacterCount);
            break;
        case 7:
            text = buf;
            sprintf(text, D_0083B710, gWorldState.fileCount);
            break;
        case 8:
            set_font_square_size(0x18);
            text = buf;
            sprintf(text, D_0083B718, D_00389654[0]);
            if (D_003896A5[0] != 0) {
                set_active_font_packed_rgba(D_0083A838[0]);
            }
            break;
        }
        if (j != 8) {
            x -= strlen(text) * 10;
        }
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(text);
    }
    flSetRenderState(RS_ZWRITE, 1);
}

#pragma push
#pragma optimization_level 4
/* One step of the results screen after a game: the stats and item pages (scrolled with up and down), then each note
   found, then the close (1 when it is done).
   File 1 only. */
/* match: only -O4 allocates the CSE'd work pointer's register as the original does. */
s32 run_results_screen(void) {
    s32 i;
    s32 n;
    s32 k;
    s32 t;
    u32 bits;

    gSglText->pressed = gMenuPad.pressed;
    gSglText->repeat = gMenuPadRepeat[0];
    if (D_00306500[0] & 0x100) {
        for (i = 0; i < 27; i++) {
            gSglText->items[i] = i;
        }
        gSglText->nitems = 0x1B;
        gSglText->top = 0;
        gSglText->nfound = 0xF;
        gSglText->note = 0;
        for (i = 0; i < 15; i++) {
            gSglText->found[i] = 1;
        }
        gWorldState.fileCount = 8;
        for (i = 7; i >= 0; i--) {
            gWorldState.files[i] = i;
        }
    }
    switch (gSglText->state) {
    case 0:
        for (i = 0; i < 5; i++) {
            if (gOptionsScenario[0] == D_0083B030[i]) {
                break;
            }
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
        t = gGamePlayFrames[0];
        gSglText->hours = t / 108000;
        if (gSglText->hours > 0x3E7) {
            gSglText->hours = 0x3E7;
            gSglText->minutes = 0x3B;
            gSglText->seconds = 0x3B;
        } else {
            t = t - gSglText->hours * 108000;
            gSglText->minutes = t / 1800;
            gSglText->seconds = (t - gSglText->minutes * 1800) / 30;
        }
        gSglText->nfound = 0;
        gSglText->note = 0;
        for (i = 0; i < 16; i++) {
            gSglText->found[i] = -1;
        }
        for (i = 0; i < 15; i++) {
            /* match: the notes found (D_003896A8), read through gScoreRecords; read by its own name it leaves the
               loop. */
            if (((u16 *)(gScoreRecords + 0x16))[0] & (1 << i)) {
                gSglText->found[i] = 1;
                gSglText->nfound++;
            }
        }
        if (gOptions.scenario == SCENARIO_DECISIONS_DECISIONS) {
            start_ADXT_archive_member(0, 0x3B, 0);
        } else {
            start_ADXT_archive_member(0, 0x3A, 0);
        }
        gSglText->state++;
        gSglText->step = 0;
        gSglText->sub = 0;
        gSglText->wait = 0x1E;
        break;
    case 1:
        if (gSglText->wait > 0) {
            gSglText->wait--;
        }
        switch (gSglText->sub) {
        case 0:
            if (gSglText->wait <= 0 && gSglText->pressed == 0x20) {
                request_bank_twelve_sound_by_event(3);
                if (gSglText->nfound == 0) {
                    gSglText->state = 3;
                    gSglText->timer = 10;
                    stop_three_stream_channels();
                } else {
                    for (i = 0; i < 16; i++) {
                        if (gSglText->found[i] != -1) {
                            gSglText->note = i;
                            break;
                        }
                    }
                    gSglText->sub++;
                    gSglText->timer = 10;
                }
            }
            switch (gSglText->step) {
            case 0:
                if (gSglText->pressed == 0x200) {
                    gSglText->step++;
                    gSglText->unk4 = 0;
                    request_bank_twelve_sound_by_event(4);
                }
                draw_single_stats_page();
                break;
            case 1:
                if (gSglText->pressed == 0x200) {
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
                draw_single_item_list_page();
                break;
            }
            break;
        case 1:
            switch (gSglText->step) {
            case 0:
                draw_single_stats_page();
                break;
            case 1:
                draw_single_item_list_page();
                break;
            }
            if (--gSglText->timer <= 0) {
                gSglText->state++;
                gSglText->step = 0;
            }
            break;
        }
        break;
    case 2:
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
            if (gSglText->pressed == 0x20) {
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
        draw_results_note();
        break;
    case 3:
        if (--gSglText->timer == 0) {
            release_assets_by_key_range(0x2600, 5);
            gSglText = NULL;
            return 1;
        }
        break;
    }
    return 0;
}
#pragma pop
