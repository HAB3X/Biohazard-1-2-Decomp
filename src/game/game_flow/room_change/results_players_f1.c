// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > game flow > room change > results_players_f1.c */
/* File 1's results screen after an online game: the page of the players, and the function that runs all its pages.
   The other pages are in results_f1.c.
   Games: File 1 only.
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
#define RESULT_OK 0x20

/* Runs an online game's results screen, a step a call: 0 sets the work up (time, events, players) and starts the
   music; 1 runs the pages (players, stats, events) by the pad, marks players for the address book, and closes after
   ten minutes without a button; 3 and 4 fade out and free the first five of the screen's six pictures (those
   filed under 0x2600 to 0x2604). Returns 1 when it is over.
   GamePhase_ShowResultsOnline (phase 13, step 2) calls it once a frame until it returns 1.
   Times are frames at 30 a second: the time played is split into hours (108,000 frames), minutes (1,800) and seconds
   (30); ten minutes is 18,000 frames. Buttons (the menus' game bits, ctrl_bits.h): the action button (0x20) closes
   the screen or marks a player, bit 0x200 turns the page, up (CTRL_MENU_UP, 1) and down (CTRL_MENU_DOWN, 2) move the
   cursor. For the first second (holdFrames 30) the action button cannot close the screen; after that one press
   closes it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 ResultScreen_RunOnline(void) {
    s32 i;
    s32 n;
    s32 t;
    u16 others;
    Character *who;

#ifdef VERSION_F1_US
    set_active_font_no_shadow(1);
#endif

    gResultWork->pressed = gMenuPad.pressed;
    gResultWork->repeat = gMenuPadRepeat[0];
    switch (gResultWork->step) {
    /* Set up: the page row for this scenario, the time played, the events found (a bit each in gScoreRecords.events)
       and the other players' names; then start the results music (track 59 for Decisions, Decisions, else 58). */
    case 0:
        for (i = 0; i < 5; i++) {
            if (gOptions.scenario == gResultPageScenarios[i]) {
                break;
            }
        }
        gResultWork->page = i;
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
                    MatchPlayer_GetNames(who->character, gResultWork->lineB, gResultWork->lineA);
                } else {
                    MatchPlayer_GetNames(who->character, gResultWork->nameA[others], gResultWork->nameB[others]);
                    gResultWork->playerNo[others] = i;
                    gResultWork->entryState[others] = lookup_session_name(gResultWork->nameA[others],
                                                                          gResultWork->nameB[others]);
                    others++;
                }
            }
        }
#ifdef VERSION_F1_US
        /* The US discs then empty the player's second line and the others' ids again. */
        gResultWork->lineB[0] = 0;
        for (i = 0; i < 3; i++) {
            gResultWork->nameA[i][0] = 0;
        }
