// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_127228.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_127228.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define Libc_Open open

extern int errno;

extern int Libc_Open(int fd, void* buf, unsigned int cnt);

extern struct reent_00127298 { int _errno; };

/* Opens a file for the C library, and stores the system's error number in the library's working record if it failed
   (newlib's _open_r). In: `ptr`, the working record; then the file's name, how to open it (read, write ...) and the
   access rights for a new file, in the three places the donor names fd, buf and cnt. Out: the file number, or -1.
   Name: newlib's own name, the symbol it is linked under (Syphon Filter's decomp calls the same bytes Newlib_OpenR).
   fopen's worker (Newlib_FopenR) calls it.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libc/libc_127228.c Newlib_OpenR (the same bytes as this function, under the donor's name)
int _open_r(struct reent_00127298* ptr, int fd, void* buf, unsigned int cnt)  {
    int ret;
    errno = 0;
    if ((ret = Libc_Open(fd, buf, cnt)) == -1 && errno != 0)
        ptr->_errno = errno;
    return ret;
}
