// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > 0033c708.c */
/* CRI SFX, a movie's picture converter: the output's unit width. From God Hand's decomp (god-hand-decomp, MIT):
   src/cod/0033c708.c.
   The words these comments use are explained in libraries/README.md. */


/* Sets what the width of a movie's converted picture is counted in: 1, points; 0, bytes. Runs when the movie player
   sets the size of its output memory (MWSFSFX_SetOutBufSize). In: `a0`, the picture converter's record; `a1`, the
   setting.
   Name: from Monster Hunter's symbol table (CRI's own name); God Hand's decomp calls the same code
   SetField_4_35FC78. */
// src: GODHAND src/cod/0033c708.c SetField_4_35FC78 (God Hand's name for the same code)
void SFX_SetUnitWidth(int *a0, int a1)  { a0[4] = a1; }
