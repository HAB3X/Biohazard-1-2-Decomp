// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B63F0_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B63F0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

/* Checks that a file name uses only characters a memory card allows ("is the file name correct"): no "?", no "*", and
   nothing below 0x20 (the "control characters": invisible codes such as a line break). The test reads each letter as
   a signed number, so every byte of 0x80 or more (a Japanese letter, for example) counts as below 0x20 and is refused
   too. Out: 1 when fine, 0 when not.
   Called by _sceMcFatRename, func_00183D48.
   Name: from Syphon Filter's decomp.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B63F0.c isCorrFname
int isCorrFname(char* s) {
    for (; *s != 0; s++) {
        if (*s == '?' || *s == '*' || *s < 0x20) return 0;
    }
    return 1;
}
