// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifGetResult.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027C548.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#define D_005040C0 buf
typedef struct { unsigned char b[0x310]; } BlkC548;
extern BlkC548 D_005040C0;


/* Copies out the answer to the last request made of the network settings driver. In: `dst`, where to put it. Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/func_0027C548.c sceNetcnfifGetResult
int sceNetcnfifGetResult(BlkC548 *dst) {
    *dst = D_005040C0;
    return 0;
}
