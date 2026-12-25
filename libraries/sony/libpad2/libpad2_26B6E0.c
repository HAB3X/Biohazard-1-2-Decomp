// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libpad2 > libpad2_26B6E0.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc_26B6E0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libpad2_port.h"


/* Picks one button's value out of the data scePad2Read returned. A "bit" is one on/off switch in the data; a "byte" is
   eight of them, a number from 0 to 255.
   In: `dev`, the connection; `data`, the data; `idx`, which button. Out: for a plain button 1 when pressed and 0 when
   not; for a pressure-sensitive button or a stick its value from 0 to 255; -1 when the controller has no such button.
   No C file in the tree calls it.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B6E0.c scePad2GetButtonInfo
int scePad2GetButtonInfo(int dev, unsigned char *data, int idx) {
    Pad2Button e = pad2_info[dev].buttons[idx];
    unsigned char v;

    /* The controller has this button. */
    if (e.present != 0) {
        switch (e.size) {
        /* A plain button takes one bit. The controller sends 0 for "pressed", so the answer is flipped. */
        case 1:
            if ((data[e.byte] >> e.bit) & 1) return 0;
            return 1;
        /* A pressure button or stick takes eight bits, which may straddle two bytes. */
        case 8:
            v = data[e.byte] >> e.bit;
            if (e.bit != 0) {
                e.byte++;
                v |= data[e.byte] << (8 - e.bit);
            }
            return v;
        default:
            return -1;
        }
    }
    return -1;
}
