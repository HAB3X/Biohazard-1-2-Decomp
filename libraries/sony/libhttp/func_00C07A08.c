// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > func_00C07A08.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp).
   sceHTTPIsAbsoluteURI: true when the address matches the absolute-address prefix.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C07A08.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

extern s32 sceHTTPLibStrcasesub(s32, s32);

extern char D_0071A338[];

/* Says whether a web address is a full one (starting with "http:") and not one relative to the current page.
   sceHTTPFindAbsoluteURI asks it. In: `uri`, the address text. Out: 1 when full; 0 when not, or when none was given.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00C07A08.c func_00C07A08
s32 sceHTTPIsAbsoluteURI(s32 uri) {
    if (uri == 0) {
        return 0;
    }
    /* D_0071A338 holds the text "http:": does the address start with it, in capitals or not? */
    return sceHTTPLibStrcasesub(uri, (s32)((void *)D_0071A338)) == 0;
}
