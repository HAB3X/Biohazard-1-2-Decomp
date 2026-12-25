// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BB898_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/test_libmc2_handle_has_device_record.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { int a; int pad[6]; } EB898;
extern EB898 D_0026DDC8[];

/* Says whether one of the memory card library's two connection records is in use. In: `i`, 0 or 1. Out: 1 when in use;
   0 when free or the number is out of range.
   Every sceMc2...Async starter (sceMc2FormatAsync, sceMc2GetInfoAsync, sceMc2SearchFileAsync and the rest) calls
   it first, to refuse an unknown connection.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/test_libmc2_handle_has_device_record.c test_libmc2_handle_has_device_record
int test_libmc2_handle_has_device_record(unsigned int i) {
    if (i >= 2)
        return 0;
    return D_0026DDC8[i].a != 0;
}
