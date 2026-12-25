// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > usbkb_8.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/usbkb/usbkb_8.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. The keyboard record is in include/sdk/libusbkb.h.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libusbkb.h"

/* One number-pad key: its raw number and what it stands for. */
typedef struct { unsigned char key; char pad; unsigned short val; } K223F10;

/* The 21 number-pad keys, twice: row 0 with Num Lock off (arrows and editing keys), row 1 with it on (digits). */
extern K223F10 Keypad_table[2][21];

/* Works out what a number-pad key stands for: a digit when Num Lock is on, an arrow or editing key when it is off.
   sceUsbKbCnvRawCode calls it for keys its table marks 0x4000 (number pad). In: `set`, the lock lights (1 is Num
   Lock); `k`, the raw key. Out: the key's value with 0x4000 added (the mark for a number-pad key), or the raw key when
   it is not one of the 21. Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_8.c cnv_keypad
unsigned int cnv_keypad(int set, unsigned char k)  {
    unsigned int c = k;
    unsigned int i;
    int t = set & 1;
    for (i = 0; i < 21; i++) {
        if (k == Keypad_table[t][i].key) {
            c = Keypad_table[t][i].val | 0x4000;
            break;
        }
    }
    return c;
}

/* Chooses how keys are read from one keyboard: 0 with the library's key repeat, 1 raw as the driver reports them. The
   game's keyboard set-up at start-up chooses 0. In: `i`, which keyboard; `mode`. Out: 0, -11 for no such keyboard,
   -12 for a bad mode. Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_8.c sceUsbKbSetReadMode
int sceUsbKbSetReadMode(int i, unsigned int mode)  {
    UsbKbDev* e; int off;
    if (i >= USBKB.max) return -11;
    if (mode >= 2) return -12;
    /* Find keyboard i's record (56 bytes each). */
    off = i * sizeof(UsbKbDev);
    e = (UsbKbDev*)(off + (int)USBKB.dev);
    /* A change of mode starts afresh: the repeat timer, the queue's places, the last report and the repeating key go
       back to 0. The repeat state and the queue's count are left as they are. */
    if (mode != e->rmode) {
        e->repeat.timer = 0;
        e->repeat.queueIn = 0;
        e->repeat.queueOut = 0;
        USBKB.old.len = 0;
        e->repeat.last = 0;
    }
    e->rmode = mode;
    return 0;
}
