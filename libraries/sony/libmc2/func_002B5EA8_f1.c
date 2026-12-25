// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002B5EA8_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B5EA8.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { int a; int op; int x8; } RQ;
extern RQ D_0025BA00;
extern int D_0025BF28;
extern int WaitSema(int);
extern int PollSema(int);

/* Waits for the card job that was started, or checks whether it has finished. In: `poll`, 0 to wait, anything else to
   check; `op`, where to put the job's number; `res`, where to put its result. Out: 1 when the job has finished, 0 when
   it is still running, -1 when no job was started.
   Name: Sony's, from Viewtiful Joe's symbol list. sceMc2CheckAsync and every waiting call use it.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B5EA8.c sceMc2Sync2
int sceMc2Sync2(int poll, int *op, int *res) {
    RQ *r = &D_0025BA00;
    /* Step 1. No job out. */
    if (r->op == 0) return -1;
    if (op) *op = r->op;
    /* Step 2. Waiting form: sleep until the worker frees the "done" lock. Checking form: try the lock; still held, not
       done. */
    if (poll == 0) {
        WaitSema(D_0025BF28);
        if (res) *res = r->x8;
    } else {
        if (PollSema(D_0025BF28) < 0) return 0;
        if (res) *res = r->x8;
    }
    /* Step 3. Done: mark the library free for the next job. */
    if (op) *op = r->op;
    r->op = 0;
    return 1;
}
