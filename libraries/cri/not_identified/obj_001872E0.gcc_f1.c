// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_001872E0.gcc_f1.c */
/* CRI Sofdec MPEG video (SFMPV): the start, stop and pause steps.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_001872E0.gcc.c.
   The words these comments use are explained in libraries/README.md. */

/* The start step of the MPEG picture decoder (SFMPV). It is empty. Nothing calls this step of this part: the library
   sends Standby, Start, Stop and Pause only to stage 7, the sound output. Out: 0 (no error).
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DMC3 src/lib/cri/misc/obj_001872E0.gcc.c func_00187300 (the same bytes as this function, under the donor's name)
int SFMPV_Start() {
    return 0;
}

/* The stop step of the MPEG picture decoder (SFMPV). It is empty. Nothing calls this step of this part: the library
   sends Standby, Start, Stop and Pause only to stage 7, the sound output. Out: 0 (no error).
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DMC3 src/lib/cri/misc/obj_001872E0.gcc.c func_00187308 (the same bytes as this function, under the donor's name)
int SFMPV_Stop() {
    return 0;
}

/* The pause step of the MPEG picture decoder (SFMPV). It is empty. Nothing calls this step of this part: the library
   sends Standby, Start, Stop and Pause only to stage 7, the sound output. Out: 0 (no error).
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DMC3 src/lib/cri/misc/obj_001872E0.gcc.c func_00187310 (the same bytes as this function, under the donor's name)
int SFMPV_Pause() {
    return 0;
}
