/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > browser steps > starting.c */
/* NETWK.BIN: starting the lobby's web browser. One function, run once each time the browser opens (from the account
   screens, the network settings' start page or a lobby page reload; it is not in a step table): it clears the browser's
   work and lists, points the browser's state blocks into its work, sets the default page style and loads the kanji
   dictionary and the font.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */

#include "common.h"
#include "netwk_browser.h"
#include "web_pages.h"
#include "capcom/html.h"
#include "capcom/browser.h"
#include "engine_starting_up_decls.h"
#include "online_lobby_menus_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "online_lobby_web_pages_decls.h"
#include "online_lobby_web_pages_drawing_decls.h"
#include "lobby_web_pages_page_layout_decls.h"
#include "lobby_web_pages_reading_html_decls.h"
#include "online_secure_web_decls.h"
#include "starting_decls.h"
#include "watching_the_connection_decls.h"


void *memset(void *, int, u32);
s32 gfx_decode_image_dispatch(u8 *source, s32 to, s32 flags, s32);
#ifdef VERSION_F1_US
extern s32 us_D_002B8480;   /* US File 1 only (SLUS_207.65 0x2B8480, in the main program): set to 1 when the browser
                               starts in any mode but 1 */
#endif

/* Starts the web browser, once each time it opens (the player opens a portal or lobby page). It first leaves the
   network screens, then clears the browser's work and loads the kanji dictionary and font 7. mode 1 starts it with
   initMode set (the first page gets a black background while it loads). In top mode 1, the page poster (which sends
   the account details to a web page: gBrowserTopModes runs BsPoster_RunStage in top mode 1), it only resets the
   requests and the state block and keeps the rest. Top mode 0, the ordinary browser (the KDDI portal and other
   pages), goes on to set everything up. Runs when the player opens a web page from the online screens (the portal,
   an account page, the lobby's start page).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Browser_Start(u8 mode) {
    s32 i;
    s32 size;

    /* Leave the network screens for the browser (File 2: Net_ScreensStartStop; File 1: Net_LoadOverlay), then reset
       the transfers, the page cache and the HTML reader. */
#ifdef VERSION_F2
    Net_ScreensStartStop(0);
#else
    Net_LoadOverlay(0);
#endif
    TransReset();
    BrowserCache_Init();
    BsParseInitialize();
#ifdef VERSION_F2
    gBrowserAwaitingAnswer = 0;
    f2_D_0024B324 = 0;
#endif
    /* Top mode 1, the page poster: reset the requests and the state block (1,480 bytes) and stop. */
    if (gBrowserTopMode == 1) {
        HttpTaskInitialize();
        memset(gBrowserState, 0, 0x5C8);
        gBrowserWork->tries = 0;
        gBrowserWork->endReason = 0;
        gBrowserWork->netError = 0;
        return;
    }
#ifdef VERSION_F1_US
    us_D_002B8480 = 1;
#endif
    /* Top mode 0, the portal and other pages: point the state block and the small sub-block into the work and clear
       them; keep the account texts when gBrowserKeepAccount asks for it. */
    BrowserWork_InitFreeList();
    HttpTaskInitialize();
    gBrowserAccount = gAccountTexts;
    gBrowserState = (BrowserState *)(gBrowserWork->urlWork + 4);
    gBrowserSub = (BrowserSub *)&gBrowserWork->urlWork[0x5CC];
    memset(gBrowserState, 0, 0x5C8);
    if (gBrowserKeepAccount == 0) {
        memset(gBrowserAccount, 0, 0x332C);
    }
    memset(gBrowserSub, 0, 0x24);
    memset(gBrowserWork->colors, 0, 0x80);
    Browser_InitTextColors();
    /* No page objects; the default style; a black background either way; no margins. */
    for (i = 0; i < PAGE_OBJ_COUNT; i++) {
        gBrowserWork->pageObj[i] = 0;
    }
    gBrowserWork->tries = 0;
    gBrowserWork->texFailOnce = 1;
    gBrowserWork->startPosts = 0;
    gBrowserWork->firstPage = 1;
    gBrowserState->style = HTML_PAGE_STYLE_DEFAULT;
    if (mode == 1) {
        gBrowserState->initMode = 1;
        gBrowserState->bgColor = 0xFF000000;
    } else {
        gBrowserState->initMode = 0;
        gBrowserState->bgColor = 0xFF000000;
    }
    Page_SetMargins(0, 0);
    /* Clear what the last visit left: login, menu, focus, errors, the loaded pictures and the draw commands. */
    gBrowserWork->loginPosted = 0;
    gBrowserWork->gameMenuNo = 0;
    gBrowserWork->focus = 0;
    gBrowserWork->endReason = 0;
    gBrowserWork->netError = 0;
    gBrowserWork->fixedRoute = 0;
    gBrowserWork->pageData = NULL;
    gBrowserWork->texCount = 0;
    gBrowserWork->freedObjs = 0;
    memset(gBrowserWork->texHandle, 0, sizeof(gBrowserWork->texHandle));
    memset(gBrowserWork->texWidth, 0, sizeof(gBrowserWork->texWidth));
    memset(gBrowserWork->texHeight, 0, sizeof(gBrowserWork->texHeight));
    memset(gBrowserWork->cmdBuf, 0, sizeof(gBrowserWork->cmdBuf));
    gBrowserWork->cmdPtr = gBrowserWork->cmdBuf;
    /* A copy of the player's details (464 bytes) for the pages to edit; memory page 0 is the error page. */
    memcpy(gPersonalDataEdit, gPersonalData, 0x1D0);
    gBrowserWork->memPage[0] = gBrowserWork->errorPage;
    gBrowserWork->memPage[1] = NULL;
    gBrowserWork->memPage[2] = NULL;
    /* Set up the keyboard, let 3 frames run, then load the kanji dictionary (when the file is there) and font 7. */
    Lobby_InitKeyboard();
    Frame_RunSystemFrames(3);
    reset_typing_engine();
    size = gfx_decode_image_dispatch(gPathKanjiDictionary, gDictionaryBuffer[0], 0x10001, 0);
    if (size != 0) {
        AskRom_SetDictionary(gDictionaryBuffer[0], size);
    }
    load_font_file(7);
}
