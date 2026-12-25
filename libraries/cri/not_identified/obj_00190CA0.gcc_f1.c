// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_00190CA0.gcc_f1.c */
/* CRI Sofdec (SFVOM): the seek step.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00190CA0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

/* The seek step of SFVOM, the movie decoder's picture-output part. The movie decoder (Sofdec) gives each of its parts a
   table of 14 steps (cri_sdk_tables_f1.c) and runs the matching step of every part when a movie is moved to another
   place in its file. This part has no work to do then, so its step is empty. Out: 0 (no error).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00190CA0.gcc.c func_00190CA0 (the same bytes as this function, under the donor's name)
int SFVOM_Seek() {
    return 0;
}
