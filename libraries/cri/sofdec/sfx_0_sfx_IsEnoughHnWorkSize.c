// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_sfx_IsEnoughHnWorkSize.c */
/* CRI SFX: the size of a handle's work memory.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* Says whether a work memory is big enough for a picture converter (6,175 bytes or more).
   Name: CRI's, from Monster Hunter's symbol list. Runs when a movie opens and the movie player makes its picture
   converter (SFX_Create).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c sfx_IsEnoughHnWorkSize
int sfx_IsEnoughHnWorkSize(int wksize, int a, int b) {
    return wksize >= 0x181F;
}
