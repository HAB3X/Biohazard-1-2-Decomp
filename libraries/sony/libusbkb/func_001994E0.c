// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > func_001994E0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_001994E0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern void sceVu0TransposeMatrix(void *dst, void *src);
extern void sceVu0Normalize(void *dst, void *src);
extern void sceVu0ScaleVector(void *dst, void *src, float scale);


/* Builds the matrix that holds the directions of up to three lights, for working out how brightly each surface of a
   model is lit. The body is Sony's sceVu0NormalLightMatrix. In: `m`, the matrix to fill; `l0`, `l1`, `l2`, the
   directions the lights shine in.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/sceVu0NormalLightMatrix.c sceVu0NormalLightMatrix
void sceVu0NormalLightMatrix(void *m, void *l0, void *l1, void *l2) {
    float buf[4];
    /* Step 1. Turn each direction round so it points toward its light, and make it one unit long. */
    sceVu0ScaleVector(buf, l0, -1.0f);
    sceVu0Normalize(m, buf);
    sceVu0ScaleVector(buf, l1, -1.0f);
    sceVu0Normalize(((char *)m) + 0x10, buf);
    sceVu0ScaleVector(buf, l2, -1.0f);
    sceVu0Normalize(((char *)m) + 0x20, buf);
    /* Step 2. Fill the fourth row with the standard "no change" values. */
    {
        float fzero = 0.0f;
        *((float *)(((char *)m) + 0x38)) = fzero;
        *((float *)(((char *)m) + 0x3C)) = 1.0f;
        *((float *)(((char *)m) + 0x34)) = fzero;
        *((float *)(((char *)m) + 0x30)) = fzero;
    }
    /* Step 3. Swap rows and columns, the form the lighting sums need. */
    sceVu0TransposeMatrix(m, m);
}
