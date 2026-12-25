// cc: mwcps2-3.0b52-030722 -O4,p
/* BOTH GAMES | online > connection > cpinet_http_tables.c */
/* CpInet: the HTTP layer's semaphores and tables.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cpinet19.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "kernel.h"
#include "collection_f2.h"
#include "cpinet_http_tables_decls.h"


/* CpInetHttpInitialize: gets the web-page part of the network layer ready (CpInet: network layer).

   It makes two "semaphores" if they do not exist yet. A semaphore is a take-a-number system: only the job holding it
   may use what it guards. The first (Inet_http_static_sema) starts free and guards the tables below (open connections,
   fetches to cancel) and the saved name look-ups (wait_http_static_sema and signal_http_static_sema take and give it
   back); the second (Inet_http_thread_sema) starts taken, and what waits on it is not known yet. Then it empties the
   table of open connections and the table of fetches to cancel (0xFF in every byte is "none") and clears the two error
   numbers.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   It runs when the game starts its web-page task (HttpTaskInitialize) and during DNAS, Sony's online disc check.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002377F0
void CpInetHttpInitialize(void) {
    struct SemaParam sp;

    if (Inet_http_static_sema[0] == 0) {
        memset(&sp, 0, sizeof(sp));
        sp.initCount = 1;
        sp.maxCount = 1;
        Inet_http_static_sema[0] = CreateSema(&sp);
    }
    if (Inet_http_thread_sema[0] == 0) {
        memset(&sp, 0, sizeof(sp));
        sp.maxCount = 1;
        sp.initCount = 0;
        Inet_http_thread_sema[0] = CreateSema(&sp);
    }
    memset(Fd_tbl, 0xFF, sizeof(Fd_tbl));
    memset(Cancel_id, 0xFF, sizeof(Cancel_id));
    Err_no[0] = 0;
    Err_hno[0] = 0;
}
