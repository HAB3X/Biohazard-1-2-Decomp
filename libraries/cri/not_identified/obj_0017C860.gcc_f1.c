// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_0017C860.gcc_f1.c */
/* CRI Sofdec (SFAOAP): the destroy step.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_0017C860.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

/* The destroy step of the sound-output part (SFAOAP). The movie decoder (Sofdec) gives each of its parts a table of
   14 steps (cri_sdk_tables_f1.c) and runs the matching step of every part when a movie handle is freed. This part has
   no work to do then, so its step is empty. Out: 0 (no error).
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_0017C860.gcc.c func_0017C8A8 (the same bytes as this function, under the donor's name)
int SFAOAP_Destroy() {
    return 0;
}
