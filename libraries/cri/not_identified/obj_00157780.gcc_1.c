// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00157780.gcc_1.c */
/* CRI Sofdec (SFMPS): freeing the demultiplexer's handle.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_00157780.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mps_ob.h" /* Outbreak's layout */

/* Frees a movie player's stream splitter (MPS, the part that splits a movie file into its picture and sound streams)
   through MPS_Destroy. Runs when the game removes its movie player after a movie (SFMPS_Destroy), and when making the
   player fails part-way (SFMPS_Create). In: `mps`, the splitter. Out: MPS_Destroy's answer.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/cvfs/obj_00157780.gcc.c func_00157A18 (the same bytes as this function, under the donor's name)
int sfmps_DestroySub(MpsHn *mps) {
    return MPS_Destroy(mps);
}
