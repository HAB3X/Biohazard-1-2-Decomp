// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > libusbkb > func_001995A0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_001995A0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "http/m2c.h"

extern void sceVu0CopyVector(void *, void *);

/* Builds the matrix that holds the colours of three lights and of the room's general light, one per row. The body is
   Sony's sceVu0LightColorMatrix. In: the matrix to fill, the three light colours, and the general colour.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/sceVu0LightColorMatrix.c sceVu0LightColorMatrix
void sceVu0LightColorMatrix(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4) {
    sceVu0CopyVector(arg0, arg1);
    sceVu0CopyVector(arg0 + 0x10, arg2);
    sceVu0CopyVector(arg0 + 0x20, arg3);
    sceVu0CopyVector(arg0 + 0x30, arg4);
}
