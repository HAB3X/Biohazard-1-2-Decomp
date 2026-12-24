/* BOTH GAMES | engine > memory > pl_memory.c */
/* Small Capcom library helpers: plReport (a debug print), plMemset and plMemmove. */
#include "common.h"
#include "capcom/ee_stdarg.h"
#include "cri/stdio_2.h"
#include "pl_memory_decls.h"

/* plReport: Capcom's shared library, report.
   By its name and its callers, a report for the programmers, such as "could not load this picture". In the
   finished game it builds the line (fmt is the pattern, the values
   after it fill the gaps) and keeps it in plReportMessage, but shows it nowhere, so a player never sees it. The
   online lobby's picture loaders still call it when a picture fails to load. Always answers 1.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x001832E0
// src: MH1 0x00193EF0
s32 plReport(const char *fmt, ...) {
    va_list args;

    va_start(args, fmt);
    vsprintf(plReportMessage, fmt, args);
    return 1;
}

/* plMemset: Capcom's shared library, memset.
   Fills size bytes with a value.
   Both games. */
void plMemset(void *p, u8 value, s32 size) {
    u8 *dst = p;
    s32 i;

    for (i = 0; i < size; i++) {
        *dst++ = value;
    }
}

/* plMemmove: Capcom's shared library, memmove.
   Copies size bytes from src to dst, safely when they overlap (the heap's own memmove): backwards when dst lies inside
   the source.
   Both games. */
// src: MH2 0x001833E0
void plMemmove(void *dst, void *src, s32 size) {
    s32 i;
    /* match: one array of two pointers, as the same library's debug data in Street Fighter III 3rd Strike (SF3) has
       it; two separate pointers lose the copy of the source pointer the original makes before each read. */
    s8 *cursor[2];

    cursor[0] = dst;
    cursor[1] = src;
    if (src < dst && cursor[0] < cursor[1] + size) {
        cursor[0] += size - 1;
        cursor[1] += size - 1;
        for (i = 0; i < size; i++) {
            *cursor[0]-- = *cursor[1]--;
        }
    } else {
        for (i = 0; i < size; i++) {
            *cursor[0]++ = *cursor[1]++;
        }
    }
}
