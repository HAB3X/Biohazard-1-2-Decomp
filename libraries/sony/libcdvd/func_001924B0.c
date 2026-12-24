// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > libcdvd > func_001924B0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libcdvd/checkModelVersion.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define D_005FEBF8 D_0021A238
#define func_001A0270 sceOpen
#define func_001A0500 sceClose
#define func_001A08B8 sceRead
#define func_001AD6F8 atoi
#include "http/types_5.h"

extern s32 func_001A0270(void *, s32);
extern s32 func_001A08B8(s32, void *, s32);
extern void func_001A0500(s32);
extern s32 func_001AD6F8(void *);
extern u8 D_005FEBF8[];


/* Reads the console's version text from its built-in memory and compares the number at its end with a fixed one. The
   network settings screens use it to tell newer consoles from older ones. Out: 1 for a newer console, 0 for an older
   one, -1 when the text could not be opened.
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
    fd = func_001A0270(D_005FEBF8, 1);
    if (fd < 0) {
        return -1;
    }
    /* Step 2. Read it one character at a time, up to 256, until its end. */
    i = 0;
    p = buf;
    while (i < 0x100) {
        func_001A08B8(fd, p, 1);
        c = *p;
        p++;
        if (c == 0) {
            break;
        }
        i++;
    }
    /* Step 3. Close it, read the last nine characters as a number, and compare with 20010608. */
    func_001A0500(fd);
    return 0x1315670 < func_001AD6F8(buf + (i - 9));
}
