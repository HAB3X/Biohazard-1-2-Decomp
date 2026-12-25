// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BC1228.c */
/* netdnas: makes an empty time record. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared donor headers' names for what this file uses; a comment gives the likely name */
#define func_00BC0358 func_006F0310

#include "http/time_callbacks.h"

extern char *func_006F09F0(s32 size);    /* R_malloc */
extern void func_006F0A40(void *memory); /* R_free */

/* Makes an empty time record (the library's store for one date and time) and sets it up. Out: the record, or 0 when
   memory runs out or the set-up fails (the memory is then given back). Probably SSL-C's R_time_new (SSL-C is RSA's
   secure-connection library): its instructions are the same as the routine of that name in NETHTTP.BIN, the game's
   secure web program. It keeps its address name because the game's symbol list already gives that name to the
   NETHTTP.BIN copy.
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC1228.c func_00BC1228
HttpsTime *func_006F11E0(void) {
    HttpsTime *storage = (HttpsTime *)func_006F09F0(sizeof(HttpsTime));
    HttpsTime *result = 0;

    if (storage) {
        result = func_006F0310(storage);
        if (!result) {
            func_006F0A40(storage);
        }
    }
    return result;
}
