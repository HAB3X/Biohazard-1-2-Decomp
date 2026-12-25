// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_00190AC0.gcc_1_f1.c */
/* CRI Sofdec (SFVOM): adding written data.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00190AC0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

void SFLIB_SetErr(int sfd, int err);

/* Stands in for a job this version of SFVOM (the movie decoder's picture-output part) does not support: it reports
   error 0xFF000701 (CRI's number for this unsupported job). It is the "add written data" entry of SFVOM's table of jobs
   (cri_sdk_tables_f1.c).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00190AC0.gcc.c func_00190BE8 (the same bytes as this function, under the donor's name)
void SFVOM_AddWrite(int sfd) {
    SFLIB_SetErr(sfd, 0xff000701);
}
