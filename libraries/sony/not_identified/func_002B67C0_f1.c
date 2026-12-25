// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B67C0_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B67C0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

/* Counts the "/" characters in a path, which says how many folders deep it is ("directory nesting"). The card library
   uses it to refuse folders more than one level down and to spot the top folder. In: `s`, the path. Out: the count.
   Name: from Syphon Filter's decomp.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B67C0.c _get_dir_nest
int _get_dir_nest(char *s) {
    int n = 0;
    while (*s) {
        if (*s == '/') n++;
        s++;
    }
    return n;
}
