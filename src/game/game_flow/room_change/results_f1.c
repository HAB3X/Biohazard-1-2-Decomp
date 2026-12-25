/* FILE 1 ONLY | game > game flow > room change > results_f1.c */
/* File 1's end of a scenario (phase 13): offline only the save picture and the memory card save screen; online the
   results screen first (players, stats and events pages; the players page is in results_players_f1.c).
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "gamedecl.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "talkcond.h"
#include "item.h"
#include "effect.h"
#include "zone.h"
#include "vu0.h"
#include "task.h"
#include "savedtarget.h"
#include "job.h"
#include "camera.h"
#include "result_work.h"
#include "enemy.h"

#include "result_work.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "sce.h"
#include "engine_text_decls.h"
#include "game_game_flow_room_change_decls.h"
#include "menus_character_select_decls.h"
#include "shared_decls.h"
#include "game_game_flow_room_change_f1_decls.h"
extern ResultWork *gResultWork;

void GamePhase_ShowResultsOnline(void);
void SaveNotice_Draw(void);
void SaveNotice_ReleasePicture(void);
void ResultScreen_DrawFrame(void);

/* Phase 13, the end of a scenario. Runs once a frame from GameTask_RunPhase. In online play it hands over to
   GamePhase_ShowResultsOnline (the results screen). Offline the player sees only the save picture fade in, the
   memory card save screen, and the picture fade out; then the game leaves for the title screen (phase 15).
   Step map (the step lives in the game record, reached through the pointer D_0023AAD4; step2 counts frames, 30 a
   second):
   0 stop the fades and clear the screen;
   1-2 start func_836F70 and wait until func_837040 answers (two functions of the online library, not named yet);
   3-4 run on into a one-frame wait;
   5 load the save picture, start screen fade kind 10 (the fade-in) and wait 10 frames (a third of a second);
   6 set up the save screen;
   7 run it until it returns 0, then start fade kind 9 (the fade-out);
   8 a third of a second later release the picture;
   9 tell the title screen where to go and leave the game.
   Name: worked out from what it does.
   Code note: match: `p`, the step byte's place, is taken before the switch and used by step 3, as in the original.
   Games: File 1 only.
   Versions: Japanese. */
void GamePhase_ShowResults(void) {
    GameState *g;
    s8 *p;

    /* Online play has its own results screen. */
    if (get_session_mode_byte() == 1) {
        GamePhase_ShowResultsOnline();
        return;
    }
    g = D_0023AAD4;
    p = &g->step;
    switch (*p) {
    /* Stop the fades, clear the backdrop and show the black bars. */
    case 0:
        LevelFade_Stop();
        Fade_ResetAll();
        Backdrop_Init(0);
        Letterbox_Start(1, 1);
        func_1CFC50();
        D_0023AAD4->step++;
        break;
    case 1:
        func_836F70();
        D_0023AAD4->step++;
    /* Step 1 runs on into this wait. */
    case 2:
        if (func_837040() != 0) {
            D_0023AAD4->step++;
        }
        break;
    /* Steps 3 and 4 run on into each other; step 5 follows on the next frame. */
    case 3:
        (*p)++;
    case 4:
        D_0023AAD4->step++;
        D_0023AAD4->step2 = 1;
        break;
    /* Load the save picture and start fading it in. */
    case 5:
        if (--g->step2 == 0) {
            SaveNotice_LoadPicture();
            AreaFade_Start(0xA);
            D_0023AAD4->step2 = 0xA;
            D_0023AAD4->step++;
        }
        break;
    /* Faded in: set up the memory card save screen. */
    case 6:
        if (--g->step2 == 0) {
            Fade_ResetAll();
            func_1C0940(2, 1);
            D_0023AAD4->step++;
        }
        SaveNotice_Draw();
        break;
    /* Run the save screen until it is done, then start the fade out. */
    case 7:
        if (func_1C0C20() == 0) {
            D_0023AAD4->step++;
            AreaFade_Start(9);
            D_0023AAD4->step2 = 0xA;
        }
        SaveNotice_Draw();
        break;
    /* Faded out: free the picture. */
    case 8:
        if (--g->step2 == 0) {
            Fade_ResetAll();
            SaveNotice_ReleasePicture();
            D_0023AAD4->step2 = 0xA;
            D_0023AAD4->step++;
        } else {
            SaveNotice_Draw();
        }
        break;
    /* Tell the title screen where to go: when func_34CA70 (not named yet) answers 0, D_00306659 0 sends it to its
       intro and the scenario byte for it (D_0030665B) takes func_34B0C0(0) (not named yet); else D_0030665B takes the
       scenario just played. */
    case 9:
        if (func_34CA70() == 0) {
            D_00306659[0] = 0;
            D_0030665B[0] = func_34B0C0(0);
        } else {
            D_0030665B[0] = gOptions.scenario;
        }
        GamePhase_Enter(GAME_PHASE_LEAVE_GAME);
        break;
    }
}

