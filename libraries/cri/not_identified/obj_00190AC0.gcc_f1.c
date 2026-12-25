// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_00190AC0.gcc_f1.c */
/* CRI Sofdec (SFVOM): the standby, start and stop steps, and getting a place to write.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00190AC0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

void SFLIB_SetErr(int sfd, int err);

/* The standby step of the picture-output part (SFVOM). The movie decoder (Sofdec) gives each of its parts a table of
   14 steps (cri_sdk_tables_f1.c) and runs the matching step of every part when a movie is made ready to play. This part
   has no work to do then, so its step is empty. Out: 0 (no error).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00190AC0.gcc.c func_00190BA8 (the same bytes as this function, under the donor's name)
int SFVOM_Standby() {
    return 0;
}

/* The start step of the picture-output part (SFVOM). The movie decoder (Sofdec) gives each of its parts a table of
   14 steps (cri_sdk_tables_f1.c) and runs the matching step of every part when a movie starts playing. This part has no
   work to do then, so its step is empty. Out: 0 (no error).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00190AC0.gcc.c func_00190BB0 (the same bytes as this function, under the donor's name)
int SFVOM_Start() {
    return 0;
}

/* The stop step of the picture-output part (SFVOM). The movie decoder (Sofdec) gives each of its parts a table of 14
   steps (cri_sdk_tables_f1.c) and runs the matching step of every part when a movie is stopped. This part has no work
   to do then, so its step is empty. Out: 0 (no error).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00190AC0.gcc.c func_00190BB8 (the same bytes as this function, under the donor's name)
int SFVOM_Stop() {
    return 0;
}

/* Stands in for the picture-output part's "get a place to write" job, which this version of the movie decoder does not
   support: it reports error 0xFF000701 (CRI's number for this unsupported job) and gives nothing back. It is an entry
   of SFVOM's table of jobs (cri_sdk_tables_f1.c).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00190AC0.gcc.c func_00190BE8 (the same bytes as this function, under the donor's name)
void SFVOM_GetWrite(int sfd) {
    SFLIB_SetErr(sfd, 0xff000701);
}
