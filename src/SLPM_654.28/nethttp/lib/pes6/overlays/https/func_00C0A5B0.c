// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C0A5B0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00C09AA0 sceHTTPClose
#define func_00C09FD0 sceHTTPLibCleanUpThreads
#define func_00C0A5B0 sceHTTPLibCleanUp
#include "pes6/https/client_state.h"
extern s32 func_00C09AA0(HttpClient *client);

// src: PES6 src/overlays/https/func_00C0A5B0.c func_00C0A5B0
s32 func_00C0A5B0(HttpClient *client) {
    func_00C09FD0(client);
    if (client->socket != -1 || client->firstThread != -1 || client->secondThread != -1)
        func_00C09AA0(client);
    return 0;
}