/* Frees the error picture (the picture filed under 0x4000; which error it shows, the code here does not say) and
   packs the used memory together. Only parts of the game still kept as the original machine code use it; it sits
   with the results code.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void ErrorPicture_Release(void) {
    release_assets_by_key_range(0x4000, 1);
    flCompact();
}

/* Loads the results screen's six pictures from result.tex, files them under the numbers 0x2600 to 0x2605 and keeps
   where each one is. It also marks the files screen, the item messages and the map as not loaded (the results reuse
   their memory), clears the "message playing" mark (msgPlaying) and the game record's byte unkCA (not known yet),
   and loads the item message files again. ResultScreen_Init calls it as the online results screen opens.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void ResultScreen_LoadPictures(void) {
    u8 *buf;
    u8 *end;
    s32 *slot;
    s32 i;

    set_current_asset_registry_key(0x2600);
    buf = (u8 *)gOptions.workMemory;
    end = (u8 *)((u32)buf + 0x100000);
    if (gfx_decode_image_dispatch(D_0070AA00, buf, 1, 0)) {
        lz_decompress_halfwords(buf, end);
        slot = gResultWork->tex;
        for (i = 0; i < 6; i++, slot++) {
            rescache_alloc_load_variantA(0x2600 + i, end + D_006DA2F0[i]);
            *slot = rescache_lookup_current(0x2600 + i);
        }
        gGame.filesScreenLoaded = 0;
        gGame.itemMessagesLoaded = 0;
        gGame.mapLoaded = 0;
        gGame.msgPlaying = 0;
        gGame.unkCA = 0;
        load_item_message_files(0);
    }
}

/* Sets up the online results screen as it opens (step 1 of GamePhase_ShowResultsOnline): clears its working record
   (1,344 bytes, kept in the memory the room script used), loads the pictures, then reads the three text files one
   after the other: evelist.dat (the list of events), spitem.dat (the special items) and newfact.dat (the new facts).
   Last it calls func_1D6CF0 and func_34BBC0 with 0 (neither named yet).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void ResultScreen_Init(void) {
    s32 n;

    gResultWork = (ResultWork *)gOptions.script;
    memset(gResultWork, 0, 0x540);
    ResultScreen_LoadPictures();
    gResultWork->eventText = gOptions.unk6C;
    n = gfx_decode_image_dispatch(D_0070AA30, gResultWork->eventText, 1, 0);
    gResultWork->itemText = gResultWork->eventText + n;
    n = gfx_decode_image_dispatch(D_0070AA60, gResultWork->itemText, 1, 0);
    gResultWork->noteText = gResultWork->itemText + n;
    gfx_decode_image_dispatch(D_0070AA90, gResultWork->noteText, 1, 0);
    func_1D6CF0();
    func_34BBC0(0);
}

/* Draws what every results page shares: the dark backdrop and border, the panels, the mark of the page you are on
   and the two lines of text at the top. Each page's draw function calls it first, once a frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void ResultScreen_DrawFrame(void) {
    flSetRenderState(0x6C, 0);
    ScreenSprites_Draw(D_006D98A8, 1, 0x30000060, 0);
    draw_menu_backdrop_and_border();
    flSetRenderState(0x6C, 0);
    ScreenSprites_Draw(D_006D98A8, 1, 0, 0);
    ScreenSprites_Draw(D_006D9580, 0x16, -1, 0);
    ScreenSprites_Draw(D_006D9688, 2, 0xFFB712FF, 0);
    ScreenSprites_Draw(D_006D96A0, 0xA, -1, 0);
    ScreenSprites_Draw(&D_006D9540[gResultWork->page], 1, -1, 1);
    set_active_font_draw_order(-2);
    set_font_square_size(0x12);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(gResultHeadingColor[0]);
    set_active_font_cursor_xy(D_0023AAA0[0], D_0023AAA0[1]);
    draw_text_at_cursor(gResultWork->lineA);
    set_active_font_cursor_xy(D_0023AAA0[2], D_0023AAA0[3]);
    draw_text_at_cursor(gResultWork->lineB);
}

/* Frees resource 0x2600, the picture SaveNotice_Draw shows, and packs memory. The results phases call it after the
   picture has faded out.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void SaveNotice_ReleasePicture(void) {
    release_assets_by_key_range(0x2600, 1);
    flCompact();
}

/* Draws the picture in resource 0x2600 full screen, once a frame while the save screen runs. It is the save picture
   (save.tm2) offline; online it is results picture 0, as the results pictures are loaded first. Online, unless both
   the "scenario is ending" mark (gGame.unkA6) and ownCharOut (our character is out) are set, and while the lobby
   byte D_008B90A3 (not known yet) is 0, it also writes the two lines that say the game can be continued from LOAD
   GAME next time, at x 70, y 360 pixels.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void SaveNotice_Draw(void) {
    u32 tex;

    tex = rescache_lookup_current(0x2600);
    if (tex != 0) {
        set_background_colour(0);
        begin_render_pass_once();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(4, tex);
        set_blend_mode(4, 5);
        Sprite2D_DrawTexRectScreen(D_006DA330);
        if (get_session_mode_byte() == 1) {
            if (gGame.unkA6 == 0 || gGame.ownCharOut == 0) {
                if (D_008B90A3[0] == 0) {
                    set_font_square_size(0x14);
                    set_active_font_palette_index(0);
                    set_active_font_cursor_xy(0x46, 0x168);
                    set_active_font_packed_rgba(0x80008000);
                    draw_text_at_cursor(D_0023AAC8);
                    draw_text_at_cursor(D_0023AACC);
                }
            }
        }
    }
}

/* Phase 13 in online play: the player sees the results screen (players, stats and events pages) until it closes,
   then the save picture fades in, the memory card save screen runs, the picture fades out and the game leaves for
   the title screen (phase 15). Runs once a frame from GamePhase_ShowResults.
   Step map (the step lives in the game record, reached through the pointer D_0023AAD0; step2 counts frames, 30 a
   second):
   0 stop the fades and clear the screen;
   1 set up the results screen and run on into 2;
   2 run it until it closes;
   3-4 wait a frame each, then load the save picture, start screen fade kind 10 (the fade-in) and wait 10 frames (a
     third of a second);
   5 set up the save screen;
   6 run it until it returns 0, then start fade kind 9 (the fade-out);
   7 a third of a second later release the picture;
   8 leave the game.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GamePhase_ShowResultsOnline(void) {
    switch (D_0023AAD0->step) {
    /* Stop the fades, clear the backdrop and show the black bars. */
    case 0:
        LevelFade_Stop();
        Fade_ResetAll();
        Backdrop_Init(0);
        Letterbox_Start(1, 1);
        func_1CFC50();
        D_0023AAD0->step++;
        break;
    /* Set up the results screen, then run on into step 2. */
    case 1:
        ResultScreen_Init();
        D_0023AAD0->step++;
    /* Run the results screen until the player closes it. */
    case 2:
        if (ResultScreen_RunOnline() != 0) {
            D_0023AAD0->step++;
            D_0023AAD0->step2 = 1;
        }
        break;
    case 3:
        if (--D_0023AAD0->step2 == 0) {
            D_0023AAD0->step++;
            D_0023AAD0->step2 = 1;
        }
        break;
    /* Load the save picture and start fading it in. */
    case 4:
        if (--D_0023AAD0->step2 == 0) {
            SaveNotice_LoadPicture();
            AreaFade_Start(0xA);
            D_0023AAD0->step2 = 0xA;
            D_0023AAD0->step++;
        }
        break;
    /* Faded in: set up the memory card save screen. */
    case 5:
        if (--D_0023AAD0->step2 == 0) {
            func_1C0940(2, 1);
            D_0023AAD0->step++;
        }
        SaveNotice_Draw();
        break;
    /* Run the save screen until it is done, then start the fade out. */
    case 6:
        if (func_1C0C20() == 0) {
            D_0023AAD0->step++;
            AreaFade_Start(9);
            D_0023AAD0->step2 = 0xA;
        }
        SaveNotice_Draw();
        break;
    /* Faded out: free the picture. */
    case 7:
        if (--D_0023AAD0->step2 == 0) {
            Fade_ResetAll();
            SaveNotice_ReleasePicture();
            D_0023AAD0->step2 = 0xA;
            D_0023AAD0->step++;
        } else {
            SaveNotice_Draw();
        }
        break;
    case 8:
        GamePhase_Enter(GAME_PHASE_LEAVE_GAME);
        break;
    }
}

