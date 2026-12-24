// cc: ee-gcc2.96 -O1 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00164B80.gcc_o1.c */
/* CRI's MPEG-2 video decoder (M2V): the start-up of its header part.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00164B80.gcc_o1.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Does nothing but count down twice from 63: a tiny pause.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00164B80.gcc_o1.c func_00164C88 (the same bytes as this function, under the donor's name)
void M2VHDEC_Init() {
    int i;

    for (i = 63; i >= 0; i -= 32) {
    }
}
