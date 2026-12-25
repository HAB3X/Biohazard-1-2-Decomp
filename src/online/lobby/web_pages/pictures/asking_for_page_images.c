/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > pictures > asking_for_page_images.c */
/* NETWK.BIN: the lobby's web browser takes a page's answer from the server, then asks for the page's pictures and takes
   them as they come. From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/page_frame.c. MH2's names stay in the
   code; the game's symbol lists give the asm the same names, and a #define below maps a name to the one the asm uses.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#define Browser_SetUrl BsUrlSet
#define BrowserReq_Poll BsRequestCheck

#include "capcom/browser.h"
#include "netwk_browser.h"
#include "capcom/html.h"
#include "capcom/libc.h"
#include "web_pages_loading_and_cache_decls.h"
#include "asking_for_a_page_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "dialog_steps_decls.h"
#include "waiting_for_requests_to_end_decls.h"

/* The tries value that stops the page's reloads (return_to_start_address). */
#ifdef VERSION_F2
#define LAST_TRY 2
#else
#define LAST_TRY 3
#endif

/* An object of the page. */
#define PAGE_OBJ(i) ((BrowserObj *)gBrowserWork->pageObj[i])


/* Takes the page's answer from the server once it has come. Answers 0 while none has, 1 for the page (its HTML kept at
   pageData), 2 when the browser went elsewhere (the start address again, or a redirect's address), -1 for an error, -2
   for an error that ends the browser (an empty page, too many session posts, or the session address failing). Callers
   keep the answer in a one-byte number that can go below 0. The lobby's browser runs it every frame while it waits for
   a page (Browser_WaitForPage and wait_for_cancel_then_show_page call it); the player sees the page, or an error box.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   How the games differ: File 2 notes that the answer came (gBrowserAwaitingAnswer = 0); for result 1 it ends the
   browser (-2) on the browser's first page; for result 4 it gives 2 when it can go back to the start address and -2
   otherwise, with none of File 1's checks.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 Page_Load (mh2-decomp, CC0): src/lobby/page_frame.c
s32 CheckHTMLSource(void) {
    BrowserResult *answer = BrowserReq_Poll((char **)gBrowserWork->urlWork);

    if (answer == NULL) {
        return 0;
    }
#ifdef VERSION_F2
    gBrowserAwaitingAnswer = 0;
#endif
    gBrowserState->forceStyle8 = 0;
    /* By the answer's result, the number the request code (history_and_cache.c, request_queue.c) set: 0 the page came,
       1 the network was not up, 2 the fetch failed, 4 the connection failed, 7 the fetch was stopped, 8 the page had no
       place in the page memory, 9 the server sent the page elsewhere (a redirect), 10 and 11 the server or its proxy
       (a go-between server) asked for a user name and password the browser does not have. 3, 5 and 6 are not set by
       the request code. */
    switch (answer->result) {
    case 0:
        /* 0: the page came. An empty page or too many session posts ends the browser. */
        gBrowserWork->pageData = answer->data;
        if (answer->errStep == 9) {
            gBrowserState->forceStyle8 = 1;
        }
        memset(gBrowserState->msg, 0, sizeof(gBrowserState->msg));
        if (strlen(gBrowserWork->pageData) == 0) {
            gBrowserWork->tries = LAST_TRY;
            gBrowserState->pageMode = CSV_KIND_NONE;
            return -2;
        }
        /* An account page (the start address is one the account texts hold) while those texts are kept
           (gBrowserKeepAccount 1 or 2): shown plain on black. The code shows no reason. */
        if (gBrowserWork->atMmbbUrl != 0) {
            switch ((u8)gBrowserKeepAccount) {
            case 1:
            case 2:
                gBrowserState->bgColor = 0xFF000000; /* black as 0: File 1's page draws treat 0 as no colour */
                gBrowserState->plain = 1;
                break;
            }
        }
        if (gBrowserWork->startPosts > 1) {
            gBrowserWork->tries = LAST_TRY;
            gBrowserState->pageMode = CSV_KIND_NONE;
            return -2;
        }
        return 1;
    case 1:
        /* 1: no network. File 2 ends the browser when this is its first page. */
#ifdef VERSION_F2
        if (gBrowserWork->firstPage != 0) {
            gBrowserWork->tries = LAST_TRY;
            return -2;
        }
#endif
        return -1;
    case 2:
        /* 2: go back to the start address if it can; failing at the session address ends the browser. */
        gBrowserWork->pageData = answer->data;
        if (return_to_start_address() != 0) {
            return 2;
        }
        if (strcmp(BsRouteCurrent(), ((MmbbData *)gBrowserAccount)->sessionUrl) == 0 &&
            strcmp(gBrowserWork->startUrl, ((MmbbData *)gBrowserAccount)->sessionUrl) != 0) {
            gBrowserWork->tries = LAST_TRY;
            gBrowserState->pageMode = CSV_KIND_NONE;
            return -2;
        }
        gBrowserState->plain = 0;
        gBrowserState->forceStyle8 = 1;
        return -1;
    case 3:
        /* 3, 5, 6, 7: an error. */
        return -1;
    case 5:
        return -1;
    case 6:
        return -1;
    case 7:
        return -1;
    case 4:
        /* 4: the connection failed. File 2: 2 when it can go back to the start address, else -2 (the browser ends).
           File 1: as 2, but it ends the browser on its first page, and otherwise reads what came as the page (1). */
        gBrowserWork->pageData = answer->data;
#ifdef VERSION_F2
        return return_to_start_address() ? 2 : -2;
#else
        if (return_to_start_address() != 0) {
            return 2;
        }
        if (gBrowserWork->firstPage != 0) {
            return -2;
        }
        if (strcmp(BsRouteCurrent(), ((MmbbData *)gBrowserAccount)->sessionUrl) == 0 &&
            strcmp(gBrowserWork->startUrl, ((MmbbData *)gBrowserAccount)->sessionUrl) != 0) {
            gBrowserWork->tries = LAST_TRY;
            gBrowserState->pageMode = CSV_KIND_NONE;
            return -2;
        }
        gBrowserState->plain = 0;
        gBrowserState->forceStyle8 = 1;
        return 1; /* unlike case 2's -1: the caller goes on to parse what came */
#endif
    case 8:
        /* 8: no place in the page memory: read what came as the page. */
        gBrowserWork->pageData = answer->data;
        return 1;
    case 9:
        /* 9: a redirect: go to the new address. */
        gBrowserWork->tries = 0;
        SetNextURL(answer->data);
        Browser_ResetToModeOne();
        return 2;
    case 10:
        /* 10, 11: a user name and password needed: an error. */
        return -1;
    case 11:
        return -1;
    default:
        return 0;
    }
}

