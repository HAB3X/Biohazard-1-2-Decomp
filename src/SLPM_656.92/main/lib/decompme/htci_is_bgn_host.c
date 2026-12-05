// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/NDaCW): NDaCW.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

typedef unsigned int size_t;

typedef signed int Sint32;

typedef char Char8;

void *memset(void *s, int c, size_t n);

extern ;

extern char D_0021EDC8[];

// src: DECOMPME NDaCW.c htci_is_bgn_host
Sint32 htci_is_bgn_host(const Char8* str)  {
    Char8 copy[6];

    memset(copy, 0, 6);
    memcpy(copy, str, 4);
    copy[5] = '\0';
    return strcmp(copy, D_0021EDC8 /* "host" */) == 0;
}
