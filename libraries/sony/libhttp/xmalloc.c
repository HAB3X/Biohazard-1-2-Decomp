// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > xmalloc.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp): xmalloc, through the hook the user set, or the C library's malloc.
   From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission):
      src/lib/libinsck/libinsck_357D40.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern void *(*sceHTTPLibMallocFunction)(unsigned int);
void *malloc(unsigned int);

/* Gets memory for the web library: from the game's function when one was set, otherwise from the C library (newlib:
   the standard functions every C program has). In: `size`, in bytes. Out: the memory, or 0. Most of the web library
   gets its memory through here.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
/* The src line names Syphon Filter's my_malloc, a function of the same shape the C was taken from. */
// src: SYPHON src/lib/libinsck/libinsck_357D40.c my_malloc
void *xmalloc(unsigned int size) {
    if (sceHTTPLibMallocFunction != 0) {
        return sceHTTPLibMallocFunction(size);
    }
    return malloc(size);
}
