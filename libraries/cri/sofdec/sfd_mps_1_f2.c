// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfd_mps_1_f2.c */
/* CRI Sofdec stream splitter and video part: ending, running and an unused call.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfd_mps.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define SFMPS_AddRead func_0016B6E8
#define SFMPS_Finish func_00169DD8
#define SFMPV_ExecServer func_0016BFF0

typedef struct SfdHandle SfdHandle;

void MPS_Finish(void);
int sfmpv_ExecServerSub(SfdHandle *handle);
int SFLIB_SetErr(SfdHandle *handle, int code);

/* Shuts the splitter's file-format library down. Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_26684 (the same bytes as this function, under the donor's name)
int SFMPS_Finish(void) {
    MPS_Finish();
    return 0;
}

/* Does one round of work for the picture-decoding stage.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_26664 (the same bytes as this function, under the donor's name)
int SFMPV_ExecServer(SfdHandle *handle) {
    return sfmpv_ExecServerSub(handle);
}

/* The splitter has no output of its own to read from; it reports an error.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_2500C (the same bytes as this function, under the donor's name)
int SFMPS_AddRead(SfdHandle *handle, int parameter, int value) {
    return SFLIB_SetErr(handle, 0xFF000D0B);
}
