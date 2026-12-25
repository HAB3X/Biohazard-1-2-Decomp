/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > loading and cache > asking_for_a_page.c */
/* NETWK.BIN: asks for a page, signs in to the portal, and tries a failed page again.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z61.c.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/page_input.c.

   The names are those projects'; a #define gives the one the game's symbol lists use.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */

#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "capcom/html.h"
#include "netwk_browser.h"
#include "netwk_ver.h"
#include "collection_f2.h"
#include "lobby_talking_to_the_server_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "sce.h"
#include "asking_for_a_page_decls.h"

void BsUrlSet(void *work, char *url);
void To_NetErrorDialog(s32);

/* Browser_PostLogin: signs the player in to the game's online service through the lobby's web page viewer.

   It sends two things to the page's address: the user id (the one typed into the page's form if that differs from
   the saved account's, else the saved one) and the connection id. Out: 1 when sent; -1 when the form has no room for
   them. The connection id is read 17 bytes (0x11) into the account record (gBrowserAccount, the MMBB data:
   MmbbData.connectionId, just after the 17-byte user id). Runs when the browser starts its first page request
   (Page_RequestStep) and when it goes back to its start address (return_to_start_address).
   Name: worked out from what it does.

   How the games differ: File 2 also notes that an answer is awaited.

   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
s32 Browser_PostLogin(void) {
    s32 r;
    char *id = gBrowserState->formLoginId;

    if (*(u8 *)id != 0 && strcmp(id, gBrowserAccount) != 0) {
        r = BrowserForm_Add(gUserIdField, gBrowserState->formLoginId);
    } else {
        r = BrowserForm_Add(gUserIdField, gBrowserAccount);
    }
    if (r < 0) {
        return -1;
    }
    if (BrowserForm_Add(gConnectionIdField, gBrowserAccount + 0x11) < 0) {
        return -1;
    }
    /* Send the form, and mark the page as one of the portal's own (plain: drawn with no frame colour and no back
       button). File 2 also notes that an answer is awaited (gBrowserAwaitingAnswer). */
    BrowserReq_Post((char **)gBrowserWork->urlWork);
#ifdef VERSION_F2
    gBrowserState->plain = gBrowserAwaitingAnswer = 1;
#else
    gBrowserState->plain = 1;
#endif
    return 1;
}


/* SetNextURL: sets the address of the web page the viewer is to load next. In: url, the address.
   Name: from Monster Hunter 2's decomp.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
void SetNextURL(char *url) {
    memset(gBrowserState->url, 0, sizeof(gBrowserState->url));
    strcpy(gBrowserState->url, url);
    BsUrlSet(gBrowserWork->urlWork, gBrowserState->url);
}

/* return_to_start_address: when the viewer's very first page failed to load, tries the starting address again.

   It sets that address as the next page first, even when the tries then turn out to be used up. If the address is
   the sign-in page (gSignInUrl), the ids are sent again; otherwise the page is simply loaded again. Out: 2
   when it is trying again; 0 when this was not the first page, or the tries are used up (three in File 1, two in
   File 2).
   Name: worked out from what it does.

   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
s32 return_to_start_address(void) {
    if (gBrowserWork->firstPage != 1) {
        return 0;
    }
    SetNextURL((char *)gBrowserWork->startUrl);
    if (++gBrowserWork->tries != BY_GAME(3, 2)) {
        if (strcmp((char *)gBrowserWork->startUrl, gSignInUrl) == 0) {
            Browser_PostLogin();
            To_BodyMain_RcvSrc();
        } else {
            Browser_ResetToModeOne();
        }
        return 2;
    }
    return 0;
}

/* retry_page_load: tries once more to read the data of a page that failed. Out: 1 when it worked. Otherwise, or when
   the tries are used up (three in File 1, two in File 2), it puts up the "network error" box and answers 2. Runs
   when a page's data could not be read (Browser_WaitForPage, BsBody03_PrsSrc).
   Name: worked out from what it does.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
s32 retry_page_load(void) {
    if (++gBrowserWork->tries != BY_GAME(3, 2)) {
        if (Portal_HandleData() == 1) {
            return 1;
        }
    }
    /* Give up: the page is nothing, and the viewer's end reason is 3, "the page's data could not be read" (1 is a
       network fault; 2 the leave dialog, set when a page could not be fetched or when the player chose to leave). */
    gBrowserState->pageMode = CSV_KIND_NONE;
    gBrowserWork->endReason = 3;
    To_NetErrorDialog(0);
    gBrowserSub->dlgCursor = 1;
    return 2;
}
