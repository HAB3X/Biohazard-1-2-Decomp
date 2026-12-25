// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00190910.gcc.c */
/* CRI Sofdec user output (SFUO): getting a place to write.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00190910.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

int SFLIB_SetErr(void *sfd, int err);

/* Stands in for a job this version of SFUO (the movie's user-data output: data a movie carries besides its pictures and
   sound) does not support: it reports error 0xFF000601 (CRI's number for this unsupported job). It is the "get a place
   to write" entry of SFUO's table of jobs (cri_sdk_tables_f1.c, cri_sdk_tables_f2.c).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00190910.gcc.c func_00190950 (the same bytes as this function, under the donor's name)
int SFUO_GetWrite(void *sfd) {
    return SFLIB_SetErr(sfd, 0xff000601);
}
