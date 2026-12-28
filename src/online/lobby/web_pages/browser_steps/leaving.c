/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > browser steps > leaving.c */
/* NETWK.BIN: the lobby browser's last steps as the player leaves it: letting its parts close, freeing the page's
   objects and giving the game a result; also cancelling the requests that are running.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z52.c, src/lobby/f/lb_au.c, src/lobby/f/lb_z61.c.

   The names are those projects'; a #define gives the one the game's symbol lists use.

   Which step runs these (the end steps, BrowserState.step while BrowserState.mode is BMODE_END; PORTAL_END_*), one a
   frame, from the table gBrowserEndSteps:
     1 BsQuit01_Push1   2 free_page_objects_on_quit
     3 release_page_for_quit (File 2 has Browser_LeaveRetry here, in browser_dialog_steps_f2.c)
   Step 0 is Browser_CloseAllDialogs in page_steps.c. The other functions here are called by those steps and by the
   frame.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */

#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "capcom/html.h"
#include "netwk_ver.h"
#include "online_lobby_web_pages_drawing_decls.h"
#include "online_lobby_web_pages_pictures_decls.h"
#include "online_lobby_decls.h"
#include "leaving_decls.h"

/* BsQuit01_Push1: Bs stands for lobby web browser.
   End step 1: steps and draws every layer of the browser (background, page, bars, menu, keyboard, dialog box, pointer)
   once more, so its objects can close, then goes on to step 2.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005F7190
void BsQuit01_Push1(void) {
    BsWorkMove(BLAYER_BACK_IMAGE);
    TransSet(BsBgImgTrans);
    BsWorkMove(BLAYER_PAGE);
    TransSet(BsPageObjTrans);
    BsWorkMove(BLAYER_BARS);
    TransSet(BsHScrlBarTrans);
    TransSet(BsVScrlBarTrans);
    TransSet(BsTitleBarTrans);
    BsWorkMove(BLAYER_MENU);
    TransSet(BsToolMenuTrans);
    BsWorkMove(BLAYER_KEYBOARD);
    TransSet(BsSoftKbdTrans);
    BsWorkMove(BLAYER_BOX);
    TransSet(BsDialogTrans);
    BsWorkMove(BLAYER_POINTER);
    TransSet(BsCursorTrans);
    gBrowserState->step = PORTAL_END_FREE;
}

/* End step 2: frees the page's objects, in order until the first empty place, then goes on to step 3.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void free_page_objects_on_quit(void) {
    u16 i;

    for (i = 0; i < PAGE_OBJ_COUNT; i++) {
        BrowserObj *obj = (BrowserObj *)gBrowserWork->pageObj[i];

        if (obj == NULL) {
            break;
        }
        PageObj_Free(obj);
    }
    gBrowserState->step = PORTAL_END_FINISH;
}

/* End step 3 (File 1): lets go of the page's pictures and every work object, and gives the result "done"
   (BROWSER_DONE). When the reason for leaving (gBrowserState->page, set by To_QuitMain_Init) is 0 or 5, the end steps
   start again from step 0; for 0 a mark of the browser's work (unk6901C) also becomes 3, which says the browser was
   left on its first step. Runs once, as File 1's end step 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void release_page_for_quit(void) {
    release_page_textures();
    if (gBrowserLeaving != 0) {
        gBrowserLeaving = 3;
    }
    BrowserWork_InitFreeList();
    switch (gBrowserState->page) {
    case 0:
        gBrowserWork->unk6901C = 3;
        gBrowserState->mode = BMODE_END;
        gBrowserState->step = PORTAL_END_START;
        break;
    case 5:
        gBrowserState->mode = BMODE_END;
        gBrowserState->step = PORTAL_END_START;
        break;
    }
    gBrowserResult = BROWSER_DONE;
}

/* Cancels every request the browser has running and goes to step `step`, which waits until they have stopped. For the
   30 frames (1 second) after a page set its style (styleWait), only steps 0xB to 0xF may do it. b and c are not
   used. Runs whenever the browser has to stop what it is fetching: when the connection is checked
   (Browser_CheckConnection), when the player stops a page loading (Browser_WaitForPage, run_shown_page), when the
   browser starts to leave (Browser_StartLeaving), from its timers (Browser_Timers) and from the dialog steps.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005FD2C0
void To_ReqCancelWait(int step, int b, int c) {
    switch ((s8)step) {
    default:
        if (gBrowserState->styleWait != 0) {
            break;
        }
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
        switch (gBrowserState->fade) {      /* nor during a fade, on the US and PAL discs */
        case 0:
            break;
        default:
            return;
        }
#endif
        /* falls through */
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE:
    case 0xF:
        BsRequestCancelAll();
        gBrowserState->step = step;
        break;
    }
}

/* Leaves the browser with result (BROWSER_*) for the game: the browser's mode becomes "done" (BMODE_DONE) at its first
   step. Runs from File 2's leaving steps (Browser_Leave, Browser_LeaveRetry) and, in both games, from the page
   poster's and page reader's steps (BsPosterQuit, PageReader_WaitAnswer, PageReader_FailAfterAnswer,
   PageReader_Quit).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Browser_LeaveWithResult(s8 result) {
    gBrowserResult = result;
    gBrowserState->mode = BMODE_DONE;
    gBrowserState->step = 0;
    gBrowserState->sub = 0;
}
