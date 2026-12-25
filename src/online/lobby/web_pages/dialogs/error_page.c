/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > dialogs > error_page.c */
/* NETWK.BIN: builds the browser's error page.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_error_page.c.

   BsMakeErrorHtml is not in a step table: Portal_ShowErrorPage (signin_error.c) calls it.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */

#include "capcom/common_9.h"
#include "collection_f2.h"

u32 strlen(const char *s);
char gErrorPageHead[332] =
    "<html><head><title>\203G\203\211\201[\211\346\226\312</title></head><body text=\""
    "#000000\" bgcolor=\"#ffffff\"><br><center><table BORDER=\"3\""
    " WIDTH=\"540\" BGCOLOR=\"#FF6600\" ><tr><td><center><font co"
    "lor=\"#FFFFFF\" size=\"5\"><b>\203Q\201[\203\200\212J\216n\217\341\212Q</b></font></cen"
    "ter></td></tr></table></center><br><br><center><table ce"
    "llspacing=\"5\" cellpadding=\"5\" WIDTH=\"560\" ><tr><td>";

char gErrorPageEnd[50] = "<br><br></td></tr></table></center></body></html>";

char gErrorPageEndBack[105] =
    "<br><br></td></tr></table></center><center><A HREF=\"mmbb"
    "://BACK_TO_MENU\">\226\337\202\351</A></center></body></html>";

char gErrorPageCodeLabel[24] = "<br><br>\203G\203\211\201[\216\257\225\312\224\324\215\206:";

/* BsHtmlMemcpy2: adds one piece of text to a web page being written in memory (Bs: lobby web browser). Only
   BsMakeErrorHtml uses it, to build the error page piece by piece. In: the place reached in the page so far, which
   moves on to the piece's last byte (the end mark of a text, which the next piece then writes over); the piece; and
   its length with the end mark. Out: where the piece was put.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007417E0
// src: MH1 0x005FDA50
void *BsHtmlMemcpy2(char **cursor, const void *src, s32 n) {
    void *copy = memcpy(*cursor, src, n);

    *cursor += n - 1;
    return copy;
}

/* BsMakeErrorHtml: writes the lobby's error page (Bs: lobby web browser).

   The lobby's screens are small web pages, so an error is shown by writing a page for it: a ready-made top (title
   and heading, in Japanese), the message, the label "error code:", the code, and a ready-made end, which has a
   "Back" link to the menu when asked for. In: buf, where to write the page; msg, the message; code, the error code's
   text; back, not 0 to add the Back link. Runs when the lobby must show an error: Portal_ShowErrorPage (signin_error.c)
   writes the page this way, and the player sees it as the error screen.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00741830
// src: MH1 0x005FDAA0
void BsMakeErrorHtml(char *buf, char *msg, char *code, s32 back) {
    char *out = buf;

    /* Each piece with its length in bytes: the top 332, the label 24, the end with the Back link 105, the plain end
       50; the message and the code by their own lengths, each with its end mark. */
    BsHtmlMemcpy2(&out, gErrorPageHead, 332);
    BsHtmlMemcpy2(&out, msg, strlen(msg) + 1);
    BsHtmlMemcpy2(&out, gErrorPageCodeLabel, 24);
    BsHtmlMemcpy2(&out, code, strlen(code) + 1);
    if (back != 0) {
        BsHtmlMemcpy2(&out, gErrorPageEndBack, 105);
        return;
    }
    BsHtmlMemcpy2(&out, gErrorPageEnd, 50);
}
