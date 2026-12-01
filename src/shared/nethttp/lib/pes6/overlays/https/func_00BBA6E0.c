// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA6E0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BBA6E0 EVP_PKEY_type


// src: PES6 src/overlays/https/func_00BBA6E0.c func_00BBA6E0
int func_00BBA6E0(int type) {
    switch (type) {
    case 6:

    case 19:
        return 6;

    case 116:

    case 67:

    case 66:

    case 113:

    case 70:
        return 116;

    case 28:
        return 28;

    default:
        return 0;
    }
}
