// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfd_mps_1_f2.c */
/* CRI Sofdec stream splitter and video part: ending, running and an unused call.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfd_mps.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef struct SfdHandle SfdHandle;

void MPS_Finish(void);
int sfmpv_ExecServerSub(SfdHandle *handle);
int SFLIB_SetErr(SfdHandle *handle, int code);

/* The splitter stage's "Finish" step. It has nothing to do. Out: always 0. SFTRN_Finish calls step 1 of every stage
   once, when the movie library shuts down.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_26684 (the same bytes as this function, under the donor's name)
int SFMPS_Finish(void) {
    MPS_Finish();
    return 0;
}

/* The picture-decoding stage's round (its share of the decoder's regular work): decodes what it can
   (sfmpv_ExecServerSub). Out: what that gives back. The decoder calls it through the stage's table of steps on each
   round while a movie plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_26664 (the same bytes as this function, under the donor's name)
int SFMPV_ExecServer(SfdHandle *handle) {
    return sfmpv_ExecServerSub(handle);
}

/* The splitter's "I have read this much" step. The splitter hands its data straight to its outputs, so nothing reads
   from it through this call; asking is a mistake: it records error 0xFF000D0B (part 0x00, the movie decoder; check
   0x0D0B, one of the splitter's) and gives that code back. The decoder can call it through the stage's table of steps.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_2500C (the same bytes as this function, under the donor's name)
int SFMPS_AddRead(SfdHandle *handle, int parameter, int value) {
    return SFLIB_SetErr(handle, 0xFF000D0B);
}
