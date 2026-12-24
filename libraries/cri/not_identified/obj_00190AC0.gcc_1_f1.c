// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_00190AC0.gcc_1_f1.c */
/* CRI Sofdec (SFVOM): adding written data.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00190AC0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#define func_00180180 SFLIB_SetErr
#define func_00190BE8 SFVOM_AddWrite

void func_00180180(int sfd, int err);

/* Stands in for a movie-decoder function this version does not support: reports error 0xFF000701.
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00190AC0.gcc.c func_00190BE8
void func_00190BE8(int sfd) {
    func_00180180(sfd, 0xff000701);
}
