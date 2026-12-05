// cc: ee-gcc2.96 -O2 -G0
/* From a matched decomp.me scratch (decomp.me/scratch/XLklB): XLklB.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

typedef signed long    s64;

typedef long int Sint64;

extern s64 utytmr_unit;

// src: DECOMPME XLklB.c UTY_TmrToUsec
Sint64 UTY_TmrToUsec(Sint64 tmr)  {
    return (tmr * 1000000) / utytmr_unit;
}
