// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > game flow > room change > results_players_f2.c */
/* File 2's results screen after an online game: the page of the players, and the function that runs all its pages.
   The drawing is called from ResultScreen_Update (results_f2.c), a render callback.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "object.h"
#include "options.h"
#include "enemy.h"
#include "game.h"
#include "savedtarget.h"
#include "sce.h"
#include "engine_text_decls.h"
#include "game_game_flow_room_change_decls.h"
#include "shared_decls.h"
#include "results_players.h"
#include "enums/scenario.h"
#include "world_state.h"

/* Makes the first note still to show the one that is drawn.
   Code note: match: this and CLOSE_PAGES are shorthands the code copies in where they are used (not functions), as
   the original has them written out each time. */
#define FIND_NOTE()                                     \
    for (i = 0; i < 16; i++) {                          \
        if (gResultWork->notes[i] != -1) {              \
            gResultWork->noteIndex = i;                 \
            break;                                      \
        }                                               \
    }

/* Leaves the pages: for the notes, when there are any, and else for the end; keeps the players that were marked. */
#define CLOSE_PAGES()                                                           \
    request_bank_twelve_sound_by_event(3);                                      \
    if (gResultWork->noteCount == 0) {                                          \
        gResultWork->step = 3;                                                  \
    } else {                                                                    \
        gResultWork->step++;                                                    \
        gResultWork->view = 0;                                                  \
        FIND_NOTE();                                                            \
    }                                                                           \
    gResultWork->fadeFrames = 10;                                               \
    configure_stream_channel_level_ramp(0, 0, 10);                              \
    for (i = 0; i < 3; i++) {                                                   \
        if (gResultWork->entryBits & (1 << i)) {                                \
            MatchPlayer_SetFlag(gPlayers[gResultWork->playerNo[i]].character);          \
        }                                                                       \
    }


/* Runs an online game's results screen, a step a call: 0 sets the work up (time, events, players) and starts the
   music and the drawing; 1 runs the pages (players, stats, events) by the pad, marks players for the address book,
   and closes after ten minutes without a button; 2 shows the notes found one after the other; 3 and 4 fade out and
   free the first five of the screen's six pictures. Returns 1 when it is over. GamePhase_ShowResultsOnline (phase
   13, step 2) calls it once a frame until it returns 1.
   Times are frames at 30 a second: the time played is split into hours (108,000 frames), minutes (1,800) and seconds
   (30); ten minutes is 18,000 frames. Buttons (the menus' game bits, ctrl_bits.h): the action button (0x20) closes
   the pages or marks a player, bit 0x200 turns the page, up (CTRL_MENU_UP, 1) and down (CTRL_MENU_DOWN, 2) move the
   cursor. For the first second (holdFrames 30) the action button cannot close the pages; after that one press
   closes them.
   Name: worked out from what it does.
   How the games differ: File 2 also shows the new-fact notes (step 2), and draws by handing ResultScreen_Update to
   the drawing code to run each frame (a "render callback").
   Games: File 2 only.
   Versions: Japanese. */
