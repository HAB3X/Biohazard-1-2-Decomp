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

extern int wait_libmc2_shared_work_dispatch_semaphore(void); /* returns WaitSema's result (it tail-calls WaitSema) */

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

/* The whole life of the memory card library's worker job. It sleeps until the game asks for a card job, does it,
   stores the result and goes back to sleep. Doing the slow card work here is what lets the game keep drawing during a
   save or load. It never returns.
   match: a note for programmers: the code is spelled this way because only this spelling rebuilds the game's exact
   machine code. the name of the worker-thread data matters. ee-gcc 2.96's gcse pass numbers the registers it makes
   in the order of its expression hash table, and a symbol's hash comes from the characters of its name; two hoisted
   addresses tie in the allocator and the tie goes to the lower number. The original's name is unknown; any name
   that hashes above bucket 68 of 121 gives the original's registers (Mc2ThreadInfo: 105; the placeholder
   D_0025BF20: 32, which swaps s2 and s3).
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B5BA8.c basic_thread
void basic_thread(void)  {
    Info info;
    for (;;) {
        int op;

        /* Step 1. Sleep until a job is asked for. */
        wait_libmc2_shared_work_dispatch_semaphore();
        /* Step 2. Do the job by its number (the cases count from job 2). Job 2: look at the card. 3: format. 4: wipe
           the formatting. 5: read a file. 6: write a file. 7 and 11: create a file or a folder. 8: delete. 9: rename.
           10: list a folder. 12: change folder. 13: change mode bits. 15: a job on a folder's name. 16, 17: read or
           write raw pages. 100: nothing. */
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
        /* Job 14, look up one file: find it, turn the inner result codes into 0 for "found" and "not found", and copy
           its name, dates and size to the asker. */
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
        /* Step 3. Free the "done" lock, which lets the asker collect the result. */
        SignalSema(Mc2ThreadInfo.x8);
    }
}
