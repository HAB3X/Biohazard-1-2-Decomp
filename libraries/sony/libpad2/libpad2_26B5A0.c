// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libpad2 > libpad2_26B5A0.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc_26B5A0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */


#include "sdk/libpad2_port.h"

extern int scePad2LinkDriver(int dev);

extern int scePad2CheckDma(int dev);

extern void scePad2InitDmaDBuff(int dev);

extern int sceDbcReceiveData(int a, int b, int *len, unsigned char *out);

/* Says what state a controller connection is in. The game checks it before reading buttons, and uses it to notice a
   controller being pulled out. In: `dev`, the connection. Out: the state number the controller reports (one byte, 0 to 255); 0 when nothing can be read.
   Called by read_pad_socket, scePad2GetButtonProfile.
   Name: from Sony's library names (Syphon Filter's decomp).
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B5A0.c scePad2GetState
int scePad2GetState(int dev)  {
    unsigned char data;
    int len;
    long c;
    Pad2Reading *p;

    /* Step 1. On first use, find out which kind of controller it is. */
    if (pad2_info[dev].linked == 0) {
        if (scePad2LinkDriver(dev) < 0) return 0;
    }
    /* Step 2. If a new reading has arrived, take the state from it. A reading not marked good first sends the
       connection back to "find out its kind" (scePad2LinkDriver); if that fails, see `fail` below. */
    if (scePad2CheckDma(dev) != 0) {
        p = scePad2GetSide2(dev);
        if (p->good == 0) {
            if (scePad2LinkDriver(dev) < 0) goto fail;
        }
        data = p->state;
    } else {
        /* Step 3. Otherwise ask the controller for its state directly. The request word is built in four parts:
           12 in its low 14 bits, 2 in the next two (0x8000), 1 in the third byte (0x10000) and 1 in the top byte
           (0x1000000). What each part asks for is not known yet; the bits above those 32 are left as they were. The
           answer is one byte, the state. If the ask fails, mark the connection as needing set-up again and clear its
           readings. */
        c &= ~0x3FFFL;
        c |= 12;
        c &= ~0xC000L;
        c |= 0x8000;
        c &= ~0xFF0000L;
        c |= 0x10000;
        c &= ~0xFF000000L;
        c |= 0x1000000;
        if (sceDbcReceiveData(dev, c, &len, &data) < 0) {
        fail:
            pad2_info[dev].linked = 0;
            scePad2InitDmaDBuff(dev);
            return 0;
        }
    }
    return data;
}
