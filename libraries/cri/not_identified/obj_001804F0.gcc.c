// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001804F0.gcc.c */
/* CRI Sofdec: the memory part (SFMEM) and the start-up of the demultiplexer part (SFMPS).
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_001804F0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern int sfmps_short_writes;
extern char sfmps_libwork[];      /* the work area of 8 MPS handles */

int MPS_Init(int nhn, void *work);
int SFLIB_SetErr(void *sfd, int err);

/* Stands in for a movie-decoder function this version does not support: reports error 0xFF000501.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_001804F0.gcc.c func_00180518 (the same bytes as this function, under the donor's name)
int SFMEM_AddRead(void *sfd) {
    return SFLIB_SetErr(sfd, 0xff000501);
}

/* Starts the part of the movie library that splits a movie file into its picture and sound streams, with room for 8
   movies. Out: 0, or an error number (0xFF000D01) when it could not start.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_001804F0.gcc.c func_00180640 (the same bytes as this function, under the donor's name)
int SFMPS_Init() {
    int err;

    /* A self-check that always passes in this build; if it failed the code would halt here. */
    if (sfmps_ChkFatal() != 0) {
        for (;;) {
        }
    }
    err = MPS_Init(8, sfmps_libwork);
    if (err != 0) {
        return SFLIB_SetErr(0, 0xff000d01);
    }
    sfmps_short_writes = 0;
    return err;
}

/* Answers 0. Here it serves as a self-check that finds nothing wrong.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_001804F0.gcc.c scePad2GetSide (the same bytes as this function, under the donor's name)
int sfmps_ChkFatal() {
    return 0;
}
