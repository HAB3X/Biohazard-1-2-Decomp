// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > not identified > func_002B5160.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B5160.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_002B5160 sceMc2UnformatAsync
#define func_002BC7E8 signal_shared_libmc2_work_dispatch_semaphore_candidate
typedef struct { int a; int op; int x8; int xC; } R2B5160;
extern int D_00211F90;
extern R2B5160 D_0025BA00;
extern int test_libmc2_handle_has_device_record(void);
extern void func_002BC7E8(void);

/* Starts the job of wiping a memory card's formatting (job 4) and returns at once. In: `a`, the card connection. Out:
   0 when started; error codes as func_002B50E0.
   Starts memory card job 4 on a card connection and returns at once; likely: wiping the card's formatting. Out: 0
   when started, or an error code.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B5160.c func_002B5160
int func_002B5160(int a) {
    /* The three checks; then write the job down and wake the worker. */
    if (D_00211F90 == 0) return 0x81018001;
    if (!test_libmc2_handle_has_device_record()) return 0x81018002;
    if (D_0025BA00.op) return 0x81010010;
    D_0025BA00.a = a;
    D_0025BA00.op = 4;
    func_002BC7E8();
    return 0;
}
