// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B67C0_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B67C0.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md. */

/* Counts the "/" characters in a path, which says how many folders deep it is ("directory nesting"). The card library
   uses it to refuse folders more than one level down and to spot the top folder. In: `s`, the path. Out: the count.
   Name: from Syphon Filter's decomp. */
// src: SYPHON src/lib/func_002B67C0.c _get_dir_nest
int _get_dir_nest(char *s) {
    int n = 0;
    while (*s) {
        if (*s == '/') n++;
        s++;
    }
    return n;
}
