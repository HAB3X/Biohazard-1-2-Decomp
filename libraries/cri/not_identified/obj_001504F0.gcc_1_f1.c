// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_001504F0.gcc_1_f1.c */
/* CRI Sofdec (SFMEM): the standby step.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001504F0.gcc.c.
   The words these comments use are explained in libraries/README.md. */

/* The standby step of the part of the movie decoder (Sofdec) that takes a movie straight from memory (SFMEM). It is
   empty. Nothing calls this step of this part: the library sends Standby, Start, Stop and Pause only to stage 7, the
   sound output. Out: 0 (no error).
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DMC3 src/lib/cri/adx/obj_001504F0.gcc.c func_00150540 (the same bytes as this function, under the donor's name)
int SFMEM_Standby() {
    return 0;
}