#endif
        gResultWork->playerCount = others;
        if (gOptions.scenario == SCENARIO_DECISIONS_DECISIONS) {
            start_ADXT_archive_member(0, 59, 0);
        } else {
            start_ADXT_archive_member(0, 58, 0);
        }
        gResultWork->step++;
        gResultWork->cursor = 3;
        gResultWork->holdFrames = 30;
        gResultWork->idleFrames = 0;
        break;
    /* The pages run: the action button closes the screen (but not in the first second after the pages open, while
       holdFrames counts down from 30) or marks and unmarks the player under the cursor for the address book; ten
       minutes without a button also closes it. */
    case 1:
        if (gResultWork->holdFrames > 0) {
            gResultWork->holdFrames--;
        }
        if (gResultWork->pressed != 0 || gResultWork->repeat != 0) {
            gResultWork->idleFrames = 0;
            if (gResultWork->pressed == RESULT_OK) {
                if (gResultWork->view != 0 || gResultWork->cursor == 3) {
                    if (gResultWork->holdFrames <= 0) {
                        request_bank_twelve_sound_by_event(3);
                        gResultWork->step = 3;
                        gResultWork->fadeFrames = 20;
                        configure_stream_channel_level_ramp(0, 0, 10);
                        for (i = 0; i < 3; i++) {
                            if (gResultWork->entryBits & (1 << i)) {
                                MatchPlayer_SetFlag(gPlayers[gResultWork->playerNo[i]].character);
                            }
                        }
                    }
                } else if (gResultWork->entryBits & (1 << gResultWork->cursor)) {
                    request_bank_twelve_sound_by_event(6);
                    gResultWork->entryBits &= ~(1 << gResultWork->cursor);
                    ResultScreen_CountEntries();
                } else if (gResultWork->entryState[gResultWork->cursor] != 1 && gResultWork->freeEntries > 0
                           && gResultWork->entryCount < gResultWork->freeEntries) {
                    request_bank_twelve_sound_by_event(3);
                    gResultWork->entryBits |= 1 << gResultWork->cursor;
                    ResultScreen_CountEntries();
                }
            }
        } else if (++gResultWork->idleFrames >= 18000) {
            gResultWork->step = 3;
            gResultWork->fadeFrames = 20;
            configure_stream_channel_level_ramp(0, 0, 10);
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
            if (D_008B90A3[0] == 0) {
                ResultScreen_DrawPlayersPage();
            } else {
                ResultScreen_DrawPlayersDifficulty();
            }
            break;
        case 1:
            if (gResultWork->pressed == 0x200) {
                gResultWork->view++;
                request_bank_twelve_sound_by_event(4);
            }
            ResultScreen_DrawStatsPage();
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
            ResultScreen_DrawEventList();
            break;
        }
        break;
    case 2:
        break;
    /* Close: let the music fade for 20 frames, then wait 10 more, free the pictures and say it is over. */
    case 3:
        if (--gResultWork->fadeFrames == 0) {
            gResultWork->fadeFrames = 10;
            gResultWork->step++;
            stop_three_stream_channels();
        }
        break;
    case 4:
        if (--gResultWork->fadeFrames == 0) {
            release_assets_by_key_range(0x2600, 5);
            gResultWork = NULL;
#ifdef VERSION_F1_US
            set_active_font_no_shadow(0);
#endif
            return 1;
        }
        break;
    }
    return 0;
}

/* Draws the first page of an online game's results: the name of the character we played, the share of events found,
   the time with its rank, the facts and the points, with a mark on a new record; a mark that is on when our
   character was out at the end (ownCharOut); then how many more players the address book holds, and the other
   players: who they played, their ids and handles, and whether they are marked for the address book or in it
   already. ResultScreen_RunOnline calls it once a frame while the players page shows and the lobby byte D_008B90A3
   is 0 (not known yet; the lobby's game start reads it too). Text sizes are 16 to 24 pixels.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void ResultScreen_DrawPlayersPage(void) {
    s32 i;
    TextPos *at;
    char *text;
    s32 j;
    u16 id;
    RankLetters rank;
    s32 x;
    s32 y;
    char buf[64];
    char **head;
    s32 n;
    Character *who;
    s32 k;

    rank = gPlayersPageRanks;
    /* The page's frame, rows and boxes, the cursor, and the record marks. */
    ResultScreen_DrawFrame();
    ScreenSprites_Draw(gPlayersPageRows, 5, 0xFF2006C0, 0);
    ScreenSprites_Draw(gPlayersPageBoxes, 17, -1, 0);
    if (gGame.ownCharOut != 0) {
        ScreenSprites_Draw(gPlayersPageMarkOn, 1, -1, 0);
    } else {
        ScreenSprites_Draw(gPlayersPageMarkOff, 1, -1, 0);
    }
    ScreenSprites_Draw(gPlayersPageLabels, 2, -1, 0);
    ScreenSprites_Draw(gPlayersListRows, 1, 0xFFB712FF, 0);
    ScreenSprites_Draw(gPlayersListHeading, 1, 0xFF2006C0, 0);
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
        ScreenSprites_Draw(gPlayersPageTimeRecord, 1, -1, 0);
    }
    if (gScoreRecords.bestPoints != 0) {
        ScreenSprites_Draw(gPlayersPagePointsRecord, 1, -1, 0);
    }
    set_active_font_draw_order(-2);
    set_font_square_size(20);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(gResultHeadingColor[0]);
    /* The headings, then our five values: who we played, events found, the time with its rank, facts found and
       points. */
    head = get_results_heading_group(0);
    at = gPlayersPageTextPos;
    set_active_font_cursor_xy(at[0].x, at[0].y);
    draw_text_at_cursor(head[0]);
    set_active_font_cursor_xy(at[1].x, at[1].y);
    draw_text_at_cursor(head[2]);
    set_active_font_cursor_xy(at[2].x, at[2].y);
    draw_text_at_cursor(head[3]);
    set_active_font_cursor_xy(at[3].x, at[3].y);
    draw_text_at_cursor(head[5]);
    x = at[4].x;
    y = at[4].y;
    at += 5;
    text = buf;
    sprintf(text, gPlayersPageStrFmt, gPlayersPagePointsLabel);
    set_font_square_size(24);
    set_active_font_cursor_xy(x, y);
    draw_text_at_cursor(text);
    for (j = 0; j < 5; j++) {
        s32 x;
        s32 y;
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
                } else {
                    sprintf(text = buf, gPlayersPageBlank);
                }
            } else {
                text = get_scenario_name(who->character);
            }
            break;
        case 1:
            text = buf;
            sprintf(text, gPlayersPagePercentFmt, (u8)Score_GetEventsFoundPercent());
            break;
        case 2:
            text = buf;
            sprintf(text, gPlayersPageTimeFmt, rank.v[gScoreRecords.rank], gResultWork->hours,
                    gResultWork->minutes, gResultWork->seconds);
            if (gScoreRecords.bestTime != 0) {
                set_active_font_packed_rgba(gResultRecordColor[0]);
            }
            break;
        case 3:
            text = buf;
            sprintf(text, gPlayersPageNumberFmt, gWorldState.fileCount);
            break;
        case 4:
            set_font_square_size(24);
            text = buf;
            sprintf(text, gPlayersPagePointsFmt, gScoreRecords.points);
            if (gScoreRecords.bestPoints != 0) {
                set_active_font_packed_rgba(gResultRecordColor[0]);
            }
            break;
        }
        if (j != 6) {
            x -= strlen(text) * 10;
        }
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(text);
    }
    set_active_font_packed_rgba(gResultTextColor[0]);
    set_font_square_size(18);
    x = gPlayersListRoomX;
    y = gPlayersListRoomY;
    /* How much room the address book has left. */
    n = gResultWork->freeEntries - gResultWork->entryCount;
    text = buf;
    if (n <= 0) {
        sprintf(text, gPlayersListFullText, n);
    } else {
        sprintf(text, gPlayersListRoomFmt, n);
    }
