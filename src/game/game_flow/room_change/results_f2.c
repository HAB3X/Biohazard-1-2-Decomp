/* FILE 2 ONLY | game > game flow > room change > results_f2.c */
/* File 2's online results screen (phase 13): its pictures, the new-fact notes and the save notice. The pages are in
   results_players_f2.c.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"
#include "item.h"
#include "options.h"
#include "rwork.h"
#include "sce.h"
#include "gamecond.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "effect.h"
#include "message.h"
#include "actor_f2.h"
#include "actorm.h"
#include "talkcond.h"
#include "job.h"
#include "task.h"
#include "tim2.h"

#include "result_work.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "collection_f2.h"
#include "game_setup.h"
#include "game_game_flow_room_change_f2_decls.h"
extern ResultSceneWork *gResultWork;

void ResultScreen_LoadPictures(void);
void ResultScreen_DrawEventList(void);
void ResultScreen_DrawNote(void);
char *ResultScreen_DecodeNote(s32 n);
s32 get_first_screen_pack(void);

/* Sets up File 2's online results screen as it opens (step 1 of GamePhase_ShowResultsOnline): clears its working
   record (1,344 bytes, kept in the memory the room script used), reads evelist.dat (the list of events) and
   newfact.dat (the new facts) one after the other, calls func_001DAC80 (not named yet), loads the pictures, keeps the
   first loaded set of screen pictures ("screen pack") and adds this game's results to the system save
   (Results_AddToSystemSave).
   Name: worked out from what it does.
   How the games differ: File 1 also reads spitem.dat (the special items) and loads the pictures first.
   Games: File 2 only.
   Versions: Japanese. */
void ResultScreen_Init(void) {
    s32 size;

    gResultWork = (ResultSceneWork *)gOptions.script;
    memset(gResultWork, 0, 0x540);
    gResultWork->eventText = gOptions.unk6C;
    size = gfx_decode_image_dispatch(D_00752550, gResultWork->eventText, 1, 0);
    gResultWork->noteText = gResultWork->eventText + size;
    gfx_decode_image_dispatch(D_00752580, gResultWork->noteText, 1, 0);
    func_001DAC80();
    ResultScreen_LoadPictures();
    gResultWork->unk90 = get_first_screen_pack();
    Results_AddToSystemSave(0);
}

/* Loads the results screen's pictures from result.tex: the packed file says how many pictures it holds, and each one
   is unpacked and filed under the numbers from 0x2600 up, and where each one is kept. Then it calls func_006BA8C0
   (not named yet) and reloads the item message files. ResultScreen_Init calls it as the online results screen
   opens.
   Name: worked out from what it does.
   How the games differ: File 1 always loads six pictures, each at a fixed place in the unpacked file.
   Games: File 2 only.
   Versions: Japanese. */
void ResultScreen_LoadPictures(void) {
    char name[256];
    s32 *slot;
    s32 i;
    u8 *piece;
    u8 *src;
    u8 *work;
    s32 *entry;
    s32 count;

    set_current_asset_registry_key(0x2600);
    src = (u8 *)gOptions.workMemory;
    work = (u8 *)(gOptions.workMemory + 0x100000);
    strcpy(name, D_00752520);
    if (gfx_decode_image_dispatch(name, src, 1, 0) != 0) {
        entry = (s32 *)(src + 8);
        count = *(s32 *)(src + 4);
        slot = &gResultWork->tex[0];
        for (i = 0; i < count; i++) {
            piece = src + *entry;
            entry += 2;
            lz_decompress_halfwords(piece, work);
            rescache_alloc_load_variantA(i + 0x2600, work);
            *slot = rescache_lookup_current(i + 0x2600);
            slot++;
        }
        func_006BA8C0();
        load_item_message_files(-1);
    }
}

/* Draws the results screen once a frame while it is open: ResultScreen_RunOnline hands it to the drawing code to run
   each frame. In mode 1 (the pages) it draws the page of the current step: 0 the players and the difficulty, 1 the
   stats page and 2 the events list (File 2's copies of those two pages, ResultScreen_DrawStatsPage and
   ResultScreen_DrawEventList, are not named yet). In mode 2 (the notes) it draws a new-fact note instead.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void ResultScreen_Update(void) {
    ResultSceneWork *w = gResultWork;

    if (w != NULL) {
        if (w->mode == 1) {
            switch (w->step) {
            case 0:
                ResultScreen_DrawPlayersDifficulty();
                return;
            case 1:
                ResultScreen_DrawStatsPage();
                return;
            case 2:
                ResultScreen_DrawEventList();
                return;
            default:
                return;
            }
        }
        if (w->mode == 2) {
            ResultScreen_DrawNote();
        }
    }
}

/* Draws one of the new-fact notes, once a frame while it shows (ResultScreen_Update, mode 2): the backdrop and
   panels, then the note line by line, each line centred on the 640-pixel-wide screen, from y 144 pixels down, 24
   pixels a line.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void ResultScreen_DrawNote(void) {
    char line[256];
    s32 len;
    s32 y;
    s32 n;
    s32 x;
    char *text;
    s32 c;

    flSetRenderState(0x6C, 0);
    ScreenSprites_Draw(D_0071B8A8, 1, 0x30000060, 0);
    ScreenSprites_Draw(D_0071C280, 1, -1, 0);
    draw_menu_backdrop_and_border();
    flSetRenderState(0x6C, 0);
    ScreenSprites_Draw(D_0071B8A8, 1, 0, 0);
    ScreenSprites_Draw(D_0071C28C, 0x15, -1, 0);
    set_active_font_draw_order(-2);
    set_active_font_packed_rgba(0x80808080);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    /* Collect each line up to a line break (0xA), then centre it: each letter is 10 pixels wide. */
    y = 0x90;
    text = ResultScreen_DecodeNote(gResultWork->noteIndex);
    len = 0;
    while ((c = *text) != 0) {
        if (c == 0xA) {
            line[len] = 0;
            n = strlen(line);
            x = 0x280 - n * 10;
            set_active_font_cursor_xy(x / 2, y);
            draw_text_at_cursor(line);
            y += 0x18;
            len = 0;
        } else {
            line[len] = c;
            len++;
        }
        text++;
    }
}

