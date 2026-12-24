// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_00190AC0.gcc_f1.c */
/* CRI Sofdec (SFVOM): the standby, start and stop steps, and getting a place to write.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00190AC0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#define func_00180180 SFLIB_SetErr
#define func_00190BA8 SFVOM_Standby
#define func_00190BB0 SFVOM_Start
#define func_00190BB8 SFVOM_Stop
#define func_00190BE8 SFVOM_GetWrite

void func_00180180(int sfd, int err);

/* Does nothing. Out: 0.
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00190AC0.gcc.c func_00190BA8
int func_00190BA8() {
    return 0;
}

/* Does nothing. Out: 0.
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00190AC0.gcc.c func_00190BB0
int func_00190BB0() {
    return 0;
}

/* Does nothing. Out: 0.
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00190AC0.gcc.c func_00190BB8
int func_00190BB8() {
    return 0;
}

/* Stands in for a movie-decoder function this version does not support: reports error 0xFF000701.
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00190AC0.gcc.c func_00190BE8
void func_00190BE8(int sfd) {
    func_00180180(sfd, 0xff000701);
}
