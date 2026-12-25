// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > func_00223B90.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/usbkb/func_00223B90.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. The keyboard record is in include/sdk/libusbkb.h.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libusbkb.h"

/* Adds a key to a keyboard's queue of keys waiting to be reported again (key repeat). The queue holds four. The key
   reading (SetResult_Read) calls it when a repeat is due. In: `i`, which keyboard; `v`, the key (0 for an empty
   report). Out: 0 when added, -1 when the queue is full. Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/func_00223B90.c push_repbuf
int push_repbuf(int i, unsigned short v) {
    UsbKbRepeat* q = &USBKB_dev[i].repeat;
    if (q->queued >= 4) return -1;
    /* After the last of the four places, the next key goes in the first again. */
    q->queue[q->queueIn++] = v;
    if (q->queueIn >= 4) q->queueIn = 0;
    q->queued++;
    return 0;
}
