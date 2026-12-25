// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > not identified > func_002B5160.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B5160.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
typedef struct { int a; int op; int x8; int xC; } R2B5160;
extern int D_00211F90;            /* 1 once the card library is started (sceMc2Init) */
extern R2B5160 D_0025BA00;  /* the one job record the card worker reads */
extern int test_libmc2_handle_has_device_record(void);
extern void mc2_WakeWorker(void);

/* Starts wiping a memory card's formatting (job 4) and returns at once; the card worker (basic_thread) does the work.
   In: `a`, the card connection. Out: 0 when started; 0x81018001 the card library is not started; 0x81018002 no such
   connection; 0x81010010 another card job is still running. Name: from Syphon Filter's decomp. The game's memory card
   code (src/engine/memory_cards/card_jobs.c) calls it.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/sceMc2UnformatAsync.c sceMc2UnformatAsync
int sceMc2UnformatAsync(int a) {
    /* Refuse if the library is not started, the connection is unknown or the worker is busy. */
    if (D_00211F90 == 0) return 0x81018001;
    if (!test_libmc2_handle_has_device_record()) return 0x81018002;
    if (D_0025BA00.op) return 0x81010010;
    /* Write the job into the shared job record, then wake the worker. */
    D_0025BA00.a = a;
    D_0025BA00.op = 4;
    mc2_WakeWorker();
    return 0;
}
