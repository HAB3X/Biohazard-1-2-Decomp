// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_00190AC0.gcc_f1.c */
/* CRI Sofdec (SFVOM): the standby, start and stop steps, and getting a place to write.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00190AC0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

void SFLIB_SetErr(int sfd, int err);

/* Does nothing. Out: 0.
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00190AC0.gcc.c func_00190BA8 (the same bytes as this function, under the donor's name)
int SFVOM_Standby() {
    return 0;
}

/* Does nothing. Out: 0.
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00190AC0.gcc.c func_00190BB0 (the same bytes as this function, under the donor's name)
int SFVOM_Start() {
    return 0;
}

/* Does nothing. Out: 0.
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00190AC0.gcc.c func_00190BB8 (the same bytes as this function, under the donor's name)
int SFVOM_Stop() {
    return 0;
}

/* Stands in for a movie-decoder function this version does not support: reports error 0xFF000701.
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00190AC0.gcc.c func_00190BE8 (the same bytes as this function, under the donor's name)
void SFVOM_GetWrite(int sfd) {
    SFLIB_SetErr(sfd, 0xff000701);
}
