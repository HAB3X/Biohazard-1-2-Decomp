// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB3590.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB3590 ERR_peek_error
#define func_00BB35C0 err_get_error_values

extern unsigned long func_00BB35C0(int consume, char **file, int *line, char **data, int *flags);

// src: PES6 src/overlays/https/func_00BB3590.c func_00BB3590
unsigned long func_00BB3590(void) { return func_00BB35C0(0, 0, 0, 0, 0); }
