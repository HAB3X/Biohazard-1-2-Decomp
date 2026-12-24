// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BB788_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/find_free_libmc2_device_record.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { int used; char pad[0x18]; } SBB788;
extern SBB788 D_0026DDC8[];

/* Finds a free one of the memory card library's two connection records. Out: 0 or 1, or -1 when both are in use.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/find_free_libmc2_device_record.c find_free_libmc2_device_record
int find_free_libmc2_device_record(void) {
    int i;
    for (i = 0; i < 2; i++)
        if (D_0026DDC8[i].used == 0) return i;
    return -1;
}
