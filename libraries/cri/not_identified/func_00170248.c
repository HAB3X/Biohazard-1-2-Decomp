// cc: ee-gcc2.96 -O2 -G0 -g
/* BOTH GAMES | libraries > cri > not identified > func_00170248.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/middleware/cri/dvci/func_00170248.c.
   The functions below compile to the same bytes as Outbreak's. The code uses Outbreak's names for them.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "http/types_5.h"
typedef struct {
    s8 a, b;
} T2;
s32 func_001C80F0__as_strlen(s8 *) __asm__("strlen");
void func_00121430__as_strcat(s8 *, s8 *) __asm__("strcat");
extern s8 dvg_ci_root_dir[];
extern s8 D_0021E8F0[];

extern void func_00121430__as_strcat(s8 *, s8 *);
extern s32 func_001C80F0__as_strlen(s8 *);


/* Sets the starting folder the game disc device (dvci, the part of CRI's file layer that reads the disc) puts in front
   of file names. A backslash is put in front when the folder does not start with a slash or a backslash, and a slash or
   backslash at its end is dropped. No folder leaves it empty. Runs when the sound library sets up reading from the disc
   (ADXPS2_SetupDvdFs, ADXPS2_SetRdModeDvd) and when the disc device is first asked for (dvCiGetInterface).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/middleware/cri/dvci/func_00170248.c func_00170248 (the same bytes as this function, under the donor's name)
void dvCiSetRootDir(s8 *s) {
    if (s == 0) {
        dvg_ci_root_dir[0] = 0;
        return;
    }
    if (s[0] != '/' && s[0] != '\\') {
        /* D_0021E8F0 holds a backslash and a closing zero (the bytes 0x5C, 0), copied as one two-byte piece (T2). */
        *(T2 *)dvg_ci_root_dir = *(T2 *)D_0021E8F0;
    } else {
        dvg_ci_root_dir[0] = 0;
    }
    func_00121430__as_strcat(dvg_ci_root_dir, s);
    {
        s8 c = s[func_001C80F0__as_strlen(s) - 1];
        if (c == '/' || c == '\\') {
            dvg_ci_root_dir[func_001C80F0__as_strlen(dvg_ci_root_dir) - 1] = 0;
        }
    }
}
