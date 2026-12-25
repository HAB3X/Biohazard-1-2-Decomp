// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > files > func_0013A040_f2.c */
/* CRI DVCI disc files: comparing two file names.
   From a matched decomp.me scratch (decomp.me/scratch/qYgNt).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
typedef char s8;
typedef signed int Sint32;
typedef char Char8;

Sint32 dvci_charicmp(s8, s8);

/* Says whether two file names count as the same (capitals and slash direction aside). Out: 0 when the same, -1 when
   not. get_fp_from_fname calls it to find a file in the table of disc files.
   Name: from Digimon World 4's decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME qYgNt.c dvci_stricmp
Sint32 dvci_stricmp(const Char8* a, const Char8* b) {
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
