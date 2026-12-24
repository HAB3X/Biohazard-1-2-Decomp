// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > not identified > func_002B5570.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B5570.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
int Libc_Strcpy__as_strcpy(char *, char *) __asm__("strcpy");
typedef struct { int a; int op; int x8; int xC; int x10; int x14; char p[0x404]; char name[0x80]; char name2[0x80]; } RQ;
extern int D_00211F90;
extern RQ D_0025BA00;
extern int test_libmc2_handle_has_device_record(void);
extern int signal_shared_libmc2_work_dispatch_semaphore_candidate(void);
extern unsigned int strlen(const char *);
extern int Libc_Strcpy__as_strcpy(char *, char *);


/* Starts the job of creating an empty file on a memory card (job 7) and returns at once. In: `a`, the card connection;
   `name`, the file. Out: 0 when started; error codes as func_002B5270.
   Starts memory card job 7, which takes a file name and a fixed mode value, and returns at once; likely: creating a
   file. Out: 0 when started, or an error code.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/sceMc2CreateFileAsync.c sceMc2CreateFileAsync
int sceMc2CreateFileAsync(int a, char *name) {
    int k = 0x8417;
    /* The checks; then write the job down, with the mode bits of an ordinary file, and wake the worker. */
    if (D_00211F90 == 0) return 0x81018001;
    if (!test_libmc2_handle_has_device_record()) return 0x81018002;
    if (D_0025BA00.op) return 0x81010010;
    if (strlen(name) >= 0x80) return 0x8101005B;
    D_0025BA00.a = a;
    D_0025BA00.op = 7;
    Libc_Strcpy__as_strcpy(D_0025BA00.name, name);
    D_0025BA00.xC = k;
    signal_shared_libmc2_work_dispatch_semaphore_candidate();
    return 0;
}
