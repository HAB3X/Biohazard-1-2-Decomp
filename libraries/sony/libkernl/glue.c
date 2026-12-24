// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > glue.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/glue.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_intr.h"
#include "sdk/libkernl.h"
#include "libc/newlib_reent.h"

extern struct stat {
    short st_dev;
    short st_ino;
    int st_mode;
    short st_nlink;
    short st_uid;
    short st_gid;
    short st_rdev;
    long st_size;
    long st_atime;
    long st_spare1;
    long st_mtime;
    long st_spare2;
    long st_ctime;
    long st_spare3;
    long st_blksize;
    long st_blocks;
    long st_spare4[2];
};

#define S_IFCHR 0x2000
#define EIO 5
#define STDIN 0
#define STDOUT 1

extern int ttyinit;

/* Makes the debug text output set itself up again on next use, as needed after the IOP has been restarted.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c sceResetttyinit
void sceResetttyinit(void)  {
    ttyinit = 0;
}

/* The C library's "write to a file" for the standard output: text goes to the developer's debug console. Any other
   file number fails with -1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c write
int write(int fd, void *buf, int size)  {
    if ((unsigned int)(fd - STDOUT) < 2) {
        if (ttyinit == 0) {
            if (sceTtyInit() == 0) goto err;
            ttyinit = 1;
        }
        return sceTtyWrite(buf, size);
    }
err:
    return -1;
}

/* The C library's "read from a file" for the standard input: it reads from the developer's debug console. Any other
   file number fails with -1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c read
int read(int fd, void *buf, int size)  {
    if (fd == STDIN) {
        if (ttyinit == 0) {
            if (sceTtyInit() == 0) goto err;
            ttyinit = 1;
        }
        return sceTtyRead(buf, size);
    }
err:
    return -1;
}

/* The C library's "open a file", which this console's library does not support here: it always fails with -1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c open
int open(void)  {
    *__errno() = EIO;
    return -1;
}

/* The C library's "close a file", not supported here: always -1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c close
int close(int fd)  {
    return -1;
}

/* The C library's device command, not supported here: always -1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c ioctl
int ioctl(void)  {
    return -1;
}

/* The C library's "move in a file", not supported here: always -1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c lseek
int lseek(int fd, int offset, int whence)  {
    return -1;
}

/* Says every file is a terminal (returns 1), since the only files the C library has here are the debug console.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c isatty
int isatty(int fd)  {
    return 1;
}

/* Reports every file as a character device with no block size, which makes the C library write text out without
   holding it back.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c fstat
int fstat(int fd, struct stat *st)  {
    st->st_blksize = 0;
    st->st_mode = S_IFCHR;
    return 0;
}

/* Gives the program's process number; there is only one program, so it is always 1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c getpid
int getpid(void)  {
    return 1;
}

/* signalling the process itself exits
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c kill
int kill(int pid, int sig)  {
    if (pid == 1) {
        Exit(sig);
    }
    return 0;
}

/* The C library's "get a file's details", not supported here: always -1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c stat_glue
int stat_glue(void)  {
    *__errno() = EIO;
    return -1;
}

/* The C library's "delete a file", not supported here: always -1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c unlink
int unlink(void)  {
    *__errno() = EIO;
    return -1;
}
