// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_001504F0.gcc_f1.c */
/* CRI Sofdec (SFMEM): the destroy step.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001504F0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

/* The destroy step of SFMEM, the part of the movie decoder (Sofdec) that takes a movie straight from memory. The movie
   decoder gives each of its parts a table of 14 steps (cri_sdk_tables_f1.c) and runs the matching step of every part
   when the game removes its movie player after a movie. This part has no work to do then, so its step is empty. Out: 0
   (no error).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001504F0.gcc.c func_00150540 (the same bytes as this function, under the donor's name)
int SFMEM_Destroy() {
    return 0;
}
