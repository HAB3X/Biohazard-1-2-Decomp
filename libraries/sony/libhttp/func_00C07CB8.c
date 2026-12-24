// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > func_00C07CB8.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp).
   sceHTTPFreeHeaderList: frees a list of headers.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C07CB8.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00C07CB8 sceHTTPFreeHeaderList
#define func_00C0B7D0 xfree
#include "http/client_state.h"

/* Frees a whole list of web headers, each with its name and value. In: `header`, the first one. Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00C07CB8.c func_00C07CB8
s32 sceHTTPFreeHeaderList(HttpHeader *header) {
    HttpHeader *next;
    while (header) {
        next = header->next;
        if (header->name) {
            xfree(header->name);
        }
        if (header->value) {
            xfree(header->value);
        }
        xfree(header);
        header = next;
    }
    return 0;
}
