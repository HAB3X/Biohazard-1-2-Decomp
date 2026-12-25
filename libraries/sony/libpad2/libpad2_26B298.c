// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libpad2 > libpad2_26B298.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc_26B298.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libdbc/libdbc_rpc.h"
#include "libpad2.h"
#include "sdk/libpad2_port.h"
extern int scePrintf(const char* fmt, ...);
extern void scePad2InitDmaDBuff(int i);

extern char D_00223220[];

/* Opens a connection to the controller in one port. The game does this once per port; after that it reads the buttons
   through the connection.
   In: `p`, which port and slot to open, with its options and name (when none is given, all are left at zero); `buf`,
   memory for the controller's data, whose place in memory must be a whole multiple of 64 bytes (the hardware copies
   in blocks of 64 bytes). Out: the connection's number, or a negative number on failure.
   Called by PADPortOpen.
   Name: from Sony's library names (Syphon Filter's decomp).
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B298.c scePad2CreateSocket
int scePad2CreateSocket(scePad2SocketParam *p, void *buf) {
    DbcSocketParam s;
    int r;
    /* Step 1. Refuse memory whose place is not a whole multiple of 64 bytes. */
    if ((int)buf & 0x3F) {
        scePrintf(D_00223220 /* "libpad2: buffer addr is not 64 byte align. %08x\n" */, buf);
        return -1;
    }
    /* Step 2. Copy the caller's choices, the 16-letter name too, or use blanks. */
    if (p) {
        s.flag = p->flag;
        s.port = p->port;
        s.slot = p->slot;
        s.number = p->number;
        s.name = *(DbcName *)p->name;
    } else {
        s.flag = 0;
        s.port = 0;
        s.slot = 0;
        s.number = 0;
        s.name.c[0] = 0;
    }
    /* Step 3. Open the connection through the controller-port library (libdbc, which libpad2 sits on) as a
       controller connection, with option 1 switched on as every libdbc caller does. The memory is split in two
       128-byte halves, one for each of the two newest readings. */
    s.type = DBC_TYPE_PAD;
    s.flag |= 1;
    r = sceDbcCreateSocket(&s, buf, (char*)buf + 0x80);
    if (r < 0) return r;
    /* Step 4. Record the connection as open and clear its readings. */
    pad2_info[r].open = 1;
    pad2_info[r].readings = buf;
    scePad2InitDmaDBuff(r);
    return r;
}

