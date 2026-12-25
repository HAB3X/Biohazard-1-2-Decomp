// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > files > func_00139FE8_f2.c */
/* CRI DVCI disc files: comparing two characters of a file name.
   From a matched decomp.me scratch (decomp.me/scratch/jAmuj).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
typedef char s8;
typedef signed int Sint32;
typedef char Char8;

Char8 dvci_conv_cmp(s8);

/* Says whether two characters of a file name count as the same (capitals and slash direction aside). Out: 0 when the
   same, -1 when not. dvci_stricmp calls it for each character.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME jAmuj.c dvci_charicmp
Sint32 dvci_charicmp(Char8 a, Char8 b) {
    /* dvci_conv_cmp makes small letters capitals and backslashes slashes. */
    if (dvci_conv_cmp(a) == dvci_conv_cmp(b)) {
        return 0;
    } else {
        return -1;
    }
}