s32 ResultScreen_RunOnline(void) {
    s32 i;
    s32 n;
    s32 t;
    u16 others;
    Character *who;

    gResultWork->pressed = gMenuPad.pressed;
    gResultWork->repeat = gMenuPadRepeat[0];
    switch (gResultWork->step) {
    /* Set up: the page row for this scenario, the time played, the events and new-fact notes found and the other
       players' names; then start the results music and the drawing. */
    case 0:
        n = Score_FindResultPage(gOptions.scenario);
        if (n == -1) {
            n = 0;
        }
        gResultWork->page = n;
        t = gGame.playFrames;
        gResultWork->hours = t / 108000;
        if (gResultWork->hours > 999) {
            gResultWork->hours = 999;
            gResultWork->minutes = 59;
            gResultWork->seconds = 59;
        } else {
            t -= gResultWork->hours * 108000;
            gResultWork->minutes = t / 1800;
            t -= gResultWork->minutes * 1800;
            gResultWork->seconds = t / 30;
        }
        n = 0;
        for (i = 0; i < 64; i++) {
            gResultWork->items[i] = -1;
        }
        for (i = 0; i < 64; i++) {
            if (gScoreRecords.events[i >> 5] & (1 << (i & 0x1F))) {
                gResultWork->items[n] = i;
                n++;
            }
        }
        gResultWork->count = n;
        gResultWork->first = 0;
        gResultWork->playerCount = 0;
        gResultWork->entryBits = 0;
        gResultWork->entryCount = 0;
        gResultWork->lineA[0] = 0;
        gResultWork->lineB[0] = 0;
        for (i = 0; i < 3; i++) {
            gResultWork->nameB[i][0] = 0;
            gResultWork->nameA[i][0] = 0;
        }
        gResultWork->freeEntries = count_free_name_rows();
        others = 0;
        for (i = 0; i < 4; i++) {
            who = &gPlayers[i];
            if (who->active != 0) {
                if (gGame.playerNo == who->kind) {
                    MatchPlayer_GetNamesByCode((s8)who->character, who->npcModel, gResultWork->lineB,
                                               gResultWork->lineA);
                } else {
                    MatchPlayer_GetNamesByCode((s8)who->character, who->npcModel, gResultWork->nameA[others],
                                               gResultWork->nameB[others]);
                    gResultWork->playerNo[others] = i;
                    gResultWork->entryState[others] = lookup_session_name(gResultWork->nameA[others],
                                                                          gResultWork->nameB[others]);
                    others++;
                }
            }
        }
        gResultWork->noteCount = 0;
        gResultWork->noteIndex = 0;
        for (i = 0; i < 16; i++) {
            gResultWork->notes[i] = -1;
        }
        for (i = 0; i < 16; i++) {
            if (gScoreRecords.notes & (1 << i)) {
                gResultWork->notes[i] = 1;
                gResultWork->noteCount++;
            }
        }
        gResultWork->playerCount = others;
        if (gOptions.scenario == SCENARIO_END_OF_THE_ROAD) {
            request_stream_or_prior_transition(0, 10, 0);
        } else {
            request_stream_or_prior_transition(0, 9, 0);
        }
        gResultWork->step++;
        gResultWork->cursor = 3;
        gResultWork->holdFrames = 30;
        gResultWork->idleFrames = 0;
        register_unique_render_callback_up(ResultScreen_Update);
        break;
    /* The pages run: the action button closes the pages (but not in the first second after they open, while
       holdFrames counts down from 30) or marks and unmarks the player under the cursor for the address book; ten
       minutes without a button also closes them. */
    case 1:
        if (gResultWork->holdFrames > 0) {
            gResultWork->holdFrames--;
        }
        if (gResultWork->pressed != 0 || gResultWork->repeat != 0) {
            gResultWork->idleFrames = 0;
            if (gResultWork->pressed == 0x20) {
                if (gResultWork->view != 0 || gResultWork->cursor == 3) {
                    if (gResultWork->holdFrames <= 0) {
                        CLOSE_PAGES();
                        break;
                    }
                } else if (gResultWork->entryBits & (1 << gResultWork->cursor)) {
                    request_bank_twelve_sound_by_event(6);
                    gResultWork->entryBits &= ~(1 << gResultWork->cursor);
                    ResultScreen_CountEntries();
                } else if (gResultWork->entryState[gResultWork->cursor] == 0 && gResultWork->freeEntries > 0
                           && gResultWork->entryCount < gResultWork->freeEntries) {
                    request_bank_twelve_sound_by_event(3);
                    gResultWork->entryBits |= 1 << gResultWork->cursor;
                    ResultScreen_CountEntries();
                }
            }
        } else if (++gResultWork->idleFrames >= 18000) {
            CLOSE_PAGES();
            break;
        }
        switch (gResultWork->view) {
        case 0:
            if (gResultWork->pressed == 0x200) {
                gResultWork->view++;
                request_bank_twelve_sound_by_event(4);
            }
            if (gResultWork->repeat & 2) {
                if (gResultWork->cursor == 3) {
                    if (gResultWork->playerCount > 0) {
                        request_bank_twelve_sound_by_event(2);
                        gResultWork->cursor = 0;
                    }
                } else {
                    request_bank_twelve_sound_by_event(2);
                    if (++gResultWork->cursor >= gResultWork->playerCount) {
                        gResultWork->cursor = 3;
                    }
                }
            } else if (gResultWork->repeat & 1) {
                if (gResultWork->cursor == 3) {
                    if (gResultWork->playerCount > 0) {
                        request_bank_twelve_sound_by_event(2);
                        gResultWork->cursor = gResultWork->playerCount - 1;
                    }
                } else {
                    request_bank_twelve_sound_by_event(2);
                    if (--gResultWork->cursor < 0) {
                        gResultWork->cursor = 3;
                    }
                }
            }
            break;
        case 1:
            if (gResultWork->pressed == 0x200) {
                gResultWork->view++;
                request_bank_twelve_sound_by_event(4);
            }
            break;
        case 2:
            if (gResultWork->pressed == 0x200) {
                gResultWork->view = 0;
                gResultWork->cursor = 3;
                request_bank_twelve_sound_by_event(4);
            }
            if (gResultWork->repeat & 2) {
                if (gResultWork->first + 8 < gResultWork->count) {
                    gResultWork->first++;
                    request_bank_twelve_sound_by_event(2);
                }
            } else if (gResultWork->repeat & 1) {
                if (gResultWork->first > 0) {
                    gResultWork->first--;
                    request_bank_twelve_sound_by_event(2);
                }
            }
            break;
        }
        break;
    case 2:
        switch (gResultWork->view) {
        case 0:
            if (--gResultWork->fadeFrames <= 0) {
                gResultWork->view++;
                if (gResultWork->noteCount > 1) {
                    request_bank_twelve_sound_by_event(1);
                } else {
                    request_bank_twelve_sound_by_event(0);
                }
            }
            break;
        case 1:
            if (gResultWork->pressed == 0x20) {
                gResultWork->view++;
                gResultWork->fadeFrames = 10;
                request_bank_twelve_sound_by_event(3);
            }
            break;
        case 2:
            if (--gResultWork->fadeFrames <= 0) {
                gResultWork->notes[gResultWork->noteIndex] = -1;
                FIND_NOTE();
                gResultWork->noteCount--;
                if (gResultWork->noteCount == 0) {
                    gResultWork->step = 3;
                    gResultWork->fadeFrames = 10;
                    stop_three_stream_channels();
                } else {
                    gResultWork->view = 0;
                    gResultWork->fadeFrames = 0;
                }
            }
            break;
        }
        break;
    /* Close: count the last frames down, stop the drawing, free the pictures and say it is over. */
    case 3:
        if (--gResultWork->fadeFrames == 0) {
            unregister_render_callback(ResultScreen_Update);
            gResultWork->fadeFrames = 10;
            gResultWork->step++;
            stop_three_stream_channels();
        }
        break;
    case 4:
        if (--gResultWork->fadeFrames == 0) {
            release_assets_by_key_range(0x2600, 5);
            gResultWork = NULL;
            return 1;
        }
        break;
    }
    return 0;
}

