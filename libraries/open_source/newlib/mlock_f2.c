// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > open source > newlib > mlock_f2.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/libc/mlock.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define lock_count call_count
#define lock_owner __malloc_lock_owner

extern int GetThreadId(void);
extern int WaitSema(int sema_id);
extern int SignalSema(int sema_id);
extern int __sce_sema_id;

extern int lock_owner;
extern int lock_count;

/* Takes the lock on the C library's memory pool, so two jobs cannot change it at once. The job that already holds it
   may take it again; the lock counts how many times. WaitSema is the system's call to wait until a lock is free.
   Name: newlib's own name, as SOCOM II's decomp has it. Every malloc, free, realloc and memalign takes it first.
   Games: File 2 only.
   Versions: Japanese. */
// src: SOCOM2 src/lib/libc/mlock.c __malloc_lock
void __malloc_lock(struct _reent *ptr) {
	int tid = GetThreadId();

	if (lock_owner == tid) {
		lock_count++;
	} else {
		WaitSema(__sce_sema_id);
		lock_owner = tid;
		lock_count++;
	}
}

/* Lets go of the lock on the C library's memory pool. The lock is free again once the job has let go as many times as
   it took it. SignalSema is the system's call that frees a lock.
   Name: newlib's own name, as SOCOM II's decomp has it. Every malloc, free, realloc and memalign lets go with it
   when done.
   Games: File 2 only.
   Versions: Japanese. */
// src: SOCOM2 src/lib/libc/mlock.c __malloc_unlock
void __malloc_unlock(struct _reent *ptr) {
	if (--lock_count == 0) {
		lock_owner = -1;
		SignalSema(__sce_sema_id);
	}
}
