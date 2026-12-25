// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -g
/* BOTH GAMES | libraries > cri > not identified > func_0016C228.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/middleware/cri/cri_cvfs/func_0016C228.c.
   The functions below compile to the same bytes as Outbreak's. The code uses Outbreak's names for them.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "http/types_5.h"

void func_001C48E8__as_memset(s32 *, s32, s32) __asm__("memset");

extern u8 D_0021DFE0[], D_0021E008[], D_0021E030[];

extern void cvFsError(u8 *);

extern u8 *getDevice(s32);

extern void func_001C48E8__as_memset(s32 *, s32, s32);

/* Sets a device's default volume, the one it reads files from when a name gives none. (A device is a place files come
   from, such as the disc; a volume is a named file archive or disc image the device reads files from.) It sends the
   device request 6 (CVFS_OPT_SET_DEF_VOL) with the volume's name in the second of five values. Nothing in the game
   calls it. In: `devname`, the device's name; `volname`, the volume's name. Errors are reported on the debug console (a
   developer's screen).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/middleware/cri/cri_cvfs/func_0016C228.c func_0016C228 (the same bytes as this function, under the donor's name)
void cvFsSetDefVol(s32 devname, s32 volname)  {
    s32 buf[5];
    u8 *dev;
    if (devname == 0) {
        cvFsError(D_0021DFE0); /* "cvFsSetDefVol #1:illegal device name" */
        return;
    }
    if (volname == 0) {
        cvFsError(D_0021E008); /* "cvFsSetDefVol #2:illegal volume name" */
        return;
    }
    dev = getDevice(devname);
    if (dev == 0) {
        cvFsError(D_0021E030); /* "cvFsSetDefVol #3:device not found" */
        return;
    }
    /* Clear the five request values (20 bytes; func_001C48E8__as_memset is the C library's memset, "fill these bytes
       with one value"), put the volume's name in the second, and send request 6 through the device's general request
       function, kept 96 bytes (0x60) into the device's table of functions, when it has one. */
    func_001C48E8__as_memset(buf, 0, 20);
    buf[1] = volname;
    if (*(void **)(dev + 0x60) != 0)
        ((void (*)(s32 *, s32, s32, s32)) * (void **)(dev + 0x60))(buf, 6, 0, 0);
}
