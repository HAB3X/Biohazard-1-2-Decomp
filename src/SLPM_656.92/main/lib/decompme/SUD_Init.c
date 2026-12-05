// cc: ee-gcc2.96 -O2 -G0
/* From a matched decomp.me scratch (decomp.me/scratch/6vhCt): 6vhCt.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define sud_dummy sud_version_ptr

typedef int Sint32;

typedef char Char8;

extern Char8* volatile sud_dummy;

extern Sint32 sud_init_cnt;

Char8* sud_GetVersionStr();

// src: DECOMPME 6vhCt.c SUD_Init
void SUD_Init(void)  {
    if (sud_init_cnt <= 0) {
        sud_dummy = sud_GetVersionStr();
        sud_init_cnt++;
    }
}
