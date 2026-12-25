// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > libmc2 > func_002B51E0.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B51E0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
typedef struct { int a; volatile int op; int x8; volatile int xC; } R2B51E0;
extern int D_00211F90;
extern R2B51E0 D_0025BA00;
extern int test_libmc2_handle_has_device_record(void);
extern void mc2_WakeWorker(void);

/* Starts the job of asking a memory card about itself: whether one is in, its kind, whether it is formatted and how
   much room is free. The save screens show this. It returns at once; sceMc2CheckAsync says when the answer is in.
   In: `a`, the connection; `c`, where to put the answer. Out: 0 when the job was started. 0x81018001 library not
   started. 0x81018002 no such connection. 0x81010010 another job is running.
   Name: Sony's, from Viewtiful Joe's symbol list. The game's mc_check_card calls it.
   Games: Both games; File 2 also has its own copy in run6_lib_mc2_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B51E0.c sceMc2GetInfoAsync
int sceMc2GetInfoAsync(int a, int c) {
    /* Step 1. The three checks. */
    if (D_00211F90 == 0) return 0x81018001;
    if (!test_libmc2_handle_has_device_record()) return 0x81018002;
    if (D_0025BA00.op) return 0x81010010;
    /* Step 2. Write the job down for the worker (job number 2) and wake the worker. */
    D_0025BA00.xC = c;
    D_0025BA00.op = 2;
    D_0025BA00.a = a;
    mc2_WakeWorker();
    return 0;
}
