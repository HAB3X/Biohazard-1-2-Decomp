// cc: ee-gcc2.96 -O2 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/3LhVc): 3LhVc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

typedef int Sint32;

#ifndef MWPLY_DEFINED
#define MWPLY_DEFINED
#endif

// src: DECOMPME 3LhVc.c getPicRate
Sint32 getPicRate(Sint32 pic_rate_type)  {
    switch (pic_rate_type) {
    case 1:
        return 0x5DA8;
    case 2:
        return 0x5DC0;
    case 3:
        return 0x61A8;
    case 4:
        return 0x7512;
    case 5:
        return 0x7530;
    case 6:
        return 0xC350;
    case 7:
        return 0xEA24;
    case 8:
        return 0xEA60;
    default:
        return 0;
    }
}
