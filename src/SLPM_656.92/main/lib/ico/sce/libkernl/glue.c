// cc: ee-gcc2.9-991111-01 -O2 -G0
/* From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/glue.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define close func_001149C8
#include "ico/eeregs.h"
#include "ico/eekernel.h"
#include "ico/errno.h"
#include "ico/signal.h"
#include "ico/stat.h"
#include "ico/unistd.h"
#include "ico/libkernl_internal.h"

extern char _end[];

extern int tty_opened;

extern char *heap_ptr;

void sceResetttyinit(void);


long long VSync2(void);

int write(int fd, const void *buf, int size);

int read(int fd, void *buf, int size);

int open(void);


// src: ICO sce/libkernl/glue.c close
int close(int fd) {
    return -1;
}

int ioctl(void);

long lseek(int fd, long offset, int whence);


int isatty(int fd);

int fstat(int fd, struct stat *st);


// src: ICO sce/libkernl/glue.c getpid
int f2_func_001787B8(void) {
    return 1;
}

int kill(int pid, int sig);

int stat(void);

int unlink(void);
