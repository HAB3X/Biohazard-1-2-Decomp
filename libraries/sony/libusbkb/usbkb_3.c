// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > usbkb_3.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/usbkb/usbkb_3.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. The keyboard record is in include/sdk/libusbkb.h.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libusbkb.h"

/* Sets how a held key repeats on one keyboard. The game's keyboard set-up at start-up switches repeat off (0, 0); the
   lobby's typing screen sets a delay of 20 and an interval of 4 (a third of a second, then 15 repeats a second at 60
   TV pictures a second). In: `i`, which keyboard (not checked); `a`, TV pictures before the first repeat; `b`, TV
   pictures between repeats. Out: 0, -11 for a negative delay, -12 for a negative interval.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_3.c sceUsbKbSetRepeat
int sceUsbKbSetRepeat(int i, int a, int b)  {
    UsbKbDev* e;
    int off;
    if (a < 0) return -11;
    if (b < 0) return -12;
    /* Find keyboard i's record: each is sizeof(UsbKbDev) = 56 bytes. */
    off = i * sizeof(UsbKbDev);
    e = (UsbKbDev*)(off + (int)USBKB_dev);
    /* Store the two times and start the timer again from 0. */
    e->repeat.interval = b;
    e->repeat.delay = a;
    e->repeat.timer = 0;
    return 0;
}
