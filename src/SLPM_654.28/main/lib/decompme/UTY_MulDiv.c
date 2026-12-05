// cc: ee-gcc2.96 -O2 -g3
/* From a matched decomp.me scratch (decomp.me/scratch/Cuit8): Cuit8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

typedef int Sint32;

typedef long int Sint64;

// src: DECOMPME Cuit8.c UTY_MulDiv
Sint32 UTY_MulDiv(Sint32 value, Sint32 factor, Sint32 divident)  {
    if (divident == 0) {
        return ((value ^ factor) < 0) ? 0x80000000 : 0x7FFFFFFF;
    }
    return ((Sint64)value * (Sint64)factor) / (Sint64)divident;
}
