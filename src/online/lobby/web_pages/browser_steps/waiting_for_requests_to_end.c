/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > browser steps > waiting_for_requests_to_end.c */
/* NETWK.BIN: the web browser's steps that wait until what the player stopped or cancelled (a page's request, its
   reading, its pictures) has ended, then do what the player asked for: show the page again, go back or forward, reload,
   leave the browser or show an error. While they wait, most keep the frame drawn (MoveAndTransSet) and the pictures
   loading (CheckAllImages).

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_at.c, src/lobby/f/lb_dd04.c. The names are those projects'.

   Page steps 6 to 15 (BrowserState.step while BrowserState.mode is BMODE_RUN; PAGE_STEP_*), from the step table
   gBrowserLobbySteps, each run once a frame:

     6 wait_for_cancel_then_show_page         7 wait_for_cancel_then_go_in_history   8 end_wait_and_reset_browser
     9 end_wait_and_request_url (File 2: Browser_AddressAction)                      10 end_wait_and_reload_page
     11 wait_for_cancel_then_quit_one          12 wait_for_cancel_then_quit_two
        (File 2 has its own copies of these two, in waiting_for_requests_to_end_f2.c)
     13 wait_for_answer_then_show_error        14 wait_for_cancel_then_show_error
     15 Page_WaitPostThenLeave (frame.c)

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */

#include "capcom/browser.h"
#include "netwk_browser.h"
#include "capcom/common_9.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "online_lobby_web_pages_decls.h"
#include "lobby_web_pages_input_and_focus_decls.h"
#include "waiting_for_requests_to_end_decls.h"

void BsUrlSet(void *, void *);

void To_NetErrorDialog(s32);
s32 BsRequestCheck(void *);

/* Page step 6: waits until what was stopped has ended, then shows the page again: the page's request (until its answer
   comes or fails), the reading of its HTML (dropped at once) or its pictures (until they are all in).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005F3920
void wait_for_cancel_then_show_page(void) {
    MoveAndTransSet();
    switch (gBrowserState->page) {
    case PAGE_LOAD_REQUESTED:
        /* The page was asked for: wait for the answer (or its failure). */
    case PAGE_LOAD_STOPPED:
        switch ((s8)CheckHTMLSource()) {
        case -1:
            To_BodyMain_ActDsp();
            break;
        case 0:
            break;
        case 1:
            To_BodyMain_ActDsp();
            break;
        }
        break;
    case PAGE_LOAD_PARSE_STOPPED:
        /* Its reading was stopped: drop the request and show the page. */
        BsRequestCancelHtml();
        To_BodyMain_ActDsp();
        break;
    case PAGE_LOAD_IMAGES:
        /* Its pictures: wait until they are all in. */
    case PAGE_LOAD_IMAGES_STOPPED:
        if ((s8)CheckAllImages() != 0) {
            To_BodyMain_ActDsp();
        }
        break;
    }
}

/* Page step 7: once the page and its pictures are in, goes back (histDir 1) or forward (2) in the page history.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005F3A20
void wait_for_cancel_then_go_in_history(void) {
    MoveAndTransSet();
    switch (gBrowserState->page) {
    case PAGE_LOAD_IMAGES:
        CheckAllImages();
        break;
    case PAGE_LOAD_DONE:
        switch (gBrowserState->histDir) {
        case 1:
            historyBack();
            break;
        case 2:
            historyForward();
            break;
        }
        break;
    }
}

/* Page step 8: once the page and its pictures are in, sends the browser back to the start of its normal mode.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005F3AB0 (the code of MH1's BsBody08_WaitCancel3; calls Browser_ResetToModeOne)
void end_wait_and_reset_browser(void) {
    MoveAndTransSet();
    switch (gBrowserState->page) {
    case PAGE_LOAD_IMAGES:
        CheckAllImages();
        break;
    case PAGE_LOAD_DONE:
        Browser_ResetToModeOne();
        break;
    }
}

/* Page step 9: once the page and its pictures are in, asks for the page at the address kept in gBrowserState->url, and
   waits for it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void end_wait_and_request_url(void) {
    MoveAndTransSet();
    switch (gBrowserState->page) {
    case PAGE_LOAD_IMAGES:
        CheckAllImages();
        break;
    case PAGE_LOAD_DONE:
        BsUrlSet(gBrowserWork->urlWork, gBrowserState->url);
        BrowserReq_Post((char **)gBrowserWork->urlWork);
        To_BodyMain_RcvSrc();
        break;
    }
}

/* Page step 10: once the page and its pictures are in, loads the page again.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005F3AB0 (the code of MH1's BsBody08_WaitCancel3; calls Page_ReloadOrShow)
void end_wait_and_reload_page(void) {
    MoveAndTransSet();
    switch (gBrowserState->page) {
    case PAGE_LOAD_IMAGES:
        CheckAllImages();
        break;
    case PAGE_LOAD_DONE:
        Page_ReloadOrShow();
        break;
    }
}

/* Page step 11: once the page and its pictures are in, leaves the browser with end type 1 (bs_end_type, which the
   screen that opened it reads).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005F3BF0
void wait_for_cancel_then_quit_one(void) {
    MoveAndTransSet();
    switch (gBrowserState->page) {
    case PAGE_LOAD_IMAGES:
        CheckAllImages();
        break;
    case PAGE_LOAD_DONE:
        bs_end_type = 1;
        To_QuitMain_Init(0);
        break;
    }
}

/* Page step 12: once the page and its pictures are in, leaves the browser with end type 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005F3C60
void wait_for_cancel_then_quit_two(void) {
    MoveAndTransSet();
    switch (gBrowserState->page) {
    case PAGE_LOAD_IMAGES:
        CheckAllImages();
        break;
    case PAGE_LOAD_DONE:
        bs_end_type = 2;
        To_QuitMain_Init(0);
        break;
    }
}

/* Page step 13: once the request has its answer, puts up the network error box over the page, with its cursor on the
   second choice, and goes back to step 5 (the page on screen).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void wait_for_answer_then_show_error(void) {
    if (BsRequestCheck(gBrowserWork->urlWork) != 0) {
#ifdef VERSION_F2
        gBrowserAwaitingAnswer = 0;
#endif
        To_NetErrorDialog(0);
        gBrowserSub->dlgCursor = 1;
        gBrowserState->step = 5;
    }
}

/* Page step 14: once the page and its pictures are in, puts up the network error box over the page, with its cursor on
   the second choice, and goes back to step 5.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005F3D20
void wait_for_cancel_then_show_error(void) {
    switch (gBrowserState->page) {
    case PAGE_LOAD_IMAGES:
        CheckAllImages();
        break;
    case PAGE_LOAD_DONE:
        To_NetErrorDialog(0);
        gBrowserSub->dlgCursor = 1;
        gBrowserState->step = 5;
        break;
    }
}
