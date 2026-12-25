/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > page_poster.c */
/* NETWK.BIN: two of the web browser's top modes. The page poster (top mode 1, BsPoster_RunStage) sends the player's
   user id and connection id, as a filled-in web form, to the account's address and ends with success or failure. The
   page reader (top mode 2, Browser_RunPageReader) asks for a page, reads the answer and ends; no code in either game
   picks top mode 2, so it may never run. Each top mode has stages (BrowserState.mode) and steps within a stage
   (BrowserState.step), run once a frame from tables. Start at BsPoster_RunStage.

   Moved here from a file that holds code from Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026
   itsbigcforme67 and the mh1-xbox contributors; LICENSES/borrowed-mh1.txt): src/lobby/cnet/cnlbs.c.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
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


/* The page poster's last stage (the page poster sends the player's account details, as a filled-in web form, to the
   account's web page): leaves the browser with success (1). Runs once, when the poster reaches that stage.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH1 0x005F2AC0 (same shape as MH1's BsPosterQuit; calls Browser_LeaveWithResult)
void BsPosterQuit(void) {
    Browser_LeaveWithResult(1);
}

s32 BsRequestCheck(void *);

u16 *run_html_parser_slice(s32);

typedef struct { char *url; s8 unk4; s8 unk5; } NetBsResult;

/* A page reader step (the page reader asks for a web page, reads it and ends): waits for the browser's answer to its
   request. When it worked, keeps where the page's data is and goes on a step; when it failed, or worked but came with
   code 9 (an error the answer carries; what it stands for is not known yet), leaves the browser with failure (-1). Runs
   each frame of that step.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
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

/* A page reader step: starts reading the page that came (working out what is in it and how it is laid out) and goes on
   a step. Runs once, after the answer has come.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void PageReader_StartParse(void) {
    BsParseInitialize();
    BsParseStart(gBrowserWork->pageData);
    gBrowserState->step++;
}

/* A page reader step: reads one slice of the page each frame (1 asks for one slice); when the reader says it is done
   (2), moves to the last stage. Answers 0 and 1 (still reading) do nothing. Runs each frame of that step.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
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

/* A page reader step that ends in failure: once the browser's answer to the request has come, it leaves the browser
   with -1 (failed). It is step 4 of the page reader's steps, which the steps before it never move on to
   (PageReader_WaitParse goes straight to the last stage), so it may never run.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void PageReader_FailAfterAnswer(void) {
    if (BsRequestCheck(gBrowserWork->urlWork) != 0) {
#ifdef VERSION_F2
        gBrowserAwaitingAnswer = 0;
#endif
        Browser_LeaveWithResult(-1);
    }
}

/* The page reader's last stage: leaves the browser with success (1). Runs once, when the reader reaches that stage.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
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

/* Top mode 1 of the web browser (gBrowserTopModes[1]), the page poster, which sends the player's account details to the
   account's web page: runs its current stage (start, post or end) once a frame. The account screens pick top mode 1;
   the browser's frame (Browser_RunFrame) runs it through the top mode table.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void BsPoster_RunStage(void) {
    jtbl_005E1940[gBrowserState->mode]();
}

/* The page poster's first stage: clears the web form and the browser's result, then goes on to the next stage, at step
   0. Runs once, when the poster starts.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void BsPosterInit(void) {
    clear_form_query();
    gBrowserState->mode++;
    gBrowserState->step = 0;
    gBrowserResult = 0;
}

/* BsPosterMain: Bs stands for lobby web browser.
   The page poster's second stage: runs its current step, once a frame (30 a second), while the form is filled in and
   posted.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void BsPosterMain(void) {
    jtbl_005E1950[gBrowserState->step]();
}

/* BsPoster00_PostData0: Bs stands for lobby web browser.
   The page poster's first step: fills the web form's two fields (the user id and the connection id: the number of this
   console's connection to the service) and posts it to the account's address, then waits in step 5. When a field or the
   address is empty, it goes to the last stage (stage 2, the end) instead. Runs once.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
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

/* Top mode 2 of the web browser (the third entry of the top mode table, gBrowserTopModes), once a frame: runs the
   current stage of the page reader, a second poster that sends no form. No code in either game sets the browser to top
   mode 2, so it may never run.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Browser_RunPageReader(void) {
    jtbl_005E1970[gBrowserState->mode]();
}

/* The page reader's first stage: clears the browser's result and goes on to the next stage, at step 0. Runs once, when
   the reader starts (if it ever does: nothing sets its top mode).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void PageReader_Start(void) {
    gBrowserResult = 0;
    gBrowserState->mode++;
    gBrowserState->step = 0;
}

/* The page reader's second stage: runs its current step, once a frame (if the reader ever runs: nothing sets its top
   mode).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void PageReader_RunStage(void) {
    jtbl_005E1980[gBrowserState->step]();
}

/* The page reader's first step: asks for the address the browser started with (the browser's start address,
   startUrl, which Browser_TakeStartUrl keeps) and goes on a step. Runs once, if the page reader ever runs (nothing sets
   its top mode).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void PageReader_RequestPage(void) {
    BsUrlSet(gBrowserWork->urlWork, (u8 *)gBrowserWork + 0x4F7A0);
    gBrowserState->step++;
}
