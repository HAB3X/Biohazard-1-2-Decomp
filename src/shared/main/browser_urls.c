/* The lobby web browser: setting its work's address.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_urls.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define Browser_SetUrl SFTST_SetTstFlg

#include "mh2/common.h"
#include "mh2/browser.h"
#include "mh2/lobby_globals.h"
#include "mh2/nethttp.h"
#pragma rodata on
#pragma rodata off

/* Points work's URL at url (its callers pass gBrowserWork). */
// src: MH2 0x00730AD0
// src: MH1-SYM 0x001EC978
void Browser_SetUrl(BrowserWork *w, char *url) {
    w->url = url;
}
