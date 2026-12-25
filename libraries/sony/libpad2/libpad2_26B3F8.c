// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libpad2 > libpad2_26B3F8.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc_26B3F8.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libpad2_port.h"
extern void* memcpy(void* d, const void* s, unsigned int n);
extern int scePad2LinkDriver(int port);

/* Copies the controller's newest button and stick readings to the game. The game calls it every frame for each
   controller; this is how every button press reaches the game.
   In: `port`, the connection; `dst`, where to put the readings. Out: how many bytes were copied, or -1 when no
   controller is answering.
   Called by read_pad_socket (its call is in the asm).
   Name: from Sony's library names (Syphon Filter's decomp).
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B3F8.c scePad2Read
int scePad2Read(int port, unsigned char* dst) {
    Pad2Reading* r;
    /* Step 1. The connection must be open. On first use, find out which kind of controller it is. */
    if (pad2_info[port].open == 0) return -1;
    if (pad2_info[port].linked == 0) {
        if (scePad2LinkDriver(port) < 0) return -1;
    }
    /* Step 2. Pick the newer of the two stored readings. */
    r = scePad2GetSide(port);
    /* Step 3. Copy it out, and work out from the list that follows it where each button sits in the data. */
    if (r->dataLen && r->data) {
        memcpy(dst, r->data, r->dataLen);
        scePad2SetButtonOrder(r->data + r->dataLen, pad2_info[port].buttons);
    }
    /* Step 4. A reading not marked good counts as "no controller". */
    if (r->good == 0) return -1;
    return r->dataLen;
}