/* Asks the server for the page's pictures, 20 at most (PAGE_IMG_MAX; the others fail), one request each; a picture with
   no address counts as loaded. The page's step becomes "pictures coming" (PAGE_LOAD_IMAGES, 8) while some are coming,
   else "page done" (PAGE_LOAD_DONE, 10). Runs once after a page has been read and laid out (lay_out_arrived_page calls
   it).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void request_page_images(void) {
    u16 i;
    u8 n = 0;
    char *url;

    /* Each picture of the page, up to the first empty object. */
    for (i = 0; i < PAGE_OBJ_COUNT; i++) {
        BrowserObj *obj = PAGE_OBJ(i);

        if (obj == NULL || !obj->active) {
            break;
        }
        if (obj->kind == PAGE_OBJ_IMAGE) {
            if (gBrowserState->imgCount == PAGE_IMG_MAX) {
                obj->sub = PAGE_IMG_FAILED;
            } else if (*(u8 *)obj->s2 == 0) {
                obj->sub = PAGE_IMG_LOADED;
            } else {
                n++;
                Browser_SetUrl((BrowserWork *)&url, obj->s2);
                BrowserReq_Image(&url);
                PAGE_OBJ(i)->sub = PAGE_IMG_REQUESTED;
                gBrowserState->imgCount++;
            }
        }
    }
    if (n > 0) {
        gBrowserState->page = PAGE_LOAD_IMAGES;
    } else {
        gBrowserState->page = PAGE_LOAD_DONE;
    }
}

