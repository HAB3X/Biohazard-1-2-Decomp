/* BOTH GAMES | engine > memory > pl_memory.c */
/* Small helpers from Capcom's shared library: a report for the developers, filling memory, and moving memory.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "capcom/ee_stdarg.h"
#include "cri/stdio_2.h"
#include "pl_memory_decls.h"

/* plReport: Capcom's shared library, report.
   By its name and its callers, a report for the programmers, such as "could not load this picture". In the
   finished game it builds the line (fmt is the pattern, the values after it fill the gaps) and keeps it in a piece
   of memory for the message (plReportMessage), but shows it nowhere, so a player never sees it. The online lobby's
   picture loaders still call it when a picture fails to load. Always answers 1.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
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
   Fills a block of memory with one value (memset: "set memory"), a byte at a time; a byte is the smallest piece
   of memory, one number from 0 to 255. In: p, the block; value, the byte; size, how many bytes.
   The memory heap uses it to clear its block records (plmemInit, plmemPullHandle).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
void plMemset(void *p, u8 value, s32 size) {
    u8 *dst = p;
    s32 i;

    for (i = 0; i < size; i++) {
        *dst++ = value;
    }
}

/* plMemmove: Capcom's shared library, memmove.
   Copies a block of memory to another place (memmove: "move memory"), safely even when the two places overlap.
   In: dst, where to; src, where from; size, how many bytes. When the target starts inside the source it copies from
   the last byte backwards, so no byte is overwritten before it has been copied; otherwise forwards.
   The memory heap uses it to slide blocks together when it closes the gaps (plmemCompact).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x001833E0
void plMemmove(void *dst, void *src, s32 size) {
    s32 i;
    /* The two places being copied: cursor[0] where to, cursor[1] where from. Both move one byte each step.
       Code note: kept as a pair, as the same library's records in Street Fighter III 3rd Strike have it; as two
       separate names the rebuilt code differs. */
    s8 *cursor[2];

    cursor[0] = dst;
    cursor[1] = src;
    /* The target starts inside the source: start at both last bytes and copy backwards. */
    if (src < dst && cursor[0] < cursor[1] + size) {
        cursor[0] += size - 1;
        cursor[1] += size - 1;
        for (i = 0; i < size; i++) {
            *cursor[0]-- = *cursor[1]--;
        }
    } else {
        /* Otherwise copy forwards from the first bytes. */
        for (i = 0; i < size; i++) {
            *cursor[0]++ = *cursor[1]++;
        }
    }
}
