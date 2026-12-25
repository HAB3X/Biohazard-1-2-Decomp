// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BB970_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/store_libmc2_device_geometry.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { unsigned char b[16]; } K2BB970;
typedef struct { K2BB970 k; unsigned char pad[12]; } E2BB970;
extern E2BB970 D_0026DDD0[];

/* Stores a card's measurements (page size, pages in an erase-block, page count) in its connection record. In: `i`, the
   connection; `k`, the measurements. Out: 1.
   Called by _reset_problem_patch, when the card library reads a memory card's header.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/store_libmc2_device_geometry.c store_libmc2_device_geometry
int store_libmc2_device_geometry(int i, K2BB970* k) {
    D_0026DDD0[i].k = *k;
    return 1;
}
