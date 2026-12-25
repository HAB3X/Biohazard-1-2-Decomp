// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_001872E0.gcc_f1.c */
/* CRI Sofdec MPEG video (SFMPV): the start, stop and pause steps.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_001872E0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

/* The start step of the MPEG picture decoder (SFMPV). The movie decoder (Sofdec) gives each of its parts a table of
   14 steps (cri_sdk_tables_f1.c) and runs the matching step of every part when a movie starts playing. This part has no
   work to do then, so its step is empty. Out: 0 (no error).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_001872E0.gcc.c func_00187300 (the same bytes as this function, under the donor's name)
int SFMPV_Start() {
    return 0;
}

/* The stop step of the MPEG picture decoder (SFMPV). The movie decoder (Sofdec) gives each of its parts a table of
   14 steps (cri_sdk_tables_f1.c) and runs the matching step of every part when a movie is stopped. This part has no
   work to do then, so its step is empty. Out: 0 (no error).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_001872E0.gcc.c func_00187308 (the same bytes as this function, under the donor's name)
int SFMPV_Stop() {
    return 0;
}

/* The pause step of the MPEG picture decoder (SFMPV). The movie decoder (Sofdec) gives each of its parts a table of
   14 steps (cri_sdk_tables_f1.c) and runs the matching step of every part when a movie is paused or carries on. This
   part has no work to do then, so its step is empty. Out: 0 (no error).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_001872E0.gcc.c func_00187310 (the same bytes as this function, under the donor's name)
int SFMPV_Pause() {
    return 0;
}
