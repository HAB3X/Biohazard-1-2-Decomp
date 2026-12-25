// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > xrealloc.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp): xrealloc, through the hook the user set, or the C library's realloc.
   From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission):
      src/lib/libinsck/libinsck_357D40.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern void *(*sceHTTPLibReallocFunction)(void *, unsigned int);
void *realloc(void *, unsigned int);

/* Resizes a block of the web library's memory: through the game's function when one was set, otherwise through the C
   library (newlib: the standard functions every C program has). In: `p`, the block; `size`, in bytes. Out: the block,
   which may have moved, or 0. The web library calls it to grow its texts and lists (readline, read_response, getline).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
/* The src line names Syphon Filter's my_malloc, a function of the same shape the C was taken from. */
// src: SYPHON src/lib/libinsck/libinsck_357D40.c my_malloc
void *xrealloc(void *p, unsigned int size) {
    if (sceHTTPLibReallocFunction != 0) {
        return sceHTTPLibReallocFunction(p, size);
    }
    return realloc(p, size);
}