#ifdef VERSION_F1_US
    x -= strlen(text) * 9;      /* the US line ends at x */
#endif
    set_active_font_cursor_xy(x, y);
    draw_text_at_cursor(text);
    /* The other three players (or "nobody"): who they played, handle, id, shown or not, marked, and whether the
       address book has them. */
    at = gPlayersListTextPos;
    set_active_font_packed_rgba(gResultTextColor[0]);
    for (i = 0; i < 3; i++) {
        set_font_square_size(18);
        if (i >= gResultWork->playerCount) {
            x = at->x;
            y = at->y;
            at++;
            text = gPlayersListNobody;
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(text);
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
                } else {
                    sprintf(text = buf, gPlayersPageBlank);
                }
            } else {
                text = get_scenario_name(who->character);
            }
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(text);
            x = at->x;
            y = at->y;
            at++;
            text = gResultWork->nameB[i];
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(text);
            x = at->x;
            y = at->y;
            at++;
            text = gResultWork->nameA[i];
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(text);
            x = at->x;
            y = at->y;
            at++;
            text = buf;
            if (can_show_player((DrawObjFull *)&gPlayers[gResultWork->playerNo[i]])) {
                sprintf(text, gPlayersListShownText);
            } else {
                sprintf(text, gPlayersListHiddenText);
            }
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(text);
            x = at->x;
            y = at->y;
            at++;
            if (gResultWork->entryBits & (1 << i)) {
                sprintf(buf, gPlayersListMarkedText);
                set_active_font_cursor_xy(x, y);
                draw_text_at_cursor(buf);
            }
            set_font_square_size(16);
            x = at->x;
            y = at->y;
            at++;
            text = buf;
            switch (gResultWork->entryState[i]) {
            case 0:
                sprintf(text, gPlayersListState0Text);
                break;
            case 1:
                sprintf(text, gPlayersListState1Text);
                break;
            case 2:
                sprintf(text, gPlayersListState2Text);
                break;
            default:
                sprintf(text, gPlayersPageBlank);
                break;
            }
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(text);
        }
    }
    flSetRenderState(0x6C, 1);
}

