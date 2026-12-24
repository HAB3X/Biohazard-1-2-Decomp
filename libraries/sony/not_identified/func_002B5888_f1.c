// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B5888_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B5888.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef int s32; /* include/mcjob.h declares this function the same way; its common.h is too new for this compiler */
void Libc_Strcpy__as_strcpy(char *, const char *) __asm__("strcpy");
typedef struct { int a; int op; int x8; char *cur; int x10; int x14; char p[0x404]; char name[0x80]; char name2[0x80]; } RQ;
extern int D_00211F90;
extern RQ D_0025BA00;
extern int test_libmc2_handle_has_device_record(int);
extern void signal_shared_libmc2_work_dispatch_semaphore_candidate(void);
extern unsigned int strlen(const char *);

/* Starts the job of changing the folder that later card commands work in (job 12) and returns at once. In: `socket`,
   the card connection; `name`, the folder; `cur`, where its full path goes. Out: 0 when started; error codes as
   func_002B5270.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B5888.c func_002B5888
s32 sceMc2ChdirAsync(s32 socket, const char *name, char *cur) {
    /* The checks; then write the job down and wake the worker. */
    if (D_00211F90 == 0) return 0x81018001;
    if (!test_libmc2_handle_has_device_record(socket)) return 0x81018002;
    if (D_0025BA00.op) return 0x81010010;
    if (strlen(name) >= 0x80) return 0x8101005B;
    D_0025BA00.a = socket;
    D_0025BA00.op = 0xC;
    Libc_Strcpy__as_strcpy(D_0025BA00.name, name);
    D_0025BA00.cur = cur;
    signal_shared_libmc2_work_dispatch_semaphore_candidate();
    return 0;
}
