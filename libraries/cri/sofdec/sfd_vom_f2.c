// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfd_vom_f2.c */
/* CRI Sofdec video output (SFVOM): the calls that have little or nothing to do.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfd_vom.c.
   The words these comments use are explained in libraries/README.md. */

typedef struct SfdHandle SfdHandle;

int SFLIB_SetErr(SfdHandle *handle, int code);

/* The picture-output stage's "start" step. The stage has nothing to start. Out: always 0. Nothing calls this step of
   this stage: the library sends Standby, Start, Stop and Pause only to stage 7, the sound output.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FC78 (the same bytes as this function, under the donor's name)
int SFVOM_Start(SfdHandle *handle) {
    return 0;
}

/* The picture-output stage's "stop" step. The stage has nothing to stop. Out: always 0. Nothing calls this step of this
   stage: the library sends Standby, Start, Stop and Pause only to stage 7, the sound output.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FC70 (the same bytes as this function, under the donor's name)
int SFVOM_Stop(SfdHandle *handle) {
    return 0;
}

/* The picture-output stage's "pause" step. The stage has nothing to pause. Out: always 0. Nothing calls this step of
   this stage: the library sends Standby, Start, Stop and Pause only to stage 7, the sound output.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FC68 (the same bytes as this function, under the donor's name)
int SFVOM_Pause(SfdHandle *handle, int state) {
    return 0;
}

/* The picture-output stage's "where can I write?" step. The stage is the last in the chain: it takes pictures from the
   decoded-picture store and nothing writes into it through this call, so asking is a mistake: it records error
   0xFF000701 (part 0x00, the movie decoder; check 0x0701, this stage's first) and gives that code back. The decoder can
   call it through the stage's table of steps.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FC40 (the same bytes as this function, under the donor's name)
int SFVOM_GetWrite(SfdHandle *handle, void *transfer) {
    return SFLIB_SetErr(handle, 0xFF000701);
}

/* The picture-output stage's "I have written this much" step. Nothing writes into this stage through it (it is the last
   in the chain), so the call is a mistake: it records error 0xFF000701 (part 0x00, the movie decoder) and gives that
   code back. The decoder can call it through the stage's table of steps.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FC18 (the same bytes as this function, under the donor's name)
int SFVOM_AddWrite(SfdHandle *handle, int parameter, int value) {
    return SFLIB_SetErr(handle, 0xFF000701);
}

/* The picture-output stage's "jump" step (to another place in the movie). The stage has nothing to move. Out: always 0.
   The decoder calls it through the stage's table of steps.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FB54 (the same bytes as this function, under the donor's name)
int SFVOM_Seek(SfdHandle *handle, int parameter, int value) {
    return 0;
}
