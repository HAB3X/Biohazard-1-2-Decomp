// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > func_001994E0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_001994E0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_00198EB8 sceVu0Normalize
#define func_00198EF8 sceVu0TransposeMatrix
#define func_00199060 sceVu0ScaleVector
#define func_001994E0 sceVu0NormalLightMatrix

extern void func_00198EF8(void *dst, void *src);
extern void func_00198EB8(void *dst, void *src);
extern void func_00199060(void *dst, void *src, float scale);


/* Builds the matrix that holds the directions of up to three lights, for working out how brightly each surface of a
   model is lit. The body is Sony's sceVu0NormalLightMatrix. In: `m`, the matrix to fill; `l0`, `l1`, `l2`, the
   directions the lights shine in.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/func_001994E0.c func_001994E0
void func_001994E0(void *m, void *l0, void *l1, void *l2) {
    float buf[4];
    /* Step 1. Turn each direction round so it points toward its light, and make it one unit long. */
    func_00199060(buf, l0, -1.0f);
    func_00198EB8(m, buf);
    func_00199060(buf, l1, -1.0f);
    func_00198EB8(((char *)m) + 0x10, buf);
    func_00199060(buf, l2, -1.0f);
    func_00198EB8(((char *)m) + 0x20, buf);
    /* Step 2. Fill the fourth row with the standard "no change" values. */
    {
        float fzero = 0.0f;
        *((float *)(((char *)m) + 0x38)) = fzero;
        *((float *)(((char *)m) + 0x3C)) = 1.0f;
        *((float *)(((char *)m) + 0x34)) = fzero;
        *((float *)(((char *)m) + 0x30)) = fzero;
    }
    /* Step 3. Swap rows and columns, the form the lighting sums need. */
    func_00198EF8(m, m);
}
