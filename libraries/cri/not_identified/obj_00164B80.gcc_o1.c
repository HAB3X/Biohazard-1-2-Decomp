// cc: ee-gcc2.96 -O1 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00164B80.gcc_o1.c */
/* CRI's MPEG-2 video decoder (M2V): the start-up of its header part.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00164B80.gcc_o1.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* The start-up of the MPEG-2 decoder's header reader. Its only code is a loop with no work in it (counting down from 63
   in steps of 32, so it runs twice), which does nothing but take a moment; why CRI left it there is not known. Runs
   once at start-up, from m2v_Init.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00164B80.gcc_o1.c func_00164C88 (the same bytes as this function, under the donor's name)
void M2VHDEC_Init() {
    int i;

    for (i = 63; i >= 0; i -= 32) {
    }
}
