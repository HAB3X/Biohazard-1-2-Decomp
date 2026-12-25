// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > libcdvd > func_001924B0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libcdvd/checkModelVersion.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "http/types_5.h"

extern s32 sceOpen(void *, s32);
extern s32 sceRead(s32, void *, s32);
extern void sceClose(s32);
extern s32 atoi(void *);
extern u8 D_0021A238[];


/* Reads the console's version text from its built-in memory and compares the number at its end with a fixed one: the
   date 20010608 (8 June 2001). The screen set-up (sceGsSetDefDispEnv) calls it at start-up to learn whether the
   console keeps a screen-position setting. Out: 1 for a console made after that date, 0 for an older one, -1 when the
   text could not be opened.
   Name: Sony's, from Pro Evolution Soccer 6's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libcdvd/checkModelVersion.c checkModelVersion
s32 checkModelVersion(void) {
    s8 buf[0x100];
    s8 *p;
    s32 fd;
    u32 i;
    s8 c;

    /* Step 1. Open the version text. */
    fd = sceOpen(D_0021A238, 1);
    if (fd < 0) {
        return -1;
    }
    /* Step 2. Read it one character at a time, up to 256, until its end. */
    i = 0;
    p = buf;
    while (i < 0x100) {
        sceRead(fd, p, 1);
        c = *p;
        p++;
        if (c == 0) {
            break;
        }
        i++;
    }
    /* Step 3. Close it, read the last nine characters as a number, and compare with 20010608 (8 June 2001). */
    sceClose(fd);
    return 0x1315670 < atoi(buf + (i - 9));
}
