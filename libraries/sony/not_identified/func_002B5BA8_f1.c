// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B5BA8_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B5BA8.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#define Libc_Strcpy func_0010AD00
#define SignalSema func_00114380
#define _sceMcCoreReadPage2 func_00187C88
#define _sceMcCoreWritePage func_00187E98
#define _sceMcFatChDir func_00185CD0
#define _sceMcFatGetDir func_00185DE0
#define _sceMcFatGetInfo func_00182F20
#define _sceMcFatReadFile func_00185290
#define _sceMcFatRename func_00186350
#define _sceMcFatSearchFile func_001840A0
#define _sceMcFatUnFormat func_00183C30

typedef struct { short v[4]; } B8;

typedef struct { B8 a; B8 b; int x10; short x14; char pad16[2]; char name[0x20]; } Ent;

typedef struct { unsigned short x0; int x4; B8 a; char pad10[8]; B8 b; char pad20[0x20]; char name[0x1C0]; } Info;

typedef struct { int a; int op; int x8; int xC; int x10; int x14; int x18; char p[0x400]; char name[0x80]; char name2[0x80]; } RQ;

typedef struct { int x0; int x4; int x8; } TH;

extern RQ D_0025BA00;

extern TH Mc2ThreadInfo;

extern int SignalSema(int);

extern int mc2_WaitForJob(void); /* returns WaitSema's result (it tail-calls WaitSema) */

extern int _sceMcFatGetInfo(int, int);

extern int _sceMcFatReadFile(int, char *, int, int, int);

extern int _sceMcFatWriteFile(int, char *, int, int, int);

extern int _sceMcFatFormat(int);

extern int _sceMcFatCreateFile(int, char *, int);

extern int func_00185AD0(int, char *);

extern int _sceMcFatChDir(int, char *, int);

extern int _sceMcFatGetDir(int, char *, int, int, int, int);

extern int func_00186288(int, char *, unsigned short);

extern int _sceMcFatRename(int, char *, char *);

extern int _sceMcFatUnFormat(int);

extern int _sceMcFatSearchFile(int, char *, Info *, int, int);

extern int func_00186510(int, char *);

extern int _sceMcCoreReadPage2(int, int, int, int, int);

extern int _sceMcCoreWritePage(int, int, int, int);

extern void Libc_Strcpy(char *, char *);

