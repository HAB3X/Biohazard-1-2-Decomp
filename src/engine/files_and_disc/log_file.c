// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* BOTH GAMES | engine > files and disc > log_file.c */
/* From Marvel vs. Capcom 2's decomp (g-guthrie/mvc2-ps2-decomp, used with the author's permission): src/nq38_a.c.
   It compiles to the same bytes as Outbreak's.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "sce.h"
#include "libc/stdio_3.h"

s32 flFileWrite(s8 *filename, void *buf, s32 len);
s32 flFileAppend(char *filename, void *buf, s32 len);

extern s32 gLogNeedsHeading;                  /* 1 until the log's heading is written */
extern char kLogFilePath[], kLogFileHeading[]; /* "acrout.txt" and "Debug Message Output for PS2" */

/* flLogOut: Capcom's low-level library, log out.
   (Capcom's low-level library: Capcom's own base code, shared by its games, whose names start with fl.)
   Writes one line to the developers' log file. It is a tool from the game's making; the finished game does
   not use the log.

   In: fmt, a text pattern with gaps, and the values that fill the gaps (as C's printf does). The line is built,
   ended with the two "new line" characters (13 and 10), and added to the end of the log file (acrout.txt,
   kLogFilePath). The first call writes the file's heading (kLogFileHeading) first; gLogNeedsHeading is 1 until
   then. Out: always 1.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Games: Both games.
   Versions: Japanese. */
// src: MVC2 src/nq38_a.c func_003ED0D0
s32 flLogOut(char *fmt, ...) {
    char buf[2048];
    char *ap;
    char *p;
    /* Find the values after fmt (the long line is this compiler's own way of doing it), and build the line. */
    ap = ((char *)__builtin_next_arg(fmt) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8));
    vsprintf(buf, fmt, ap);
    /* End it with the two new-line characters. */
    p = buf + strlen(buf);
#ifdef VERSION_F2_PAL
    *p++ = 13;
    *p++ = 10;
    *p = 0;
#else
    p[0] = 13;
    p[1] = 10;
    p[2] = 0;
#endif
    /* The first time: start the file with its heading. Then add the line to the end. */
    if (gLogNeedsHeading != 0) {
        flFileWrite((s8 *)kLogFilePath, kLogFileHeading, strlen(kLogFileHeading));
        gLogNeedsHeading = 0;
    }
    flFileAppend(kLogFilePath, buf, strlen(buf));
    return 1;
}
