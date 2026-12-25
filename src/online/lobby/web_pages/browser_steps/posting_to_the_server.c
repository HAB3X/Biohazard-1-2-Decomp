/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > browser steps > posting_to_the_server.c */
/* NETWK.BIN: the steps that post to the server and wait for the answer, for the browser's pages outside the
   portal.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z50.c.

   The names are those projects'; a #define gives the one the game's symbol lists use.

   Poster steps (the poster's own step table; step = BrowserState.step):
     File 1: 0 BsPoster00_PostData0 (talking_to_the_server/page_poster.c), 1 skip_post_step_one, 2 skip_post_step_two,
             3 skip_post_step_three, 4 skip_post_step_four, 5 wait_for_post_answer, 6 wait_for_last_post_answer
     File 2: 0 BsPoster00_PostData0, 1 skip_post_step_two, 2 BsPoster_NextStep (browser_dialog_steps_f2.c), 3 to 6 as
             in File 1
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */

#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "netwk_ver.h"
#include "online_lobby_decls.h"
#include "posting_to_the_server_decls.h"


/* What BsRequestCheck returns once a request has its answer (as MH2's BrowserReq_Poll, which fills BrowserResult). */
BrowserResult *BsRequestCheck(void *work);

/* skip_post_step_one: step 1 of sending a form to the server: nothing to do but go on to the next step.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH1 0x005F2940
void skip_post_step_one(void) {
    gBrowserState->step++;
}

/* skip_post_step_two: step 2: nothing to do but go on.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005F2960
void skip_post_step_two(void) {
    gBrowserState->step++;
}

/* skip_post_step_three: step 3: nothing to do but go on.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005F2980
void skip_post_step_three(void) {
    gBrowserState->step++;
}

/* skip_post_step_four: step 4: nothing to do but go on.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005F29A0
void skip_post_step_four(void) {
    gBrowserState->step++;
}

/* wait_for_post_answer: step 5: waits for the server's answer to the form that was sent, then ends the sending. One
   answer (result 0 with detail 9, a code of the server's whose words are not known yet) starts the whole sending
   again instead, until the tries are used up (three in File 1, two in File 2). File 2 also notes that no answer is
   awaited any more (gBrowserAwaitingAnswer, which Browser_CheckConnection looks at).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void wait_for_post_answer(void) {
    BrowserResult *r = BsRequestCheck(gBrowserWork->urlWork);

    if (r != NULL) {
#ifdef VERSION_F2
        gBrowserAwaitingAnswer = 0;
#endif
        switch (r->result) {
        case BRES_OK:
            if (r->errStep == 9) {
                if (++gBrowserWork->tries != BY_GAME(3, 2)) {
                    gBrowserResult = BROWSER_RUNNING;
                    gBrowserState->mode = BMODE_START;
                    gBrowserState->step = 0;
                } else {
                    gBrowserState->mode = BMODE_END;
                }
            } else {
                gBrowserState->mode = BMODE_END;
            }
            break;
        default:
            gBrowserState->mode = BMODE_END;
            break;
        }
    }
}

/* wait_for_last_post_answer: step 6: waits for the last answer, then closes the viewer as "failed". File 2 also
   notes that no answer is awaited any more (gBrowserAwaitingAnswer).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void wait_for_last_post_answer(void) {
    if (BsRequestCheck(gBrowserWork->urlWork) != NULL) {
#ifdef VERSION_F2
        gBrowserAwaitingAnswer = 0;
#endif
        gBrowserResult = BROWSER_FAILED;
        gBrowserState->mode = BMODE_DONE;
    }
}
