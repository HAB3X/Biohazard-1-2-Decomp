// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > libmc2 > func_002B5000.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B5000.c.
   The function below compiles to the same bytes as Outbreak's, under the game's names. Everything else of
   the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
extern int D_00211F90;
extern int D_0025BA04;
#include "sdk/libdbc/libdbc_rpc.h"
extern int _sceMcCoreChangeSocketTypeDbc2Mc(int);

/* Finds the connection already open on a port and slot, and makes it usable for memory card work. In: `port`,
   `slot`, where to look. Out: the connection's number. 0x81018001 library not started. 0x81010010 a card job is running.
   0x81018002 nothing open there.
   Name: from Syphon Filter's decomp. The game's create_mc2_socket calls it.
   Games: Both games; File 2 also has its own copy in run6_lib_mc2_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B5000.c sceMc2SearchSocket
int sceMc2SearchSocket(int port, int slot) {
    DbcSocketParam q;
    int id;
    /* The library must be started, and no card job may be running. */
    if (D_00211F90 == 0) return 0x81018001;
    if (D_0025BA04) return 0x81010010;
    /* Ask the controller-port layer for the connection open there. */
    q.port = port;
    q.slot = slot;
    id = sceDbcSearchPortSpecific(&q);
    if (id < 0) return 0x81018002;
    return _sceMcCoreChangeSocketTypeDbc2Mc(id);
}
