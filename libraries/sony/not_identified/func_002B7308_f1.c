// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B7308_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B7308.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md. */
typedef struct { char pad[0x28]; unsigned short f28; short p; unsigned short f2C; short p2; int f30; } A;
typedef struct { int a, b, c, d; } M;
extern int store_libmc2_device_geometry(int, M *);

/* Passes the card's measurements from its header (the card's first record, read when it is plugged in) to the part
   of the library that reads and writes the card's pages (its smallest pieces): the page size, how many pages are
   wiped at once (an "erase block"), and the page count, worked out from the card's size in kilobytes: times 1,024
   gives the size in bytes, divided by the page size. The fourth value is always 1; what it
   stands for is not known yet. Sony's name for it ("reset problem patch") suggests it was added to fix a problem
   at card start-up; the code only passes these numbers on. In: `x`, the card; `a`, the header. Out: that part's
   answer.
   Called by _sceMcFatGetInfo.
   Name: from Syphon Filter's decomp. */
// src: SYPHON src/lib/func_002B7308.c _reset_problem_patch
int _reset_problem_patch(int x, A *a) {
    M m;
    m.a = a->f28;
    m.b = a->f2C;
    m.c = (a->f30 << 10) / a->f28;
    m.d = 1;
    return store_libmc2_device_geometry(x, &m);
}
