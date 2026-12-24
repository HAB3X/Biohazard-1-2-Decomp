/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > browser steps > watching_the_connection.c */
/* NETWK.BIN: the browser watching for the network connection going away.

   Browser_CheckConnection is not in a step table: Browser_RunFrame calls it each frame (frame.c).
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "netwk_browser.h"
#include "web_pages.h"
#include "capcom/browser.h"
#include "netwk_ver.h"
#include "sce.h"
#include "online_connection_decls.h"
#include "online_lobby_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "watching_the_connection_decls.h"


void To_ReqCancelWait(s32);
void To_NetErrorDialog(s32);

/* Browser_CheckConnection: watches for the internet connection dropping while the lobby's web page viewer is open.

   When the game runs it: every frame the viewer is up (Browser_RunFrame), except while the log-in is being saved. If
   the player has asked to leave, it starts leaving. Otherwise, the first time the network reports a fault (status 1
   or 2), and unless the viewer was opened on the lobby server's own pages ("lbs://"), it notes the fault and acts by
   where the viewer is: in its ordinary mode it calls off the page or pictures being fetched, or puts up the "network
   error" box; in its other top mode it calls everything off and re-shows the page, or closes the viewer with the
   answer -1.

   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. File 2 does all this only while the viewer is in its running mode, and also resets a retry
   count. */
void Browser_CheckConnection(void) {
    if (gBrowserSub->dlgMode != 4 && BY_GAME(1, gBrowserState->mode == BMODE_RUN)) {
        if (gBrowserLeaving != 0) {
            Browser_StartLeaving();
            return;
        }
        if (gBrowserWork->netError == 0) {
            switch (CpInetGetStatus()) {
            case 1:
            case 2:
                gBrowserWork->netError = 1;
#ifdef VERSION_F2
                f2_D_0024B324 = 0;
#endif
                if (strncmp((char *)gBrowserWork->startUrl, gOwnPagePrefix, strlen(gOwnPagePrefix)) != 0) {
                    gBrowserWork->endReason = 1;
                    gBrowserWork->dlgInputState = BDLG_INPUT_IDLE;
#ifdef VERSION_F2
                    gBrowserWork->tries = 2;
#endif
                    switch (gBrowserTopMode) {
                    case 0:
                        if (BY_GAME(1, gBrowserAwaitingAnswer != 0) && gBrowserState->page == PAGE_LOAD_REQUESTED) {
                            To_ReqCancelWait(PAGE_STEP_WAIT_REQ);
                        } else if (gBrowserState->page == PAGE_LOAD_IMAGES) {
                            To_ReqCancelWait(PAGE_STEP_IMAGES);
                        } else {
                            To_NetErrorDialog(0);
                            gBrowserSub->dlgCursor = 1;
                        }
                        break;
                    case 1:
                        if (gBrowserState->step == PAGE_STEP_DIALOG) {
                            BsRequestCancelAll();
                            gBrowserState->mode = BMODE_RUN;
                            gBrowserState->step = PAGE_STEP_RESHOW;
                        } else {
                            gBrowserResult = -1;
                            gBrowserState->mode = BMODE_DONE;
                        }
                        break;
                    }
                }
                break;
            case 0:
            case 3:
                break;
            }
        }
    }
}
