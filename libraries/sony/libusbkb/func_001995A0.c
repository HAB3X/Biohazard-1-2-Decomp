// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > libusbkb > func_001995A0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_001995A0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern void sceVu0CopyVector(void *, void *);

/* Builds the matrix that holds the colours of three lights and of the room's general light, one per row. The body is
   Sony's sceVu0LightColorMatrix. No C file calls it. In: `m`, the matrix to fill; `c0` to `c2`, the three light
   colours; `ambient`, the general colour (each a row of four numbers). Out: nothing; the answer is in `m`.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/sceVu0LightColorMatrix.c sceVu0LightColorMatrix
void sceVu0LightColorMatrix(float (*m)[4], void *c0, void *c1, void *c2, void *ambient) {
    /* One colour per row, rows 0 to 3. */
    sceVu0CopyVector(m[0], c0);
    sceVu0CopyVector(m[1], c1);
    sceVu0CopyVector(m[2], c2);
    sceVu0CopyVector(m[3], ambient);
}
