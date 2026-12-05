// cc: ee-gcc2.96 -O2 -G0 -g3
/* From a matched decomp.me scratch (decomp.me/scratch/IeX9K): IeX9K.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

typedef int Sint32;

typedef double Float64;

Float64 floor(Float64);

// src: DECOMPME IeX9K.c UTY_MulDivRound
Sint32 UTY_MulDivRound(Sint32 value, Sint32 factor, Sint32 divident)  {
    Float64 result;
    
    if (divident == 0) {
        return ((value ^ factor) >= 0) ? 0x7FFFFFFF : 0x80000000;
    }

    result =  (((Float64)value * (Float64)factor) / divident) + 0.5;
    result = floor(result);
    return result;
}
