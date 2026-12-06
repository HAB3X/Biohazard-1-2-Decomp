// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/qYgNt): qYgNt.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define dvci_charicmp compare_filename_bytes_after_case_and_slash_folding_candidate
#define dvci_stricmp compare_equal_length_filenames_with_ASCII_case_and_slash_equivalence_candidate

typedef char s8;

typedef signed int Sint32;

typedef char Char8;

extern ;

Sint32 dvci_charicmp(s8, s8);

// src: DECOMPME qYgNt.c dvci_stricmp
Sint32 dvci_stricmp(const Char8* a, const Char8* b)  {
    Sint32 len_a = strlen(a);
    Sint32 i;

    if (len_a != strlen(b)) {
        return -1;
    }

    for (i = 0; i < len_a; i++) {
        if (dvci_charicmp(a[i], b[i]) != 0) {
            return -1;
        }
    }

    return 0;
}
