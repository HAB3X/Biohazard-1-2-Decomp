// cc: ee-gcc2.96 -O2 -G0
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/libc/mlock.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define lock_count call_count
#define lock_owner __malloc_lock_owner

extern struct _reent;

extern int GetThreadId(void);
extern int WaitSema(int sema_id);
extern int SignalSema(int sema_id);
extern int __sce_sema_id;

extern int lock_owner;
extern int lock_count;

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

// src: SOCOM2 src/lib/libc/mlock.c __malloc_unlock
void __malloc_unlock(struct _reent *ptr) {
	if (--lock_count == 0) {
		lock_owner = -1;
		SignalSema(__sce_sema_id);
	}
}
