/* FILE 2 ONLY | online > lobby > web pages > browser steps > waiting_for_requests_to_end_f2.c */
/* NETWK.BIN: two of the steps that wait until the requests are cancelled, then end the browser. File 2's own copies:
   the same C as File 1's functions of the same name, with File 2's addresses.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_at.c.
   The names are those projects'.

   Functions of this file, by the page state the browser is in (gBrowserState->page):
     wait_for_cancel_then_quit_one   images still loading: check them; load done: end the browser, end type 1
     wait_for_cancel_then_quit_two   the same, end type 2
   Games: File 2 only.
   Versions: Japanese. */

#include "capcom/browser.h"
#include "netwk_browser.h"
#include "capcom/common_9.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "online_lobby_web_pages_decls.h"


/* wait_for_cancel_then_quit_one: a step of closing the lobby's web page viewer. Each frame it keeps the page on
   screen and waits until the fetches of pictures, which the page's OK link called off (To_ReqCancelWait), have
   stopped; then it closes the viewer, noting the way it ended as 1 (bs_end_type 1: closed with OK).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* wait_for_cancel_then_quit_two: the same step after the page's cancel link, noting the way it ended as 2
   (closed with cancel).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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
