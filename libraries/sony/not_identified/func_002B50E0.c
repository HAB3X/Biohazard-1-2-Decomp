// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > not identified > func_002B50E0.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B50E0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_002B50E0 sceMc2FormatAsync
#define func_002BC7E8 signal_shared_libmc2_work_dispatch_semaphore_candidate
typedef struct { int a; int op; int x8; int xC; } R2B50E0;
extern int D_00211F90;
extern R2B50E0 D_0025BA00;
extern int test_libmc2_handle_has_device_record(void);
extern void func_002BC7E8(void);

/* Starts the job of formatting a memory card (job 3) and returns at once. It belongs with libmc2's job starters (see
   libraries/sony/libmc2). In: `a`, the card connection. Out: 0 when started. 0x81018001 library not started.
   0x81018002 no such connection. 0x81010010 another job is running.
   Starts memory card job 3 on a card connection and returns at once. It belongs with libmc2's "...Async" functions
   (see libraries/sony/libmc2); likely: formatting the card. Out: 0 when started, or an error code (library not
   started, no such connection, another job running).
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B50E0.c func_002B50E0
int func_002B50E0(int a) {
    /* The three checks; then write the job down and wake the worker. */
    if (D_00211F90 == 0) return 0x81018001;
    if (!test_libmc2_handle_has_device_record()) return 0x81018002;
    if (D_0025BA00.op) return 0x81010010;
    D_0025BA00.a = a;
    D_0025BA00.op = 3;
    func_002BC7E8();
    return 0;
}
