// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > libmc2 > func_002B56E0.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B56E0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_002BC7E8 signal_shared_libmc2_work_dispatch_semaphore_candidate
void Libc_Strcpy__as_strcpy(char *, char *) __asm__("strcpy");
typedef struct { int a; int op; int x8; volatile int xC; volatile int x10; int x14; int x18; char p[0x400]; char name[0x80]; char name2[0x80]; } RQ;
extern int D_00211F90;
extern RQ D_0025BA00;
extern int test_libmc2_handle_has_device_record(void);
extern void func_002BC7E8(void);
extern unsigned int strlen(const char *);
extern void Libc_Strcpy__as_strcpy(char *, char *);

/* Starts the job of listing the files in a folder of the memory card. The save screens use it to find the game's
   saves. It returns at once.
   In: `a`, the connection; `name`, the folder or a pattern; `c`, where the list goes; `d`, which entry to start at;
   `e`, the most entries; `f`, where to put how many were found. Out: 0 when started. 0x81018001, 0x81018002,
   0x81010010 as sceMc2GetInfoAsync. 0x8101005B when the name is 128 characters or more.
   Games: Both games; File 2 also has its own copy in run6_lib_mc2_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B56E0.c sceMc2GetDirAsync
int sceMc2GetDirAsync(int a, char *name, int c, int d, int e, int f) {
    /* Step 1. The checks. */
    if (D_00211F90 == 0) return 0x81018001;
    if (!test_libmc2_handle_has_device_record()) return 0x81018002;
    if (D_0025BA00.op) return 0x81010010;
    if (strlen(name) >= 0x80) return 0x8101005B;
    /* Step 2. Write the job down for the worker (job number 10) and wake the worker. */
    D_0025BA00.a = a;
    D_0025BA00.op = 10;
    Libc_Strcpy__as_strcpy(D_0025BA00.name, name);
    D_0025BA00.xC = c;
    D_0025BA00.x18 = f;
    D_0025BA00.x14 = e;
    D_0025BA00.x10 = d;
    func_002BC7E8();
    return 0;
}
