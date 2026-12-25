// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > 00349e30_1.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/00349e30.c.
   The functions below compile to the same bytes as Outbreak's. The code uses Outbreak's names for them.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define SFD_SetOutVol CFT_MakeArgb8888ColAdjTbl

extern void SFD_SetOutVol(int a0, int a1);

/* Builds a movie picture-conversion table, the colour-adjustment one: it takes the value kept 60 bytes into the
   conversion record (`a0`) and hands it, with `a1`, to CFT_MakeArgb8888ColAdjTbl. (The code calls that function by
   the leftover name SFD_SetOutVol, a sound name; the #define line above swaps the real name in.) Runs when a movie's
   picture conversion builds its tables (sfxcnv_MakeTable).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: GODHAND src/cod/00349e30.c func_0036CA38 (the same bytes as this function, under the donor's name)
void sfxcnv_MakeColAdjTbl(int *a0, int a1)  { SFD_SetOutVol(*(int *)((char *)a0 + 0x3C), a1); }
