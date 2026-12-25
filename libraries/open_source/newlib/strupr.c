// cc: ee-gcc2.96 -O2 -G0 -falign-loops=1
/* BOTH GAMES | libraries > open source > newlib > strupr.c */
/* C library (newlib): strupr.
   From Crash Bandicoot: The Wrath of Cortex's decomp (denzi-gh/crashwoc-decomp-ps2, used with the owner's permission):
   src/sdk/newlib/libc/string/strupr.c.
   -falign-loops=1: with -ffunction-sections, ee-gcc 2.96's assembler turns the lui of `lbu $3,sym($2)` after the
   loop's .p2align into an lbu; the original has no padding there, so the bytes are the same without it.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* The symbol lists name _ctype_ + 1, the table islower reads. */
extern const char D_002193E9[];
#define _ctype_ (D_002193E9 - 1)

#define _L 02
#define islower(c) ((_ctype_ + 1)[(unsigned)(c)] & _L)
#define _toupper(c) ((c) - 'a' + 'A')

/* Turns the small letters of a text into capitals, in place. Out: the text.
   Name: the C library's own name, as Crash Bandicoot: The Wrath of Cortex's decomp has it. The game turns file names
   into capitals with it before it looks them up in its archives on the disc (archive_files.c, archives.c).
   Games: Both games.
   Versions: Japanese. */
// src: CRASHWOC src/sdk/newlib/libc/string/strupr.c strupr
char *strupr(char *a) {
    char *ret = a;

    while (*a != '\0') {
        int c = *a;

        if (islower(c)) {
            *a = _toupper(c);
        }
        ++a;
    }
    return ret;
}
