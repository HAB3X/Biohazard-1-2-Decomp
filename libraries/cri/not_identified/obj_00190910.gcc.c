// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00190910.gcc.c */
/* CRI Sofdec user output (SFUO): getting a place to write.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00190910.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

int SFLIB_SetErr(void *sfd, int err);

/* Stands in for a movie-decoder function this version does not support: reports error 0xFF000601.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00190910.gcc.c func_00190950 (the same bytes as this function, under the donor's name)
int SFUO_GetWrite(void *sfd) {
    return SFLIB_SetErr(sfd, 0xff000601);
}
