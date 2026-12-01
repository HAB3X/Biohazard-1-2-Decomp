// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD09A0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BD09A0 ssl_mt_error


// src: PES6 src/overlays/https/func_00BD09A0.c func_00BD09A0
int func_00BD09A0(int n) {
    int ret;
    switch (n) {
    case 0x0001:
        ret = 203;
        break;

    case 0x0002:
        ret = 202;
        break;

    case 0x0004:
        ret = 201;
        break;

    case 0x0006:
        ret = 204;
        break;

    default:
        ret = 253;
        break;
    }

    return ret;
}
