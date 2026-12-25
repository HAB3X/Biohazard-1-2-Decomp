/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > dialogs > signin_error.c */
/* NETWK.BIN: the error page for a sign-in the portal turns down.

   The portal answers a request with an error code such as "102-0002". The function looks the code up in a list of 15
   codes, picks one of 7 messages from the browser's string table (kind 6) and whether the page gets a back button,
   builds the error page's HTML and makes it the next page. It does this only for server-list and result pages; for the
   sign-in replies themselves (session and account pages) it does nothing and returns 0. The 15 codes are the strings
   gSignInErr102_0002 and on. File 2 gives every error page a back button.

   Portal_ShowErrorPage is not in a step table: lay_out_arrived_page calls it.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. File 1's European disc has no online play. */

#include "common.h"
#include "libc/string_3.h"
#include "capcom/browser.h"
#include "capcom/html.h"
#include "netwk_browser.h"
#include "collection_f2.h"
#include "signin_error_decls.h"


/* The sign-in error code the server sent ("102-0002" and so on). */
#define ERROR_CODE_OFFSET 0x21E      /* in the account pages' texts: the code, such as "102-0002" */
#define MESSAGE_OFFSET 0x2421        /* in the same block: where the chosen message is copied to */
#define ERROR_CODE ((char *)(gBrowserAccount + ERROR_CODE_OFFSET))
#define MESSAGE ((char *)(gBrowserAccount + MESSAGE_OFFSET))

/* Portal_ShowErrorPage: shows an error page when the game's online service turns the player's sign-in down.

   What the player sees: going online, the game talks to Capcom's sign-in service (the "portal"). When that refuses
   (wrong password, account in use, service closed...), a page comes up with a message, the error's code such as
   "102-0002", and on most errors a Back button.
   When the game runs it: each time an answer from the service has arrived (lay_out_arrived_page).
   How it works: the answer's code is compared with 15 known codes. Each picks one of 7 message texts, numbered 0
   to 6, from the lobby's text list number 6 (BsStrtblGet(6, n); what each says has not been copied here), and says
   whether the page gets a Back button. An unknown code gets message 6. The page is then written as a small web
   page (the lobby's screens are web pages) and made the next page to show.
   In: nothing. ERROR_CODE is the code the service sent and MESSAGE the place the chosen text is copied to: two
   places in the block of memory that holds the player's account texts (gBrowserAccount).
   Out: 1 when the error page was made. 0 when the answer was a sign-in reply itself (session or account data):
   those are left alone. -1 when there is no code (fewer than 8 characters) or the answer is of another kind.
   Name: worked out from what it does.

   How the games differ: File 2 gives every error page a Back button.

   Games: Both games.
   Versions: Japanese. File 1's European disc has no online play. */
s32 Portal_ShowErrorPage(void) {
    char url[256];
    s32 message;     /* which of the 7 error messages (text list 6) */
    u8 back;         /* 1: the error page gets a back button */

    /* A code is 8 characters ("102-0002"). Fewer: the service sent no error. */
    if (strlen(ERROR_CODE) < 8) {
        return -1;
    }
    /* What kind of answer arrived? */
    switch (gBrowserState->pageMode) {
    case CSV_KIND_SESSION:
    case CSV_KIND_ACCOUNT:
        return 0;
    case CSV_KIND_SERVERS:
    case CSV_KIND_RESULT:
        /* A list of servers or a result: compare the code with each known code in turn (each test is true when the
           two texts are the same). Each gSignInErr name holds its code: gSignInErr102_4204 is the text "102-4204".
           Most errors come in a 102 and a 103 form with the same message. */
        if (strcmp(ERROR_CODE, gSignInErr102_0002) == 0 || strcmp(ERROR_CODE, gSignInErr103_0002) == 0) {
            message = 0;
            back = 1;
        } else if (strcmp(ERROR_CODE, gSignInErr102_4000) == 0 || strcmp(ERROR_CODE, gSignInErr103_4000) == 0) {
            message = 0;
            back = 0;
        } else if (strcmp(ERROR_CODE, gSignInErr102_4201) == 0 || strcmp(ERROR_CODE, gSignInErr103_4201) == 0) {
            message = 0;
            back = 1;
        } else if (strcmp(ERROR_CODE, gSignInErr102_4204) == 0 || strcmp(ERROR_CODE, gSignInErr103_4204) == 0) {
            message = 1;
            back = 1;
        } else if (strcmp(ERROR_CODE, gSignInErr102_4205) == 0 || strcmp(ERROR_CODE, gSignInErr103_4205) == 0) {
            message = 0;
            back = 1;
        } else if (strcmp(ERROR_CODE, gSignInErr102_4206) == 0 || strcmp(ERROR_CODE, gSignInErr103_4206) == 0) {
            message = 2;
            back = 1;
        } else if (strcmp(ERROR_CODE, gSignInErr102_4200) == 0) {
            message = 3;
            back = 0;
        } else if (strcmp(ERROR_CODE, gSignInErr102_4203) == 0) {
            message = 4;
            back = 0;
        } else if (strcmp(ERROR_CODE, gSignInErr102_8001) == 0) {
            message = 5;
            back = 1;
        } else {
            /* Any other code: the general message. */
            message = 6;
            back = 1;
        }
        /* Copy the chosen message's text, write the error page into the first in-memory page, and make that page
           the next one shown. */
        strcpy(MESSAGE, BsStrtblGet(6, (s8)message));
#ifdef VERSION_F2
        back = 1;    /* File 2 gives every error page a back button */
#endif
        BsMakeErrorHtml((char *)gBrowserWork->memPage[0], MESSAGE, ERROR_CODE, back);
        sprintf(url, gMemoryPageUrlFormat, 0);
        SetNextURL(url);
        Browser_ResetToModeOne();
        return 1;
    }
    return -1;
}
