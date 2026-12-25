// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > libmc2 > func_002B4E50.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B4E50.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
typedef struct { int x0; int x4; int x8; } T2B4E50;
extern int D_00211F90;
extern int D_0025BA04;
extern T2B4E50 D_0025BF20;
extern int DeleteSema(int);
extern int TerminateThread(int);
extern int DeleteThread(int);
extern int scePrintf(const char *, ...);
extern void _sceMcCoreEnd(void);

extern char D_00223280[];

/* Shuts the memory card library down. Out: 0 when done. 0x81018001 when it was not started. 0x81010010 when a card job
   is still running.
   Name: Sony's, from Viewtiful Joe's symbol list. The game's close_card_sockets and sceMc2Init call it.
   Games: Both games; File 2 also has its own copy in run6_lib_mc2_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B4E50.c sceMc2End
int sceMc2End(void) {
    if (D_00211F90 == 0) return 0x81018001;
    if (D_0025BA04) return 0x81010010;
    /* Step 1. Delete the two locks. */
    if (D_0025BF20.x4 >= 0) DeleteSema(D_0025BF20.x4);
    if (D_0025BF20.x8 >= 0) DeleteSema(D_0025BF20.x8);
    /* Step 2. Stop and delete the worker job. */
    if (D_0025BF20.x0 >= 0) {
        if (TerminateThread(D_0025BF20.x0) < 0) scePrintf(D_00223280 /* "libmc2: TerminateTread faild\n" */);
        DeleteThread(D_0025BF20.x0);
    }
    /* Step 3. Shut the layer below and mark the library as not started. */
    _sceMcCoreEnd();
    D_00211F90 = 0;
    return 0;
}