/* Code note (match:): the original used other compiler settings from here on (the pragma line). */
#pragma optimization_level 4

/* Looks at the page's picture requests: each picture that has come gets its place in the list of textures (pictures
   loaded into the graphics chip's memory, ready to draw) and is marked loaded (PAGE_IMG_LOADED), or is marked failed
   (PAGE_IMG_FAILED). A picture object whose size field is 16 and whose height equals its texture's gets its texture
   one row taller; the code shows no reason. Once all are in, the page's step becomes "page done" (PAGE_LOAD_DONE) and
   it answers 1; but when the browser was started with a mode other than 0 (initMode) and a picture failed, it answers
   -1 the first time (texFailOnce, set again when the browser starts or a link is followed). Until then the step stays
   "pictures coming" (PAGE_LOAD_IMAGES) and it answers 0. The browser runs it every frame while the pictures come
   (run_shown_page and the request-ending steps call it); the player sees the pictures appear.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 Page_CheckImages (mh2-decomp, CC0): src/lobby/page_frame.c
s32 CheckAllImages(void) {
    u16 i;
    u8 n;
    u8 failed;
    BrowserResult *img; /* an image: data is its texture handle */
    char *url;

    n = 0;
    /* Take each picture that has come in. */
    for (i = 0; i < PAGE_OBJ_COUNT; i++) {
        BrowserObj *obj = PAGE_OBJ(i);

        if (obj == NULL || !obj->active) {
            break;
        }
        if (obj->kind == PAGE_OBJ_IMAGE) {
            n++;
            if (obj->sub == PAGE_IMG_REQUESTED) {
                Browser_SetUrl((BrowserWork *)&url, obj->s2);
                img = BrowserReq_Poll(&url);
                if (img != NULL) {
                    if (img->data == NULL) {
                        PAGE_OBJ(i)->sub = PAGE_IMG_FAILED;
                    } else {
                        PAGE_OBJ(i)->sub = PAGE_IMG_LOADED;
                        PAGE_OBJ(i)->tex = gBrowserWork->texCount;
                        gBrowserWork->texHandle[gBrowserWork->texCount] = *(u32 *)img->data;
                        gBrowserWork->texWidth[gBrowserWork->texCount] = img->w;
                        gBrowserWork->texHeight[gBrowserWork->texCount] = img->h;
                        if (PAGE_OBJ(i)->size == 0x10 &&
                            PAGE_OBJ(i)->h == (f32)gBrowserWork->texHeight[gBrowserWork->texCount]) {
                            gBrowserWork->texHeight[gBrowserWork->texCount]++;
                        }
                        gBrowserWork->texCount++;
                    }
                }
            }
        }
    }
    if (n == 0) {
        gBrowserState->page = PAGE_LOAD_DONE;
        return 1;
    }
    /* Are they all in? Count the failed ones on the way. */
    failed = 0;
    for (i = 0; i < PAGE_OBJ_COUNT; i++) {
        if (PAGE_OBJ(i) == NULL || !PAGE_OBJ(i)->active) {
            break;
        }
        if (PAGE_OBJ(i)->kind == PAGE_OBJ_IMAGE) {
            switch (PAGE_OBJ(i)->sub) {
            case PAGE_IMG_FAILED:
                failed++;
            case PAGE_IMG_LOADED:
                if (--n == 0) {
                    if (gBrowserState->initMode != 0 && failed > 0 && gBrowserWork->texFailOnce != 0) {
                        gBrowserWork->texFailOnce = 0;
                        return -1;
                    }
                    gBrowserState->page = PAGE_LOAD_DONE;
                    return 1;
                }
                break;
            }
        }
    }
    gBrowserState->page = PAGE_LOAD_IMAGES;
    return 0;
}
