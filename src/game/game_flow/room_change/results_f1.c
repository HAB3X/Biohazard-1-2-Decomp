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
#include "result_screen_draw_event_list_decls.h"
#include "game_phase_show_results_decls.h"

/* Frees the error picture (the picture filed under 0x4000; which error it shows, the code here does not say) and
   packs the used memory together. Only parts of the game still kept as the original machine code use it; it sits
   with the results code.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void ErrorPicture_Release(void) {
    release_assets_by_key_range(ERROR_PICTURE, 1);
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
#ifdef VERSION_F1_US
    /* The US frame has no coloured pair and two sprites fewer. */
    ScreenSprites_Draw(D_006D96A0, 8, -1, 0);
#else
    ScreenSprites_Draw(D_006D9688, 2, 0xFFB712FF, 0);
    ScreenSprites_Draw(D_006D96A0, 0xA, -1, 0);
#endif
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
