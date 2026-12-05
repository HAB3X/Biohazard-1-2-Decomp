// cc: ee-gcc2.96 -O2 -G0
/* From a matched decomp.me scratch (decomp.me/scratch/NR0ku): NR0ku.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define SUD_AnalyTypeDivField func_0017E268

typedef int Sint32;

typedef Sint32 Bool;

extern char f2_D_00229DB0[];

// src: DECOMPME NR0ku.c SUD_AnalyTypeDivField
Bool SUD_AnalyTypeDivField(void* usr_data, Sint32 usr_data_size)  {
    if (!usr_data || (usr_data_size < 0)) {
        return 0;
    }
    return strncmp(usr_data + 0x12, f2_D_00229DB0 /* "D" */, 1) == 0;
}
