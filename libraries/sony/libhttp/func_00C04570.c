// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > func_00C04570.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp).
   search: the first header in a list with this name, ignoring case.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C04570.c.
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */

#include "http/types_5.h"
#include "http/client_state.h"

extern s32 sceHTTPLibStrcasecmp(const char *left, const char *right);

/* Finds a header by name in a list of web headers (the "Name: value" lines sent with every web request and reply),
   ignoring capitals. In: `header`, the list; `name`, the name wanted. Out: the header, or 0 when it is not there.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00C04570.c func_00C04570
HttpHeader *search(HttpHeader *header, const char *name) {
    while (header && sceHTTPLibStrcasecmp(header->name, name) != 0) {
        header = header->next;
    }
    return header;
}