extern ScreenSprite D_006D9CE0[];
extern char *D_006DA020[];
char *SpecialItem_CopyName(u16 id);

/* Draws the results screen's stats page once a frame while you look at it (ResultScreen_RunOnline calls it): the
   panels, fourteen headings, twelve numbers and the names of the special items you found. Headings 5 and 6 show only
   while their mark in the score records (D_00389694) is clear. The first six numbers are percentages (five worked
   out by func_34CE90, not named yet, and the virus percent); the last six are counts ("times", from the score
   records' counts, D_00389688).
   Name: worked out from what it does.
   Code note: match: each loop has its own pointer and counter, as in the original.
   Games: File 1 only.
   Versions: Japanese. */
void ResultScreen_DrawStatsPage(void) {
    char text[64];
    s32 k;
    s16 *p;
    s16 *q;
    char **name;
    s16 *pos;
    s32 i;
    s32 x;
    s32 y;
    s32 v;

    /* The shared frame, then this page's panels and the cursor. */
    ResultScreen_DrawFrame();
    ScreenSprites_Draw(D_006D9C50, 4, 0xFFB712FF, 0);
    ScreenSprites_Draw(D_006D9C80, 8, -1, 0);
    ScreenSprites_Draw(D_006D9CE0, 10, 0xFF2006C0, 0);
    ScreenSprites_Draw(D_006D9D58, 0x35, -1, 0);
    ResultScreen_DrawCursor();
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    pos = D_006D9FE0;
    name = D_006DA020;
    /* The fourteen headings, 18 pixels high (the last seven 16). */
    for (i = 0; i < 14; i++, name++) {
        set_active_font_packed_rgba(D_006D9530[0]);
        x = pos[0];
        y = pos[1];
        pos += 2;
        if (i == 5) {
            set_active_font_packed_rgba(gResultTextColor[0]);
            if (D_00389694[1] == 0) {
                set_font_square_size(0x12);
                set_active_font_cursor_xy(x, y);
                draw_text_at_cursor(*name);
            }
        } else if (i == 6) {
            set_active_font_packed_rgba(gResultTextColor[0]);
            if (D_00389694[0] == 0) {
                set_font_square_size(0x12);
                set_active_font_cursor_xy(x, y);
                draw_text_at_cursor(*name);
            }
        } else {
            if (i < 7) {
                set_font_square_size(0x12);
            } else {
                set_font_square_size(0x10);
            }
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(*name);
        }
    }
    set_active_font_packed_rgba(gResultTextColor[0]);
    q = D_006DA060;
    v = 0;
    /* The twelve numbers: "%3d" then "%" for the first six, "times" for the rest. */
    func_34CE90(D_0023BEA8);
    for (i = 0; i < 12; i++) {
        switch (i) {
        case 0:
            v = D_0023BEA8[0];
            break;
        case 1:
            v = D_0023BEA8[1];
            break;
        case 2:
            v = D_0023BEA8[2];
            break;
        case 3:
            v = D_0023BEA8[3];
            break;
        case 4:
            v = D_0023BEA8[4];
            break;
        case 5:
            v = Player_GetVirusPercent();
            break;
        case 6:
            v = D_00389688[0];
            break;
        case 7:
            v = D_00389688[1];
            break;
        case 8:
            v = D_00389688[2];
            break;
        case 9:
            v = D_00389688[3];
            break;
        case 10:
            v = D_00389688[4];
            break;
        case 11:
            v = D_00389688[5];
            break;
        }
        sprintf(text, D_0070AB88, v);
        if (i >= 6) {
            strcat(text, D_0070AB90);
        } else {
            strcat(text, D_0070AB98);
        }
        x = q[0];
        y = q[1];
        q += 2;
        set_font_square_size(0x10);
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(text);
    }
    set_font_square_size(0x10);
    /* The names of the special items you found. */
    p = D_006DA090;
    for (k = 0; k < gWorldState.fileCount; k++) {
        x = p[0];
        y = p[1];
        p += 2;
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(SpecialItem_CopyName(gWorldState.files[k]));
    }
    flSetRenderState(0x6C, 1);
}

