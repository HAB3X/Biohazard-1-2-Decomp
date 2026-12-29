// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > 00349e30.c */
/* CRI SFX, a movie's picture converter: one of its tables. From God Hand's decomp (god-hand-decomp, MIT):
   src/cod/00349e30.c.
   The words these comments use are explained in libraries/README.md. */


extern void SFXCNV_MakeCcirFromY(int a0, int a1);

/* Builds the brightness table (SFXCNV_MakeCcirFromY) in the first of the picture converter's table memories (its
   address is kept 60 bytes into the record `a0`), for table kind 1, CRI's "alpha full". Runs when a movie's picture
   conversion builds its tables (sfxcnv_MakeTable).
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: GODHAND src/cod/00349e30.c func_0036CA38 (the same bytes as this function, under the donor's name)
void sfxcnv_MakeAlpFull(int *a0, int a1)  { SFXCNV_MakeCcirFromY(*(int *)((char *)a0 + 0x3C), a1); }
