// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_1261B0.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_1261B0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define D_004868D0 __sce_sema_id
#define D_00489BA0 __malloc_lock_owner
#define D_00489BA4 call_count

extern int D_00489BA0;

extern int D_00489BA4;

extern int D_004868D0;

extern int GetThreadId(void);

extern void WaitSema(int);

// src: SYPHON src/lib/libc/libc_1261B0.c Newlib_MallocLock
void Newlib_MallocLock(void) __asm__("__malloc_lock");

/* Takes the lock on the C library's memory pool, so two jobs cannot change it at once. The job that already holds it
   may take it again; the lock counts how many times.
   Games: Both games.
   Versions: Japanese. */
void Newlib_MallocLock(void)  {
    int self = GetThreadId();
    if (D_00489BA0 == self) {
        D_00489BA4++;
        return;
    }
    WaitSema(D_004868D0);
    D_00489BA0 = self;
    D_00489BA4++;
}

extern int D_00489BA4;

extern int D_00489BA0;

extern void SignalSema(int);

// src: SYPHON src/lib/libc/libc_1261B0.c Newlib_MallocUnlock
void Newlib_MallocUnlock(void) __asm__("__malloc_unlock");

/* Lets go of the lock on the C library's memory pool. The lock is free again once the job has let go as many times as
   it took it.
   Games: Both games.
   Versions: Japanese. */
void Newlib_MallocUnlock(void)  {
    if (--D_00489BA4 == 0) {
        D_00489BA0 = -1;
        SignalSema(D_004868D0);
    }
}
