// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/jAmuj): jAmuj.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define conv_cmp_003DC578 dvci_conv_cmp
#define dvci_charicmp compare_filename_bytes_after_case_and_slash_folding_candidate

typedef char s8;

typedef signed int Sint32;

typedef char Char8;

extern ;

Char8 conv_cmp_003DC578(s8);

// src: DECOMPME jAmuj.c dvci_charicmp
Sint32 dvci_charicmp(Char8 a, Char8 b)  {
    if (conv_cmp_003DC578(a) == conv_cmp_003DC578(b)) {
        return 0;
    } else {
        return -1;
    }
}
