// cc: ee-gcc2.96 -O2
/* From a matched decomp.me scratch (decomp.me/scratch/aSe2o): aSe2o.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define UTY_AddTsum func_0017E728

typedef int Sint32;

typedef long int Sint64;

typedef struct {
    Sint64 current;
    Sint64 max;
    Sint64 min;
    Sint32 count;
} SftmrTsum;

// src: DECOMPME aSe2o.c UTY_AddTsum
void UTY_AddTsum(SftmrTsum* tsum, Sint64 delta)  {
    tsum->current += delta;
    tsum->max = (delta < tsum->max) ? delta : tsum->max;
    tsum->min = (delta > tsum->min) ? delta : tsum->min;
    tsum->count++;
}
