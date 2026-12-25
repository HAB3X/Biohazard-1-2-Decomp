/* FILE 2 ONLY | online > lobby > web pages > browser_dialog_steps_f2.c */
/* NETWK.BIN (the online program), File 2: steps of the lobby's web browser (the screen that shows the server's web
   pages, such as the account page) that only File 2 has: posting, the address window, the account page, and leaving
   a page.

   Each function here sits in one of the browser's step tables (read from File 2's linked NETWK.BIN) in the place
   File 1 has another function. The step is the index into its table:
     poster steps (BrowserState.step, poster mode)   2 BsPoster_NextStep (File 1: skip_post_step_two)
     page steps (BMODE_RUN)                          9 Browser_AddressAction (File 1: end_wait_and_request_url)
     end steps (BMODE_END)                           0 Browser_OpenAccount (File 1: Browser_CloseAllDialogs)
                                                     3 Browser_LeaveRetry (File 1: release_page_for_quit)
                                                     4 Browser_SetupDialog (File 1 has no fifth end step)
     poster mode's end (BMODE_END)                   Browser_Leave (File 1: BsPosterQuit)
     dialog run steps (BrowserSub.dlgStep) and dialog modes (BrowserSub.dlgMode): File 2 uses
                                                     the shared Dialog_EmptyStep (run step 2), Dialog_SaveLogin (mode 4)
                                                     and Dialog_NoStep (mode 8), from dialogs/dialog_steps.c and
                                                     browser_steps/changing_step.c
   Browser_IsDialogIdle and Browser_ClearMode are called from other code, not from a table.

   Games: File 2 only.
   Versions: Japanese. */
#include "capcom/lbnet_proto.h"
#include "browser_calls.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_browser.h"
#include "netwk_f2.h"
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_f2_screens.h"
#include "web_pages.h"
#include "capcom/browser.h"
#include "online_lobby_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "online_lobby_web_pages_decls.h"
#include "online_lobby_web_pages_drawing_decls.h"
#include "online_lobby_web_pages_pictures_decls.h"
#include "online_lobby_web_pages_f2_decls.h"
#include "browser_dialog_steps_f2_decls.h"

#define gMmbbData ((MmbbData *)gBrowserAccount)

void BsUrlSet();
s32 BsRequestCheck();


/* Moves the web browser on to its next step. File 2 puts it where File 1 has skip_post_step_two, as step 2 of posting a
   form to the server.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void BsPoster_NextStep(void) {
    gBrowserState->step++;
}

/* What the browser's address window does once the player has typed an address: while the page's pictures load it checks
   them; when the page is ready it asks the server for the typed address and notes that an answer is awaited
   (gBrowserAwaitingAnswer). Runs every frame as page step 9. File 1's end_wait_and_request_url does the same without
   the note.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Browser_AddressAction(void) {
    MoveAndTransSet();
    switch (gBrowserState->page) {
    case PAGE_LOAD_IMAGES:
        /* The page's pictures are loading: check how far they are. */
        CheckAllImages();
        break;
    case PAGE_LOAD_DONE:
        /* The page is ready: ask the server for the typed address and wait for its answer. */
        BsUrlSet(gBrowserWork->urlWork, gBrowserState->url);
        BrowserReq_Post((char **)gBrowserWork->urlWork);
        gBrowserAwaitingAnswer = 1;
        To_BodyMain_RcvSrc();
        break;
    }
}

/* When the browser is closing to try again (the try-again mark, D_0024B324, is set) and the account page has an
   address, it opens that page and sends the player's user ID and connection ID with it. Otherwise it closes every part
   of the browser's window (page, scroll bars, menu, text entry, pointer) and goes back to loading. Runs as end step 0,
   the first step when the browser closes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Browser_OpenAccount(void) {
    char *url;
    char *id;

    /* Trying again: clear the browser's mode (D_0024AEF8) and look for the account page's address. */
    if (D_0024B324 != 0) {
        D_0024AEF8 = 0;
        url = gMmbbData->nextUrl;
        if (*(u8 *)url != 0) {
            SetNextURL(url);
            id = gBrowserState->formLoginId;
            /* Send the user ID the player typed in the form when it differs from the saved one, else the saved one. */
            if (*(u8 *)id != 0 && strcmp(id, gMmbbData->userId) != 0) {
                BrowserForm_Add(gUserIdField, gBrowserState->formLoginId);
            } else {
                BrowserForm_Add(gUserIdField, gMmbbData->userId);
            }
            BrowserForm_Add(gConnectionIdField, gMmbbData->connectionId);
            BsUrlSet(gBrowserWork->urlWork, gMmbbData->nextUrl);
            BrowserReq_Post((char **)gBrowserWork->urlWork);
            gBrowserAwaitingAnswer = 1;
            gBrowserWork->dlgBoxKind = BDLG_KIND_LOADING_SMALL;
            gBrowserState->step = PAGE_STEP_READY;
            return;
        }
    }
    /* No account page: close every part of the browser's window and go back to loading. */
    gBrowserWork->freedObjs = 0;
    gBrowserWork->dlgBackImgState = BDLG_BACK_CLOSE;
    gBrowserWork->dlgPageState = BDLG_PAGE_CLOSE;
    gBrowserWork->dlgStatusState = BDLG_STATUS_CLOSE;
    gBrowserWork->dlgHScrollState = BDLG_SCROLL_CLOSE;
    gBrowserWork->dlgVScrollState = BDLG_SCROLL_CLOSE;
    gBrowserWork->dlgMenuState = BDLG_MENU_CLOSE;
    gBrowserWork->dlgInputState = BDLG_INPUT_CLOSE;
    gBrowserWork->dlgBoxKind = BDLG_KIND_CLOSE;
    gBrowserWork->dlgPointerState = BDLG_POINTER_CLOSE;
    if ((s8)gBrowserState->initMode == 0) {
        draw_page_frame_and_fade();
    }
    gBrowserState->step = PAGE_STEP_LOAD;
}

