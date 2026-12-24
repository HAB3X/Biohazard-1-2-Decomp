/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > page_poster.c */
/* NETWK.BIN: two of the web browser's modes. The page poster (mode 1, BsPoster_RunStage) sends a filled-in web page
 * form to its address and ends with success or failure. The page reader (mode 2, Browser_RunPageReader) asks for a
 * page, reads the answer and ends; no code in either game selects mode 2. Start at BsPoster_RunStage.
 *
 * Moved here from a file that holds code from Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026
 * itsbigcforme67 and the mh1-xbox contributors; LICENSES/borrowed-mh1.txt): src/lobby/cnet/cnlbs.c. */
#include "common.h"
#include "capcom/lbnet_proto.h"
#include "netwk_browser.h"
#include "netwk_front.h"
#include "netwk_ver.h"
#include "online_lobby_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "web_pages.h"
#include "page_poster_externs.h"
#include "capcom/browser.h"


/* BsPosterQuit: lobby web browser, poster quit.
   Ends the page poster with success (the same code as MH1's BsPosterQuit).
   File 1 JP/US only. */
// src: MH1 0x005F2AC0 (same shape as MH1's BsPosterQuit; calls Browser_LeaveWithResult)
void BsPosterQuit(void) {
    Browser_LeaveWithResult(1);
}

s32 BsRequestCheck(void *);

u16 *run_html_parser_slice(s32);

typedef struct { char *url; s8 unk4; s8 unk5; } NetBsResult;

/* Waits for the browser's answer: on success keeps the page it points to and goes on a step, else ends the page reader
   with a failure.
   File 1 JP/US + File 2 only. */
void PageReader_WaitAnswer(void) {
    NetBsResult *r = (NetBsResult *)BsRequestCheck(gBrowserWork->urlWork);

    if (r != 0) {
#ifdef VERSION_F2
        gBrowserAwaitingAnswer = 0;
#endif
        switch (r->unk4) {
        case 0:
            if (r->unk5 == 9) {
                Browser_LeaveWithResult(-1);
            } else {
                gBrowserWork->pageData = r->url;
                gBrowserState->step++;
            }
            break;
        default:
            Browser_LeaveWithResult(-1);
            break;
        }
    }
}

/* Starts reading the page the answer pointed to and goes on a step.
   File 1 JP/US + File 2 only. */
void PageReader_StartParse(void) {
    BsParseInitialize();
    BsParseStart(gBrowserWork->pageData);
    gBrowserState->step++;
}

/* Waits for the page to be read; when it says so, moves the page reader to its last stage.
   File 1 JP/US + File 2 only. */
void PageReader_WaitParse(void) {
    u16 *p = run_html_parser_slice(1);

    if (p != NULL) {
        switch (*p) {
        case 0:
            break;
        case 1:
            break;
        case 2:
            gBrowserState->mode = 2;
            gBrowserState->step = 0;
            break;
        }
    }
}

/* Waits for the browser's answer, then ends the page reader with a failure.
   File 1 JP/US + File 2 only. */
void PageReader_FailAfterAnswer(void) {
    if (BsRequestCheck(gBrowserWork->urlWork) != 0) {
#ifdef VERSION_F2
        gBrowserAwaitingAnswer = 0;
#endif
        Browser_LeaveWithResult(-1);
    }
}

/* Ends the page reader with success (the same code as MH1's BsPosterQuit).
   File 1 JP/US + File 2 only. */
// src: MH1 0x005F2AC0 (same shape as MH1's BsPosterQuit; calls Browser_LeaveWithResult)
void PageReader_Quit(void) {
    Browser_LeaveWithResult(1);
}

typedef struct NetPostForm {
    u8 first[0x11];
    u8 second[0x10C];
    u8 url[1];          /* 0x11D */
} NetPostForm;
extern NetPostForm *gBrowserAccount;             /* the post's form values */
extern void (*jtbl_005E1940[])(void);
extern void (*jtbl_005E1950[])(void);
extern void (*jtbl_005E1970[])(void);
extern void (*jtbl_005E1980[])(void);

/* Runs the page poster's stage (the first of its two step counters).
   File 1 JP/US + File 2 only. */
void BsPoster_RunStage(void) {
    jtbl_005E1940[gBrowserState->mode]();
}

/* BsPosterInit: lobby web browser, poster set up.
   Starts the page poster: clears the form and goes on to its next stage.
   File 1 JP/US + File 2 only. */
void BsPosterInit(void) {
    clear_form_query();
    gBrowserState->mode++;
    gBrowserState->step = 0;
    gBrowserResult = 0;
}

/* BsPosterMain: lobby web browser, poster main.
   Runs the step within the page poster's first stage.
   File 1 JP/US + File 2 only. */
void BsPosterMain(void) {
    jtbl_005E1950[gBrowserState->step]();
}

/* BsPoster00_PostData0: lobby web browser, poster 00 post data 0.
   Fills the post's two fields and sends it to its address; when a field or the address is empty, goes to the last stage
   instead.
   File 1 JP/US + File 2 only. */
void BsPoster00_PostData0(void) {
    if (gBrowserAccount->first[0] != 0 && BrowserForm_Add(gUserIdField, (char *)gBrowserAccount->first) >= 0
        && gBrowserAccount->second[0] != 0 && BrowserForm_Add(gConnectionIdField, (char *)gBrowserAccount->second) >= 0
        && gBrowserAccount->url[0] != 0) {
        BsUrlSet(gBrowserWork->urlWork, gBrowserAccount->url);
        BrowserReq_Post((char **)gBrowserWork->urlWork);
        gBrowserResult = 0;
#ifdef VERSION_F2
        gBrowserAwaitingAnswer = 1;
#endif
        gBrowserState->step = 5;
    } else {
        gBrowserState->mode = 2;
    }
}

/* The browser's mode 2 (the third entry of gBrowserTopModes, the browser's mode table; the page poster is mode 1): runs
   the current stage of the page reader, a second poster that sends no form. No code in either game sets the browser
   to mode 2, so it may never run.
   File 1 JP/US + File 2 only. */
void Browser_RunPageReader(void) {
    jtbl_005E1970[gBrowserState->mode]();
}

/* The page reader's first stage: clears gBrowserResult and goes on to its next stage, step 0.
   File 1 JP/US + File 2 only. */
void PageReader_Start(void) {
    gBrowserResult = 0;
    gBrowserState->mode++;
    gBrowserState->step = 0;
}

/* The page reader's second stage: runs its current step.
   File 1 JP/US + File 2 only. */
void PageReader_RunStage(void) {
    jtbl_005E1980[gBrowserState->step]();
}

/* The page reader's first step: asks the browser for the page whose address the browser keeps at offset 0x4F7A0 of
   its work, then goes on a step.
   File 1 JP/US + File 2 only. */
void PageReader_RequestPage(void) {
    BsUrlSet(gBrowserWork->urlWork, (u8 *)gBrowserWork + 0x4F7A0);
    gBrowserState->step++;
}
