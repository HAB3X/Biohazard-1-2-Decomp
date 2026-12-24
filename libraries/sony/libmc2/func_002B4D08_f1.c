// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002B4D08_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B4D08.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   Games: File 1 only. Versions: Japanese. */
#define D_004E9B70 _gp
#include "sdk/libdbc/ee_kernel_types.h"

typedef struct { int status; void* func; void* stack; int stack_size; void* gp_reg; int initial_priority; int current_priority; unsigned int attr; unsigned int option; int pad[15]; } TP2B4D08;
typedef struct { int x0; int x4; int x8; } T2B4D08;
extern int D_00211F90;
extern int D_0025BA04;
extern T2B4D08 Mc2ThreadInfo;
extern char D_0025BF40[];
extern char D_004E9B70[];
extern void basic_thread(void);
extern int sceMc2End(void);
extern void _sceMcCoreInit(void);
extern void _sceMcpInit(void);
extern void _sceMcFatInit(void);
extern int CreateThread(TP2B4D08* p);
extern int StartThread(int th, void* arg);

/* Starts the memory card library: two semaphores, the worker thread and the three inner layers. mode must be 0.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B4D08.c sceMc2Init
int sceMc2Init(int mode) {
    TP2B4D08 tp;
    SemaParam sp;

    if (D_00211F90 == 1) return 0;
    if (mode != 0) return 0x81010016;
    D_00211F90 = 1;
    Mc2ThreadInfo.x0 = -1;
    Mc2ThreadInfo.x4 = -1;
    Mc2ThreadInfo.x8 = -1;
    sp.initCount = 0;
    sp.maxCount = 1;
    Mc2ThreadInfo.x4 = CreateSema(&sp);
    if (Mc2ThreadInfo.x4 < 0) return 0x81018003;
    sp.initCount = 0;
    sp.maxCount = 1;
    Mc2ThreadInfo.x8 = CreateSema(&sp);
    if (Mc2ThreadInfo.x8 < 0) {
        sceMc2End();
        return 0x81018003;
    }
    D_0025BA04 = 0;
    tp.func = basic_thread;
    tp.stack = D_0025BF40;
    tp.stack_size = 0xC000;
    tp.gp_reg = D_004E9B70;
    tp.initial_priority = 1;
    Mc2ThreadInfo.x0 = CreateThread(&tp);
    if (Mc2ThreadInfo.x0 < 0) {
        sceMc2End();
        return 0x81018004;
    }
    _sceMcCoreInit();
    _sceMcpInit();
    _sceMcFatInit();
    StartThread(Mc2ThreadInfo.x0, 0);
    return 0;
}
