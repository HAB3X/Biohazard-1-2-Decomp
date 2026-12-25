// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > create_mc2_socket.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BC868.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "sdk/libnetcnfif.h"
extern char netcnfif_card_buffer[];
extern int sceMc2SearchSocket(int, int);
extern int sceMc2CreateSocket(NetcnfifCardLink *, void *);

/* Gets a memory card connection (a "socket": an open line to one card) for the network settings library, which keeps
   the player's connection settings on a card. my_open calls it before it reads a settings file.
   In: `a`, the card port (2 for "mc0", 3 for "mc1"). Out: 0, or -1 when no connection could be opened.
   Name: from Syphon Filter's decomp.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/func_002BC868.c create_mc2_socket
int create_mc2_socket(int a) {
    int r, k;
    /* Step 1. If a connection to that port is already open (the game's own), use it. */
    r = sceMc2SearchSocket(a, 0);
    if (r >= 0) {
        netcnfif_card_link.socket = r;
    /* Step 2. Otherwise, if the library has none of its own, open one on that port, slot 0, with options word 2
       (what that option switches is not known yet), and keep its number. */
    } else if (netcnfif_card_link.port == -1) {
        netcnfif_card_link.flag = 2;
        netcnfif_card_link.port = a;
        netcnfif_card_link.slot = 0;
        k = sceMc2CreateSocket(&netcnfif_card_link, netcnfif_card_buffer);
        if (k < 0) return -1;
        netcnfif_card_link.socket = k;
    }
    /* Step 3. Count one more user of the connection. */
    netcnfif_card_link.users++;
    return 0;
}
