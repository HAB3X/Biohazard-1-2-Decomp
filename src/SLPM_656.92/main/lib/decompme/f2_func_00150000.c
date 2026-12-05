// cc: ee-gcc2.96 -O2 -g2 -G0
/* From a matched decomp.me scratch (decomp.me/scratch/UxkfP): UxkfP.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define D_40045AD4 m2vapi_SetCond
#define iStart f2_func_00150000
#define NULL 0

extern void (*D_40045AD4)();

// src: DECOMPME UxkfP.c iStart
void iStart(void)  {
    if (D_40045AD4 != NULL)
        D_40045AD4();
}