/* Draws the picture in resource 0x2600 full screen, once a frame while the save screen runs: results picture 0 (the
   results pictures are loaded first, so the save picture does not replace it).
   Name: worked out from what it does.
   How the games differ: File 1 also writes two lines saying the game can be continued from LOAD GAME next time. File
   2 keeps only the tests before them (the "scenario is ending" mark gGame.unkA6, ownCharOut and the lobby byte that
   is File 1's D_008B90A3, all read by their File 2 addresses); nothing is drawn after them.
   Games: File 2 only.
   Versions: Japanese. */
void SaveNotice_Draw(void) {
    s32 tex = rescache_lookup_current(0x2600);

    if (tex != 0) {
        set_background_colour(0);
        begin_render_pass_once();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        flReloadTexture(1, (u32 *)&tex);
        flSetRenderState(4, tex);
        set_blend_mode(4, 5);
        Sprite2D_DrawTexRectScreen(D_0071C390);
        if (get_session_mode_byte() == 1 && (*(s8 *)0x491346 == 0 || *(s8 *)0x491347 == 0)) {
            /* Code note: match: an early return that changes nothing; the original still reads the byte here. */
            if (*(s8 *)0x86BD53 == 0) {
                return;
            }
        }
    }
}

/* Phase 13 in File 2's online play: the player sees the results screen until it closes, then the save picture fades
   in, the memory card save screen runs, the picture fades out and the game leaves for the title screen (phase 15).
   Runs once a frame from GameTask_RunPhase (through GamePhase_ShowResults).
   Step map (the step lives in the game record, reached through the pointer D_0023AAD0; step2 counts frames, 30 a
   second):
   0 stop the fades, free the cached pictures, and log happening 13 (0xD) in the play log (Log_EventRecordWithValues)
   when the game record's byte unk2A is set (not known yet);
   1 set up the results screen and run on into 2;
   2 run it until it closes;
   3-4 wait a frame each, then load the save picture, start screen fade kind 10 (the fade-in) and wait 10 frames (a
     third of a second);
   5 set up the save screen;
   6 run it until it returns 0, then start fade kind 9 (the fade-out);
   7 a third of a second later release the picture;
   8 leave the game.
   Name: worked out from what it does.
   How the games differ: File 2 frees the texture cache and logs event 0xD in step 0, and sets up the save screen
   with 5 (File 1: 1).
   Games: File 2 only.
   Versions: Japanese. */
void GamePhase_ShowResultsOnline(void) {
    switch (D_0023AAD0->step) {
    /* Stop the fades, clear the backdrop, show the black bars and free the cached textures. */
    case 0:
        LevelFade_Stop();
        Fade_ResetAll();
        Backdrop_Init(0);
        Letterbox_Start(1, 1);
        TexCache_FreeAll();
        if (D_0023AAD0->unk2A != 0) {
            Log_EventRecordWithValues(0xD, 0, 0);
        }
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
            Card_SetUpScreenF2(2, 5);
            D_0023AAD0->step++;
        }
        SaveNotice_Draw();
        break;
    /* Run the save screen until it is done, then start the fade out. */
    case 6:
        if (SaveScreen_RunF2() == 0) {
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


/* Reads the text of new-fact note n (0 to 16) for ResultScreen_DrawNote: each note is 256 bytes (0x100) of
   newfact.dat, stored with every bit of every byte flipped (a simple scramble); it is turned back into plain text in
   the working record's note line (noteLine) and returned. Returns nothing (NULL) for a number out of range.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char *ResultScreen_DecodeNote(s32 n) {
    ResultSceneWork *w;
    char *src;
    char *dst;
    s32 len;
    s32 i;

    if (n < 0 || n > 0x10) {
        return NULL;
    }
    w = gResultWork;
    src = (char *)w->noteText;
    /* Code note: match: the note's start is worked out in its own statement, as in the original. */
    src += n << 8;
    dst = w->noteLine;
    len = strlen(src);
    for (i = 0; i < len; i++) {
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
    return gResultWork->noteLine;
}

/* Frees the error picture (the picture filed under 0x4000, written 16384; which error it shows, the code here does not
   say) and packs the used memory together. Only parts of the game still kept as the original machine code use it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void ErrorPicture_Release(void) {
    release_assets_by_key_range(16384, 1);
    flCompact();
}

/* Frees resource 0x2600 (written 9728), the picture SaveNotice_Draw shows, and packs memory, after the picture has
   faded out.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void SaveNotice_ReleasePicture(void) {
    release_assets_by_key_range(9728, 1);
    flCompact();
}
