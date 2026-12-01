// cc: ee-gcc2.9-991111 -O2 -G0
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/glue.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

typedef unsigned int u_int;
typedef unsigned long u_long;

extern struct stat;

extern int DIntr(void);
extern int EIntr(void);
extern int sceTtyInit(void);
extern int sceTtyWrite(const char *buf, int len);
extern int sceTtyRead(char *buf, int len);
extern int *__errno(void);
extern void *EndOfHeap(void);
extern void Exit(int);
extern void SetVSyncFlag(int *flag, u_long *count);
extern char _end[];

extern int ttyinit;

void sceResetttyinit(void);

void VSync(void);

u_long VSync2(void);

int write(int fd, const char *buf, int len);

int read(int fd, char *buf, int len);

int open(const char *name, int flags, int mode);

int close(int fd);

int ioctl(int fd, int req, void *arg);

int lseek(int fd, int offset, int whence);

// src: SOCOM2 src/lib/sdk/glue.c sbrk
void *sbrk(int incr) {
	extern char *heap_ptr __asm__("D_001EC2B4");  /* the game's static (initialised to _end) */
	char *prev, *end;
	int eie, sr;

	asm volatile ("mfc0 %0, $12" : "=r" (eie));
	eie &= 0x10000;
	if (eie) {
again:
		asm volatile ("di");
		asm volatile ("sync.p");
		asm volatile ("mfc0 %0, $12" : "=r" (sr));
		if (sr & 0x10000)
			goto again;
	}
	end = heap_ptr + incr;
	if ((char *)EndOfHeap() < end) {
		*__errno() = 12;
		if (eie)
			asm volatile ("ei");
		return (void *)-1;
	}
	prev = heap_ptr;
	heap_ptr = end;
	if (eie)
		asm volatile ("ei");
	return prev;
}

int isatty(int fd);

int fstat(int fd, struct stat *st);

int getpid(void);

int kill(int pid, int sig);

int stat(const char *name, struct stat *st);

int unlink(const char *name);
