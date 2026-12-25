/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > reading html > starting_and_running.c */
/* NETWK.BIN: starts the reading of a page's HTML and runs a little of it each frame.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z41.c.
   The names are those projects'.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */

#include "capcom/common_9.h"
#include "lobby_web_pages_reading_html_decls.h"
#include "capcom/html.h"
#include "starting_and_running_decls.h"

extern s32 ParseRet;
extern char *ParseArg;              /* the page's HTML */
#define T0_COUNT (*(volatile u32 *)0x10000000) /* EE timer 0 */

/* BsParseStart: starts reading a web page for the lobby's viewer, unless one is already being read (Bs: lobby web
   browser). In: page, the page's text. Runs when a page has arrived and is to be shown (Page_ParseStep and
   PageReader_StartParse call it).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005D93C0
void BsParseStart(char *page) {
    if (ParseReq == 0) {
        restart_html_parse();
        ParseArg = page;
        ParseReq = 1;
        ParseRet = 0;
    }
}

/* run_html_parser_slice: reads a little more of the web page being loaded, without holding the game up.

   Reading a whole page takes longer than one frame, so each call reads for a short time only, at most 64 (0x40) ticks
   of the console's timer 0, and stops. Start-up (frame.c) sets that timer to mode 0x83, which on the PS2 counts the
   TV picture's line ends, about 15,700 a second, so 64 ticks is about 4 thousandths of a second. In: inFrame, passed
   on to the reader. Out: 0 (none) when no page is being read; otherwise where the answer is kept (ParseCk_ret): 0 or 1
   still reading, 2 finished. (3 is also handled but the reader never gives it.) Runs once a frame while the browser
   waits for a page to be read (BsBody03_PrsSrc and PageReader_WaitParse call it).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005D9410
s16 *run_html_parser_slice(u8 inFrame) {
    s32 result;
    u32 start;

    switch (ParseReq) {
    case 1:
        start = T0_COUNT;
        do {
            result = Html_Parse((u8 *)ParseArg, 1, inFrame) & 0xFFFF;
            /* Keep reading while the page is not finished and at most 64 ticks of the timer have passed (a timer that
               went back to 0 also stops it). Code note: written "<= 0x40" so the program comes out the same as the
               original. */
        } while ((result == 0 || result == 1) && T0_COUNT >= start && T0_COUNT - start <= 0x40);
        switch (result) {
        case 0:
            ParseCk_ret = 0;
            return &ParseCk_ret;
        case 1:
            ParseCk_ret = 1;
            return &ParseCk_ret;
        case 2:
            ParseCk_ret = 2;
            ParseReq = 0;
            return &ParseCk_ret;
        case 3:
            ParseCk_ret = 3;
            ParseReq = 0;
            return &ParseCk_ret;
        }
        break;
    case 0:
        break;
    }
    return NULL;
}
