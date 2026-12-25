// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > not identified > func_002B67C0_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B67C0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define _get_dir_nest func_00182628 /* File 2's lists still call it by its place in memory */

/* Counts the "/" characters in a path, which says how many folders deep it is ("directory nesting"). The card library
   uses it to refuse folders more than one level down and to spot the top folder. In: `s`, the path. Out: the count.
   Name: from Syphon Filter's decomp.
   Games: File 2 only.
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
