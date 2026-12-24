// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > glue.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/glue.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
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

/* Makes the debug text output set itself up again on next use. Needed after the second processor is restarted.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c sceResetttyinit
void sceResetttyinit(void)  {
    ttyinit = 0;
}

/* The C library's "write to a file". On this console only the standard output and error output exist, and their text
   goes to the developer's debug screen; a player never sees it. In: `fd`, the file number; `buf`, `size`, the text.
   Out: how many characters went, or -1 for any other file or when the debug channel cannot be opened.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c write
int write(int fd, void *buf, int size)  {
    /* Only file numbers 1 and 2 (output and errors) are accepted. */
    if ((unsigned int)(fd - STDOUT) < 2) {
        /* Open the debug channel on first use. */
        if (ttyinit == 0) {
            if (sceTtyInit() == 0) goto err;
            ttyinit = 1;
        }
        return sceTtyWrite(buf, size);
    }
err:
    return -1;
}

/* The C library's "read from a file". Only the standard input exists, and it reads what a developer types on the debug
   screen. In: `fd`, the file number; `buf`, `size`, where to put the text. Out: how many characters came, or -1 for
   any other file.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c read
int read(int fd, void *buf, int size)  {
    /* Only file number 0 (input) is accepted. */
    if (fd == STDIN) {
        /* Open the debug channel on first use. */
        if (ttyinit == 0) {
            if (sceTtyInit() == 0) goto err;
            ttyinit = 1;
        }
        return sceTtyRead(buf, size);
    }
err:
    return -1;
}

/* The C library's "open a file". Not supported through this route on the console: it always fails with -1 and sets the
   error number to "input/output error". The game opens files with sceOpen.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c open
int open(void)  {
    *__errno() = EIO;
    return -1;
}

/* The C library's "close a file". Not supported through this route: always -1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c close
int close(int fd)  {
    return -1;
}

/* The C library's device command. Not supported through this route: always -1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c ioctl
int ioctl(void)  {
    return -1;
}

/* The C library's "move in a file". Not supported through this route: always -1.
   Games: Both games; File 2 also has its own copy in glue_2_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c lseek
int lseek(int fd, int offset, int whence)  {
    return -1;
}

/* Tells the C library that every file is a screen, not a disk file (always 1). True here, since its only files are the
   debug screen.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c isatty
int isatty(int fd)  {
    return 1;
}

/* Tells the C library what kind of file it has: always a screen-like device with no block size. That makes the library
   send text out at once and not hold it back. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c fstat
int fstat(int fd, struct stat *st)  {
    st->st_blksize = 0;
    st->st_mode = S_IFCHR;
    return 0;
}

/* Gives the program's number. The console runs one program, so it is always 1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c getpid
int getpid(void)  {
    return 1;
}

/* The C library's "send a signal to a program". The only program is this one (number 1), and signalling it ends it.
   In: `pid`, the program; `sig`, the signal, used as the exit code. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c kill
int kill(int pid, int sig)  {
    if (pid == 1) {
        Exit(sig);
    }
    return 0;
}

/* The C library's "get a file's details". Not supported through this route: always -1, with the error number set to
   "input/output error".
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c stat_glue
int stat_glue(void)  {
    *__errno() = EIO;
    return -1;
}

/* The C library's "delete a file". Not supported through this route: always -1, with the error number set to
   "input/output error".
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/glue.c unlink
int unlink(void)  {
    *__errno() = EIO;
    return -1;
}
