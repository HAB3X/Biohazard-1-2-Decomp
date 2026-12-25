// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > sce_create_callback_thread.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027D1D0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
typedef struct { int status; void* func; void* stack; int stack_size; void* gp_reg; int initial_priority; int current_priority; unsigned int attr; unsigned int option; } TP27D1D0;
typedef struct { unsigned char b[16]; } B27D1D0;
extern char _gp[];
extern B27D1D0 gcallback;
extern void sce_callback_function(void* p);
extern int CreateThread(TP27D1D0* p);
extern int StartThread(int th, void* arg);
extern int DeleteThread(int th);

/* Makes and starts the job that serves the network settings driver's memory card requests. In: `arg`, the open, read
   and close steps to use; `stack` and `size`, the job's working memory (its "stack", where it keeps its own notes);
   `prio`, its priority (which jobs run first). Out: the job's number, or -1.
   Called by sceNetcnfifCreateCallbackThread.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/func_0027D1D0.c sce_create_callback_thread
int sce_create_callback_thread(B27D1D0* arg, void* stack, int size, int prio) {
    TP27D1D0 tp;
    int th;
    /* Step 1. Describe the job and make it. */
    tp.func = sce_callback_function;
    tp.stack = stack;
    tp.stack_size = size;
    tp.initial_priority = prio;
    tp.gp_reg = _gp; /* the place the job reaches the program's small data from (the same as the rest of the game) */
    th = CreateThread(&tp);
    if (th <= 0) return -1;
    /* Step 2. Remember the three steps, then start the job. If it will not start, delete it. */
    gcallback = *arg;
    if (StartThread(th, 0) < 0) {
        DeleteThread(th);
        return -1;
    }
    return th;
}
