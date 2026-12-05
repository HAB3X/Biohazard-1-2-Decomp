/* Network code helpers: backslash paths and the log that was compiled out.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_arena.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define Net_DebugLog InetDbgPrint
#define Path_ToBackslashes SlashToBackslash

#include "mh2/common.h"
#include "mh2/sif.h"
#include "mh2/arena.h"
#include "mh2/libkernl.h"

/* Turns every '/' of a path into a backslash. */
// src: MH2 0x0030E420
// src: MH1 0x0022FE10
s32 Path_ToBackslashes(char *path) {
    while (*path != 0) {
        if (*path == '/') {
            *path = '\\';
        }
        path++;
    }
    return 0;
}

/* The network code's log, compiled out: it does nothing. Its callers pass three numbers
 * before the format and its arguments (seen: 1, 26 or 27, 1). */
// src: MH2 0x0030E460
// src: MH1 0x0022FE50
void Net_DebugLog(s32 level, s32 id, s32 flags, char *format, ...) {
}
