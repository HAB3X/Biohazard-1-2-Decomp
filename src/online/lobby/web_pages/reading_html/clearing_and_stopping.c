/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > reading html > clearing_and_stopping.c */
/* NETWK.BIN: clears what the HTML parser was asked to do and what it found, and stops it.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_ar.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "capcom/lobby_f.h"
#include "netwk_ver.h"
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_browser.h"
#include "clearing_and_stopping_decls.h"

/* BsParseInitialize: gets the web page reader ready for a new page (Bs: lobby web browser). The lobby's screens are
   small web pages; the reader works through a page a little each frame. This clears what it was asked to do and what it
   found last time.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005D93A0
void BsParseInitialize(void) {
    ParseReq = 0;
    memset(ParseCk_ret, 0, 4);
}

/* BsParseCancel: stops the web page reader part-way through a page (the player left the page before it finished
   loading) (Bs: lobby web browser).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void BsParseCancel(void) {
    ParseReq = 0;
}
