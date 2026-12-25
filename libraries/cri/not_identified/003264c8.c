// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > 003264c8.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/003264c8.c.
   The functions below compile to the same bytes as Outbreak's. The code uses Outbreak's names for them. Everything
   else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/globals_2.h"

extern long long __muldi3(long long, long long);

extern long long __divdi3(long long, long long);

/* Moves a movie's running time on by one picture, unless the movie is paused. The picture's length is the movie's
   time unit times the picture's count, divided by the picture rate; it is added to the running total. All four are
   extra-long numbers (64 binary digits, twice the usual), so the multiply and divide go through __muldi3 and
   __divdi3, small helpers the compiler adds for numbers that long. Runs when the movie's sound player pauses or goes
   on (SFADXT_Pause). In: `a0`, the movie's time record (the time unit is kept 304 bytes in, the running total 296
   bytes in); `a1`, the picture's timing (its first number the count, its second the picture rate).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: GODHAND src/cod/003264c8.c SFTST_GoNextFrame
void SFTST_GoNextFrame(char *a0, char *a1)  {
    long long r, r2;
    /* The number 12 bytes into the time record is the pause mark: 0 while the movie plays. */
    if (*(int *)(a0 + 0xC) == 0) {
        r = __muldi3(*(long long *)(a0 + 0x130), *(long long *)(a1));
        r2 = __divdi3(r, *(long long *)(a1 + 8));
        *(long long *)(a0 + 0x128) += r2;
    }
}
