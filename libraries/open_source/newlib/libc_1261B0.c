// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_1261B0.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_1261B0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */


extern int __malloc_lock_owner;

extern int call_count;

extern int __sce_sema_id;

extern int GetThreadId(void);

extern void WaitSema(int);

// src: SYPHON src/lib/libc/libc_1261B0.c Newlib_MallocLock
void Newlib_MallocLock(void) __asm__("__malloc_lock");

/* Takes the lock on the C library's memory pool, so two jobs cannot change it at once. The job that already holds it
   may take it again; the lock counts how many times. WaitSema is the system's call to wait until a lock is free.
   Name: from Syphon Filter's decomp; newlib's own name is __malloc_lock. Every malloc, free and calloc takes it
   first.
   Games: Both games.
   Versions: Japanese. */
void Newlib_MallocLock(void)  {
    int self = GetThreadId();
    if (__malloc_lock_owner == self) {
        call_count++;
        return;
    }
    WaitSema(__sce_sema_id);
    __malloc_lock_owner = self;
    call_count++;
}

extern int call_count;

extern int __malloc_lock_owner;

extern void SignalSema(int);

// src: SYPHON src/lib/libc/libc_1261B0.c Newlib_MallocUnlock
void Newlib_MallocUnlock(void) __asm__("__malloc_unlock");

/* Lets go of the lock on the C library's memory pool. The lock is free again once the job has let go as many times as
   it took it. SignalSema is the system's call that frees a lock.
   Name: from Syphon Filter's decomp; newlib's own name is __malloc_unlock. Every malloc, free and calloc lets go
   with it when done.
   Games: Both games.
   Versions: Japanese. */
void Newlib_MallocUnlock(void)  {
    if (--call_count == 0) {
        __malloc_lock_owner = -1;
        SignalSema(__sce_sema_id);
    }
}
