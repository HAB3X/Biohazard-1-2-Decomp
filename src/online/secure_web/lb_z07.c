/* FILE 1 JP/US + FILE 2 ONLY | online > secure web > lb_z07.c */
/* NETHTTP.BIN: shuts Capcom's HTTP client down: libhttps, then libhttp.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z07.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */

#include "sony_libhttp_decls.h"

/* HttpTaskCleanup: switches off the two Sony libraries that fetch web pages (the secure one, then the plain one).
   The game runs it when it leaves the online lobby. Out: always 0.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
// src: MH1 0x005D9620
int HttpTaskCleanup(void) {
    sceHTTPSTerminate();
    sceHTTPTerminate();
    return 0;
}