/* Draws a page of the results screen's events list once a frame while you look at it (ResultScreen_RunOnline calls
   it): the panels, arrows when there are events above or below, the completion rate heading (a percentage), then up
   to eight event names from the first one shown.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void ResultScreen_DrawEventList(void) {
    char text[64];
    s32 item;
    s32 i;
    s32 x;
    s32 y;
    s32 end;
    u8 *name;
    s16 *pos;
    s32 page;

    /* The shared frame and this page's panels; an arrow up when events are above, down when more are below. */
    ResultScreen_DrawFrame();
    ScreenSprites_Draw(D_006DA0B0, 1, 0xFFB712FF, 0);
    ScreenSprites_Draw(D_006DA0BC, 8, 0xFF2006C0, 0);
    ScreenSprites_Draw(D_006DA11C, 0x20, -1, 0);
    if (gResultWork->first > 0) {
        ScreenSprites_Draw(D_006DA29C, 1, -1, 0);
    }
    if (gResultWork->first + 8 < gResultWork->count) {
        ScreenSprites_Draw(D_006DA2A8, 1, -1, 0);
    }
    ResultScreen_DrawCursor();
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    set_font_square_size(0x14);
    set_active_font_packed_rgba(gResultTextColor[0]);
    pos = D_006DA2C0;
    /* The heading: the completion rate in percent. */
    sprintf(text, D_0070ABD0, Score_GetEventsFoundPercent() & 0xFF);
    pos += 2;
    set_active_font_cursor_xy(D_006DA2C0[0], D_006DA2C2[0]);
    draw_text_at_cursor(text);
    set_font_square_size(0x12);
    /* Up to eight event names; -1 ends the list early. */
    i = gResultWork->first;
    page = gResultWork->page;
    end = i + 8;
    while (i < end) {
        item = gResultWork->items[i];
        if (item == -1) {
            break;
        }
        x = pos[0];
        y = pos[1];
        pos += 2;
        name = ResultScreen_DecodeLine(page, item);
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor((char *)name);
        i++;
    }
    flSetRenderState(0x6C, 1);
}