/* Draws the first page of an online game's results: the name of the character we played, the mode and difficulty,
   the share of events found,
   the time with its rank, the facts and the points, with a mark on a new record; then how many more players the
   address book holds, and the other players: who they played, their ids and handles, and whether they are marked for
   the address book or in it already. ResultScreen_Update, run each frame by the drawing code, calls it at its step 0
   while the players page shows.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void ResultScreen_DrawPlayersDifficulty(void) {
    s32 i;
    char **words;
    char *text;
    TextPos *at;
    u16 id;
    s32 k;
    RankLetters rank;
    s32 x;
    s32 y;
    char buf[64];
    char part[64];
    char **head;
    Character *who;
    s32 j;

    rank = gPlayersModePageRanks;
    ResultScreen_DrawFrame();
    ScreenSprites_Draw(gPlayersModePageRows, 6, 0xFF2006C0, 0);
    ScreenSprites_Draw(gPlayersModePageBoxes, 20, -1, 0);
    if (gGame.ownCharOut != 0) {
        ScreenSprites_Draw(gPlayersPageMarkOn, 1, -1, 0);
    } else {
        ScreenSprites_Draw(gPlayersPageMarkOff, 1, -1, 0);
    }
    ScreenSprites_Draw(gPlayersPageLabels, 2, -1, 0);
    ScreenSprites_Draw(gPlayersListRows, 1, 0xFFB712FF, 0);
    ScreenSprites_Draw(gPlayersListHeading, 1, 0xFF2006C0, 0);
    ScreenSprites_Draw(gPlayersListBoxes, 1, 0xFF2006C0, 0);
    for (i = 0; i < 3; i++) {
        if (gResultWork->cursor == i) {
            ResultScreen_DrawPictureCursor(i);
        } else {
            ScreenSprites_Draw(&gPlayersListRows[i + 2], 1, 0xFF2006C0, 0);
        }
    }
    ScreenSprites_Draw(gPlayersListBoxes, 19, -1, 0);
    if (gResultWork->cursor == 3) {
        ResultScreen_DrawCursor();
    } else {
        ScreenSprites_Draw(gPlayersPageButton, 2, -1, 0);
    }
    if (gScoreRecords.bestTime != 0) {
        ScreenSprites_Draw(gPlayersModePageTimeRecord, 1, -1, 0);
    }
    if (gScoreRecords.bestPoints != 0) {
        ScreenSprites_Draw(gPlayersModePagePointsRecord, 1, -1, 0);
    }
    set_active_font_draw_order(-2);
    set_font_square_size(20);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(gResultHeadingColor[0]);
    head = get_results_heading_group(0);
    at = gPlayersModePageTextPos;
    set_active_font_cursor_xy(at[0].x, at[0].y);
    draw_text_at_cursor(head[0]);
    set_active_font_cursor_xy(at[1].x, at[1].y);
    draw_text_at_cursor(head[1]);
    set_active_font_cursor_xy(at[2].x, at[2].y);
    draw_text_at_cursor(head[2]);
    set_active_font_cursor_xy(at[3].x, at[3].y);
    draw_text_at_cursor(head[3]);
    head = get_results_heading_group(0);
    set_active_font_cursor_xy(at[4].x, at[4].y);
    if (gResultWork->page >= 6 && gResultWork->page < 9) {
        draw_text_at_cursor(head[13]);
    } else if (gResultWork->page < 6) {
        draw_text_at_cursor(head[5]);
    }
    head = get_results_heading_group(0);
    words = get_result_page_words(0);
    x = at[5].x;
    y = at[5].y;
    at += 6;
    set_font_square_size(24);
    set_active_font_cursor_xy(x, y);
    draw_text_at_cursor(words[19]);
    for (j = 0; j < 6; j++) {
        x = at->x;
        y = at->y;
        at++;
        set_font_square_size(20);
        set_active_font_packed_rgba(gResultTextColor[0]);
        switch (j) {
        case 0:
            who = &gPlayers[gGame.playerNo];
            if (who->npcModel != 0) {
                id = NpcRecord_FindIndex((u16)((who->npcModel & 0xFFFF) - 1));
                if (id != 0x3E7) {
                    text = get_alternate_character_name(id);
                    if (text == NULL) {
                        buf[0] = 0;
                    } else {
                        strcpy(buf, text);
                    }
                } else {
                    buf[0] = 0;
                }
            } else {
                strcpy(buf, get_scenario_name(who->character));
            }
            break;
        case 1:
            strcpy(buf, get_mode_and_difficulty_label(gGameDifficulty[0] + 10));
            break;
        case 2:
            if (gOptions.language == 0) {
                sprintf(buf, gPlayersPagePercentWideFmt, Score_GetEventsFoundPercent());
            } else {
                sprintf(buf, gPlayersPagePercentFmt, Score_GetEventsFoundPercent());
            }
            break;
        case 3:
            sprintf(buf, gPlayersPageTimeFmt, words[21], rank.v[gScoreRecords.rank], gResultWork->hours,
                    gResultWork->minutes, gResultWork->seconds);
            if (gScoreRecords.bestTime != 0) {
                set_active_font_packed_rgba(gResultRecordColor[0]);
            }
            break;
        case 4:
            if (gResultWork->page >= 6 && gResultWork->page < 9) {
                sprintf(buf, gPlayersPageNumberFmt, gWorldState.points[gGame.playerNo]);
            } else if (gResultWork->page < 6) {
                sprintf(buf, gPlayersPageNumberFmt, gWorldState.fileCount);
            } else {
                buf[0] = 0;
            }
            break;
        case 5:
            set_font_square_size(24);
            sprintf(buf, gPlayersModePagePointsFmt, gScoreRecords.points, head[11]);
            if (gScoreRecords.bestPoints != 0) {
                set_active_font_packed_rgba(gResultRecordColor[0]);
            }
            break;
        }
        if (j != 6) {
            x -= measure_text_width((u8 *)buf) * 10;
        }
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(buf);
    }
    set_active_font_packed_rgba(gResultTextColor[0]);
    set_font_square_size(18);
    x = gPlayersListRoomX;
    y = gPlayersListRoomY;
    if (gResultWork->freeEntries - gResultWork->entryCount <= 0) {
        strcpy(buf, words[14]);
    } else {
        strcpy(part, words[15]);
        text = strchr(part, '<');
        if (text != NULL) {
            *text = 0;
        }
        sprintf(buf, gPlayersListRoomFmt, part, gResultWork->freeEntries - gResultWork->entryCount);
        strcpy(part, words[15]);
        text = strchr(part, '<');
        if (text != NULL) {
            text += 3;
        }
        strcat(buf, text);
    }
    x -= measure_text_width((u8 *)buf) * 9;
    set_active_font_cursor_xy(x, y);
    draw_text_at_cursor(buf);
    at = gPlayersListTextPos;
    set_active_font_packed_rgba(gResultTextColor[0]);
    for (i = 0; i < 3; i++) {
        set_font_square_size(18);
        if (i >= gResultWork->playerCount) {
            x = at->x;
            y = at->y;
            at++;
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(words[20]);
            for (k = 0; k < 5; k++) {
                at++;
            }
        } else {
            x = at->x;
            y = at->y;
            at++;
            who = &gPlayers[gResultWork->playerNo[i]];
            if (who->npcModel != 0) {
                id = NpcRecord_FindIndex((u16)((who->npcModel & 0xFFFF) - 1));
                if (id != 0x3E7) {
                    text = get_alternate_character_name(id);
                    if (text == NULL) {
                        buf[0] = 0;
                    } else {
                        strcpy(buf, text);
                    }
                } else {
                    buf[0] = 0;
                }
            } else {
                strcpy(buf, get_scenario_name(who->character));
            }
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(buf);
            x = at->x;
            y = at->y;
            at++;
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(gResultWork->nameB[i]);
            x = at->x;
            y = at->y;
            at++;
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(gResultWork->nameA[i]);
            x = at->x;
            y = at->y;
            at++;
            set_active_font_cursor_xy(x, y);
            if (can_show_player((DrawObjFull *)&gPlayers[gResultWork->playerNo[i]])) {
                draw_text_at_cursor(words[22]);
            } else {
                draw_text_at_cursor(words[23]);
            }
            x = at->x;
            y = at->y;
            at++;
            if (gResultWork->entryBits & (1 << i)) {
                set_active_font_cursor_xy(x, y);
                draw_text_at_cursor(words[24]);
            }
            set_font_square_size(16);
            x = at->x;
            y = at->y;
            at++;
            switch (gResultWork->entryState[i]) {
            case 0:
                strcpy(buf, words[16]);
                break;
            case 1:
                strcpy(buf, words[17]);
                break;
            case 2:
                strcpy(buf, words[18]);
                break;
            default:
                buf[0] = 0;
                break;
            }
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(buf);
        }
    }
    flSetRenderState(0x6C, 1);
}