/* Draws the first page of an online game's results as ResultScreen_DrawPlayersPage does, with a row more for the
   mode and the difficulty. ResultScreen_RunOnline calls it once a frame while the players page shows and the lobby
   byte D_008B90A3 (not known yet) is not 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void ResultScreen_DrawPlayersDifficulty(void) {
    s32 i;
    TextPos *at;
    char *text;
    s32 j;
    u16 id;
    RankLetters rank;
    s32 x;
    s32 y;
    char buf[64];
    char **head;
    s32 n;
    Character *who;
    s32 k;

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
    set_active_font_cursor_xy(at[4].x, at[4].y);
    draw_text_at_cursor(head[5]);
    x = at[5].x;
    y = at[5].y;
    at += 6;
    text = buf;
    sprintf(text, gPlayersPageStrFmt, gPlayersPagePointsLabel);
    set_font_square_size(24);
    set_active_font_cursor_xy(x, y);
    draw_text_at_cursor(text);
    for (j = 0; j < 6; j++) {
        s32 x;
        s32 y;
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
                } else {
                    sprintf(text = buf, gPlayersPageBlank);
                }
            } else {
                text = get_scenario_name(who->character);
            }
            break;
        case 1:
            text = get_mode_and_difficulty_label(gGameDifficulty[0] + 10);
            break;
        case 2:
            text = buf;
            sprintf(text, gPlayersPagePercentFmt, (u8)Score_GetEventsFoundPercent());
            break;
        case 3:
            text = buf;
            sprintf(text, gPlayersPageTimeFmt, rank.v[gScoreRecords.rank], gResultWork->hours,
                    gResultWork->minutes, gResultWork->seconds);
            if (gScoreRecords.bestTime != 0) {
                set_active_font_packed_rgba(gResultRecordColor[0]);
            }
            break;
        case 4:
            text = buf;
            sprintf(text, gPlayersPageNumberFmt, gWorldState.fileCount);
            break;
        case 5:
            set_font_square_size(24);
            text = buf;
            sprintf(text, gPlayersModePagePointsFmt, gScoreRecords.points);
            if (gScoreRecords.bestPoints != 0) {
                set_active_font_packed_rgba(gResultRecordColor[0]);
            }
            break;
        }
        if (j != 6) {
            x -= strlen(text) * 10;
        }
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(text);
    }
    set_active_font_packed_rgba(gResultTextColor[0]);
    set_font_square_size(18);
    x = gPlayersListRoomX;
    y = gPlayersListRoomY;
    n = gResultWork->freeEntries - gResultWork->entryCount;
    text = buf;
    if (n <= 0) {
        sprintf(text, gPlayersListFullText, n);
    } else {
        sprintf(text, gPlayersListRoomFmt, n);
    }
#ifdef VERSION_F1_US
    x -= strlen(text) * 9;      /* the US line ends at x */
#endif
    set_active_font_cursor_xy(x, y);
    draw_text_at_cursor(text);
    at = gPlayersListTextPos;
    set_active_font_packed_rgba(gResultTextColor[0]);
    for (i = 0; i < 3; i++) {
        set_font_square_size(18);
        if (i >= gResultWork->playerCount) {
            x = at->x;
            y = at->y;
            at++;
            text = gPlayersListNobody;
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(text);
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
                } else {
                    sprintf(text = buf, gPlayersPageBlank);
                }
            } else {
                text = get_scenario_name(who->character);
            }
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(text);
            x = at->x;
            y = at->y;
            at++;
            text = gResultWork->nameB[i];
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(text);
            x = at->x;
            y = at->y;
            at++;
            text = gResultWork->nameA[i];
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(text);
            x = at->x;
            y = at->y;
            at++;
            text = buf;
            if (can_show_player((DrawObjFull *)&gPlayers[gResultWork->playerNo[i]])) {
                sprintf(text, gPlayersListShownText);
            } else {
                sprintf(text, gPlayersListHiddenText);
            }
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(text);
            x = at->x;
            y = at->y;
            at++;
            if (gResultWork->entryBits & (1 << i)) {
                sprintf(buf, gPlayersListMarkedText);
                set_active_font_cursor_xy(x, y);
                draw_text_at_cursor(buf);
            }
            set_font_square_size(16);
            x = at->x;
            y = at->y;
            at++;
            text = buf;
            switch (gResultWork->entryState[i]) {
            case 0:
                sprintf(text, gPlayersListState0Text);
                break;
            case 1:
                sprintf(text, gPlayersListState1Text);
                break;
            case 2:
                sprintf(text, gPlayersListState2Text);
                break;
            default:
                sprintf(text, gPlayersPageBlank);
                break;
            }
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(text);
        }
    }
    flSetRenderState(0x6C, 1);
}

/* Texts this file uses. */
char gPlayersPageNumberFmt[] = "%d";
char gPlayersListShownText[] = "ALIVE";
