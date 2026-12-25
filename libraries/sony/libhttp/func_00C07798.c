// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > func_00C07798.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp).
   sceHTTPFreeURI: frees a parsed address and its strings.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C07798.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00C07798 sceHTTPFreeURI
#define func_00C0B7D0 xfree
#include "http/client_state.h"

/* Frees a split-up web address and each of its parts. The lobby's web browser calls it when it is done with a page's
   address (http_test_09, http_test_11), and the library when it replaces one. In: `address`. Out: 0.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00C07798.c func_00C07798
s32 sceHTTPFreeURI(HttpAddress *address) {
    if (!address) {
        return 0;
    }
    if (address->component[0]) {
        xfree(address->component[0]);
    }
    if (address->component[1]) {
        xfree(address->component[1]);
    }
    if (address->component[2]) {
        xfree(address->component[2]);
    }
    if (address->component[3]) {
        xfree(address->component[3]);
    }
    if (address->suffix[0]) {
        xfree(address->suffix[0]);
    }
    if (address->suffix[1]) {
        xfree(address->suffix[1]);
    }
    xfree(address);
    return 0;
}