/* The memory card worker: a separate thread (a job the processor runs beside the game) that does the slow card work.
   It sleeps until the game asks for a card job, does it, stores the result and sleeps again. That is why the game can
   keep drawing its "Saving..." screen during a save or load. It never returns.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Started by sceMc2Init when the card library starts; every save, load and card check passes through it.
   The jobs: the asker writes a job record (D_0025BA00: card connection `a`, job number `op`, result `x8`, the job's
   values `xC` to `x18`, and up to two names), then wakes this worker. Job numbers below are the record's `op`.
   match: (for programmers) the compiler breaks a tie between two registers by a number worked out from a symbol's
   name, so the name of the worker's data (Mc2ThreadInfo) decides the match. The original name is not known; any name
   whose number lands above 68 of 121 rebuilds the game's code (Mc2ThreadInfo: 105; the old D_0025BF20: 32, which swaps
   two registers). Re-check the match after any rename here.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B5BA8.c basic_thread
void basic_thread(void)  {
    Info info;
    for (;;) {
        int op;

        /* Step 1. Sleep until a job is asked for. */
        mc2_WaitForJob();
        /* Step 2. Do the job by its number. The switch counts from job 2 (case 0 is job 2). Job 2: read the card's
           details. 3: format. 4: wipe the formatting. 5: read a file. 6: write a file. 7: create a file. 8: delete.
           9: rename. 10: list a folder. 11: create a folder. 12: change folder. 13: change a file's mode (what may be
           done with it). 14: look up one file. 15: count a folder's free places. 16, 17: read or write raw card pages
           (one page at a time). 100: nothing (the asker only wants a "done"). */
        op = D_0025BA00.op - 2;
        switch (op) {
        case 0:
            D_0025BA00.x8 = _sceMcFatGetInfo(D_0025BA00.a, D_0025BA00.xC);
            break;
        case 3:
            D_0025BA00.x8 = _sceMcFatReadFile(D_0025BA00.a, D_0025BA00.name, D_0025BA00.xC, D_0025BA00.x10, D_0025BA00.x14);
            break;
        case 4:
            D_0025BA00.x8 = _sceMcFatWriteFile(D_0025BA00.a, D_0025BA00.name, D_0025BA00.xC, D_0025BA00.x10, D_0025BA00.x14);
            break;
        case 1:
            D_0025BA00.x8 = _sceMcFatFormat(D_0025BA00.a);
            break;
        case 5:
            D_0025BA00.x8 = _sceMcFatCreateFile(D_0025BA00.a, D_0025BA00.name, D_0025BA00.xC);
            break;
        case 6:
            D_0025BA00.x8 = func_00185AD0(D_0025BA00.a, D_0025BA00.name);
            break;
        case 9:
            D_0025BA00.x8 = _sceMcFatCreateFile(D_0025BA00.a, D_0025BA00.name, D_0025BA00.xC);
            break;
        case 10:
            D_0025BA00.x8 = _sceMcFatChDir(D_0025BA00.a, D_0025BA00.name, D_0025BA00.xC);
            break;
        case 8:
            D_0025BA00.x8 = _sceMcFatGetDir(D_0025BA00.a, D_0025BA00.name, D_0025BA00.xC, D_0025BA00.x10, D_0025BA00.x14, D_0025BA00.x18);
            break;
        case 11:
            D_0025BA00.x8 = func_00186288(D_0025BA00.a, D_0025BA00.name, D_0025BA00.xC);
            break;
        case 7:
            D_0025BA00.x8 = _sceMcFatRename(D_0025BA00.a, D_0025BA00.name, D_0025BA00.name2);
            break;
        case 2:
            D_0025BA00.x8 = _sceMcFatUnFormat(D_0025BA00.a);
            break;
        /* Job 14, look up one file. The search's "found" answer (0x81010011) becomes 0, and its "a folder on the way
           does not exist" answer (0x81019FFF) becomes 0x81010002, "does not exist". The file's name, dates and size
           are copied to the asker's record whenever it gave one, even when nothing was found. */
        case 12: {
            Ent *e;
            D_0025BA00.x8 = _sceMcFatSearchFile(D_0025BA00.a, D_0025BA00.name, &info, 0, 0);
            if (D_0025BA00.x8 == 0x81010011) D_0025BA00.x8 = 0;
            if (D_0025BA00.x8 == 0x81019FFF) D_0025BA00.x8 = 0x81010002;
            e = (Ent *)D_0025BA00.xC;
            if (e) {
                Libc_Strcpy(e->name, info.name);
                e->a = info.a;
                e->b = info.b;
                e->x10 = info.x4;
                e->x14 = info.x0;
            }
            break;
        }
        case 13:
            D_0025BA00.x8 = func_00186510(D_0025BA00.a, D_0025BA00.name);
            break;
        case 14:
            D_0025BA00.x8 = _sceMcCoreReadPage2(D_0025BA00.a, D_0025BA00.xC, D_0025BA00.x10, 1, D_0025BA00.x14);
            break;
        case 15:
            D_0025BA00.x8 = _sceMcCoreWritePage(D_0025BA00.a, D_0025BA00.xC, D_0025BA00.x10, D_0025BA00.x14);
            break;
        case 98:
            break;
        }
        /* Step 3. Signal the "done" semaphore (Mc2ThreadInfo.x8; a counter the system keeps), which wakes the asker
           waiting for the result. */
        SignalSema(Mc2ThreadInfo.x8);
    }
}
