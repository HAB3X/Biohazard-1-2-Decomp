// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_ChkCondDfl.c */
/* CRI Sofdec handles: checking the default conditions.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int SFPLY_cond_dfl[104] = {
    1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0,
    1, 1, 0, 1, 0, 1, -3, 1, -4, 1, 0, 3,
    4096, 0, 1, 60, 1, -1, -1, 0, 0, 0, 0, 0,
    0, 0, 1, 1, -30000, -14000, 8000, 59940, 4000, 4000, 41, 0,
    0, 0, 0, 5, 0, 5, 35820000, 0, 0, 0, 2147483647, 0,
    0, 1, 10, 16683, 200000, 0, 0, 1, 66732, 133464, 512000, 1,
    1, 0x5A5A5A5A,
};
extern int SFPLY_cond_dfl_guard[];      /* entry 73, the guard value */

/* Checks that the guard value stored just after the table of starting settings is still 0x5A5A5A5A (a pattern of
   alternating bits, chosen because it is unlikely to appear by chance). If it has changed, something has written past
   the end of the table, and error 0xFF000201 (part 0x00, the movie decoder) is reported. SFPLY_Init calls it when the
   movie library starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_ChkCondDfl
void sfply_ChkCondDfl(void) {
    if (SFPLY_cond_dfl_guard[0] != 0x5A5A5A5A) {
        SFLIB_SetErr(0, 0xFF000201);
    }
}
