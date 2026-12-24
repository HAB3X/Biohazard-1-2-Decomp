// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B5330_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/queue_libmc2_opcode_0x64.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#define func_002BC7E8 signal_shared_libmc2_work_dispatch_semaphore_candidate
typedef struct { int a; int op; int x8; int xC; } R2B5330;
extern int D_00211F90;
extern R2B5330 D_0025BA00;
extern int test_libmc2_handle_has_device_record(int);
extern void func_002BC7E8(void);

/* Starts memory card job 100 and returns at once. The worker does nothing for that number, so this only wakes it and
   lets it report "done". In: `a`, the card connection. Out: 0 when started; error codes as func_002B50E0.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/queue_libmc2_opcode_0x64.c queue_libmc2_opcode_0x64
int queue_libmc2_opcode_0x64(int a) {
    if (D_00211F90 == 0) return 0x81018001;
    if (!test_libmc2_handle_has_device_record(a)) return 0x81018002;
    if (D_0025BA00.op) return 0x81010010;
    D_0025BA00.a = a;
    D_0025BA00.op = 0x64;
    func_002BC7E8();
    return 0;
}
