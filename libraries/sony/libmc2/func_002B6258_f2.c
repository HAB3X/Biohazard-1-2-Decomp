// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002B6258_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6258.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define sceMc2Chmod func_001820E8
#define sceMc2Sync2 func_00181D30
extern void sceMc2Sync2(int a, int b, int* result);
extern int sceMc2ChmodAsync(int a, int b, unsigned short c, int d);

/* Changes a file's mode (its on-off settings, such as "may not be copied") on the memory card and waits until it is
   done. Out: 0, or an error code. No code in File 2 calls it; it comes with the library.
   Name: from Syphon Filter's decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
int sceMc2Chmod(int a, int b, int c, int d) {
    /* Start the job; if it started, wait for its result. */
    int r = sceMc2ChmodAsync(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}