/* File 2's end step 3 of the web browser: frees the page's pictures and the browser's work. When the browser is being
   left (its leaving mark is set), the mark becomes 3. When the reason for leaving is 0 (the first page) or 5 (the
   portal), the end steps start again from their first step (both go the same way; for 0 a mark of the browser's work,
   unk6901C, also becomes 3, which says it was left on its first step). The answer to the code that opened the browser
   is 1, or -0x64 (-100, "try again") when the try-again mark (D_0024B324) is set or a login was posted. Runs once, as
   end step 3. File 1's release_page_for_quit does the same without the try-again answer.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Browser_LeaveRetry(void) {
    release_page_textures();
    if (gBrowserLeaving != 0) {
        gBrowserLeaving = 3;
    }
    BrowserWork_InitFreeList();
    /* Page 0 (the first page) also notes that it was left on its first step (3). */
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
    /* The answer: 1 when the browser closed as usual, -100 to try again. */
    gBrowserResult = 1;
    if (D_0024B324 != 0) {
        gBrowserResult = -0x64;
    }
    if (gBrowserWork->loginPosted != 0) {
        Browser_LeaveWithResult(-0x64);
    }
}

/* File 2's end step 4 of the web browser. Each frame it runs the objects of drawing layer 6 and queues the dialog's
   drawing (BsDialogTrans), and waits until the page's address request is ready; then it forgets the next address,
   closes every part of the browser's window and goes back to loading a page. The name comes from the dialog drawing it
   keeps running; what the step does is close the window. Runs every frame as end step 4 (File 1 has no fifth end step).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Browser_SetupDialog(void) {
    BsWorkMove(6);
    TransSet(BsDialogTrans);
    if (BsRequestCheck(gBrowserWork->urlWork) != 0) {
        gBrowserAwaitingAnswer = 0;
        gMmbbData->nextUrl[0] = 0;
        gBrowserWork->freedObjs = 0;
        gBrowserWork->dlgBackImgState = BDLG_BACK_CLOSE;
        gBrowserWork->dlgPageState = BDLG_PAGE_CLOSE;
        gBrowserWork->dlgStatusState = BDLG_STATUS_CLOSE;
        gBrowserWork->dlgHScrollState = BDLG_SCROLL_CLOSE;
        gBrowserWork->dlgVScrollState = BDLG_SCROLL_CLOSE;
        gBrowserWork->dlgMenuState = BDLG_MENU_CLOSE;
        gBrowserWork->dlgInputState = BDLG_INPUT_CLOSE;
        gBrowserWork->dlgBoxKind = BDLG_KIND_CLOSE;
        gBrowserWork->dlgPointerState = BDLG_POINTER_CLOSE;
        if ((s8)gBrowserState->initMode == 0) {
            draw_page_frame_and_fade();
        }
        gBrowserState->step = PAGE_STEP_LOAD;
    }
}

/* Answers 1 while the browser has no page to load (its page step is 0), else 0. File 2's lobby reload asks it before it
   starts the browser again.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s8 Browser_IsDialogIdle(void) {
    return !gBrowserState->page;
}

/* Leaves the web browser with answer 1, or -0x64 (-100, try again) when the browser's mode (D_0024AEF8) is 3. Runs at
   the end of poster mode, where File 1 has BsPosterQuit.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Browser_Leave(void) {
    Browser_LeaveWithResult(1);
    if (D_0024AEF8 == 3) {
        gBrowserResult = -0x64;
    }
}

/* Clears the browser's mode (D_0024AEF8: the lobby reload sets 1 while the browser still has work). Other code calls
   it, not a step table.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Browser_ClearMode(void) {
    D_0024AEF8 = 0;
}
