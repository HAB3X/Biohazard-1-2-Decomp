/* BOTH GAMES | online > connection > net_path_and_log.c */
/* Network helpers: turning a path's slashes into backslashes, and the connection log that was compiled out.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_arena.c.
   Games: Both games.
   Versions: Japanese. */

#include "capcom/common_9.h"
#include "capcom/sif_2.h"
#include "capcom/arena.h"
#include "capcom/libkernl_2.h"

/* SlashToBackslash: changes every "/" in a file's path into "\", the form the console's disc-reading code wants. The
   web-page code uses it when a page's address points at a file on the game disc rather than the internet (cp_http.c):
   the file is then read from the disc. In: path, the text, changed in place. Out: always 0.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x0030E420
// src: MH1 0x0022FE10
s32 SlashToBackslash(char *path) {
    while (*path != 0) {
        if (*path == '/') {
            *path = '\\';
        }
        path++;
    }
    return 0;
}

/* InetDbgPrint: does nothing. It was the network code's log for the developers, emptied for the finished game; the
   calls to it are still there. In: three numbers (the calls seen pass 1, 26, 1 or 1, 27, 1 or 1, 7, 0; their use is not
   known), then the message's text with places for numbers, and the numbers.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x0030E460
// src: MH1 0x0022FE50
void InetDbgPrint(s32 level, s32 id, s32 flags, char *format, ...) {
}
