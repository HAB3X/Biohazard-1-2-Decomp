// cc: ee-gcc2.96 -O2 -G8
/* BOTH GAMES | libraries > sony > not identified > obj_00126B20.gcc_g8.c */
/* C library (newlib): the reentrant fstat.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00126B20.gcc_g8.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

struct stat;

extern int errno[];

int fstat(int fd, struct stat *st);

/* Gets a file's details for the C library and stores the system's error number if it failed. The body is newlib's
   _fstat_r. In: `reent`, the library's state; `fd`, the file; `st`, where to put the details. Out: 0, or -1.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00126B20.gcc_g8.c Newlib_FstatR
int Newlib_FstatR(int *reent, int fd, struct stat *st) {
    int ret;

    errno[0] = 0;
    ret = fstat(fd, st);
    if (ret == -1 && errno[0] != 0) {
        *reent = errno[0];
    }
    return ret;
}
