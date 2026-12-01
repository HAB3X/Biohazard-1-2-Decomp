// cc: ee-gcc2.9-991111 -O2 -G0
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/glue.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define open func_00114B08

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

// src: SOCOM2 src/lib/sdk/glue.c open
int open(const char *name, int flags, int mode) {
	*__errno() = 5;
	return -1;
}

int close(int fd);

int ioctl(int fd, int req, void *arg);

int lseek(int fd, int offset, int whence);

void *sbrk(int incr);

int isatty(int fd);

int fstat(int fd, struct stat *st);

int getpid(void);

int kill(int pid, int sig);

int stat(const char *name, struct stat *st);

int unlink(const char *name);
