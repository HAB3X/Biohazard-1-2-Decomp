// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_127228.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_127228.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define D_0058805C errno
#define Libc_Open open

extern int D_0058805C;

extern int Libc_Open(int fd, void* buf, unsigned int cnt);

extern struct reent_00127298 { int _errno; };

/* Opens a file for the C library, and stores the system's error number in the library's working record if it failed
   (newlib's _open_r). Out: the file number, or -1.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libc/libc_127228.c Newlib_OpenR
int Newlib_OpenR(struct reent_00127298* ptr, int fd, void* buf, unsigned int cnt)  {
    int ret;
    D_0058805C = 0;
    if ((ret = Libc_Open(fd, buf, cnt)) == -1 && D_0058805C != 0)
        ptr->_errno = D_0058805C;
    return ret;
}
