// cc: ee-gcc2.96 -O2 -G8
/* BOTH GAMES | libraries > sony > not identified > obj_00126B20.gcc_g8.c */
/* C library (newlib): the reentrant fstat.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00126B20.gcc_g8.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

struct stat;

extern int errno[];

int fstat(int fd, struct stat *st);

/* Gets a file's details (its size and kind) for the standard functions (the C library; newlib is the free C library the
   game uses) and stores the error number if it failed. The standard functions ask before they read a file. The body is
   newlib's _fstat_r ("reentrant": safe for several jobs at once, as each keeps its own error number). In: `reent`, the
   asking job's own record, whose first word takes the error number; `fd`, the file; `st`, where to put the details.
   Out: 0, or -1.
   Called by Newlib_Smakebuf, Libc_Fseek.
   Name: from Monster Hunter's symbol table.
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
