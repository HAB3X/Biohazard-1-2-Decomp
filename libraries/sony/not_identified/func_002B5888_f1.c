// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B5888_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B5888.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#include "mcjob.h"
void Libc_Strcpy__as_strcpy(char *, const char *) __asm__("strcpy");
typedef struct { int a; int op; int x8; char *cur; int x10; int x14; char p[0x404]; char name[0x80]; char name2[0x80]; } RQ;
extern int D_00211F90;            /* 1 once the card library is started (sceMc2Init) */
extern RQ D_0025BA00;  /* the one job record the card worker reads */
extern int test_libmc2_handle_has_device_record(int);
extern void mc2_WakeWorker(void);
extern unsigned int strlen(const char *);

/* Starts changing the folder that later card jobs work in (job 12) and returns at once; the card worker (basic_thread)
   does the work. In: `socket`, the card connection; `name`, the folder; `cur`, where its full path goes. Out: 0 when
   started; 0x81018001 the card library is not started; 0x81018002 no such connection; 0x81010010 another card job is
   still running; 0x8101005B a name of 128 characters or more. Name: Sony's, from Viewtiful Joe's symbol list. Only the
   card library's own code calls it.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B5888.c sceMc2ChdirAsync
s32 sceMc2ChdirAsync(s32 socket, const char *name, char *cur) {
    /* Refuse if the library is not started, the connection is unknown, the worker is busy or a name is too long. */
    if (D_00211F90 == 0) return 0x81018001;
    if (!test_libmc2_handle_has_device_record(socket)) return 0x81018002;
    if (D_0025BA00.op) return 0x81010010;
    if (strlen(name) >= 0x80) return 0x8101005B;
    /* Write the job into the shared job record, then wake the worker. */
    D_0025BA00.a = socket;
    D_0025BA00.op = 0xC;
    Libc_Strcpy__as_strcpy(D_0025BA00.name, name);
    D_0025BA00.cur = cur;
    mc2_WakeWorker();
    return 0;
}
