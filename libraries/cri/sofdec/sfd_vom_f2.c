// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfd_vom_f2.c */
/* CRI Sofdec video output (SFVOM): the calls that have little or nothing to do.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfd_vom.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define SFVOM_AddWrite func_00178BF8
#define SFVOM_GetWrite func_00178BD8
#define SFVOM_Pause func_00178BD0
#define SFVOM_Seek func_00178CB0
#define SFVOM_Start func_00178BC0
#define SFVOM_Stop func_00178BC8

typedef struct SfdHandle SfdHandle;

int SFLIB_SetErr(SfdHandle *handle, int code);

/* The picture-output stage's "start": nothing to do. Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FC78 (the same bytes as this function, under the donor's name)
int SFVOM_Start(SfdHandle *handle) {
    return 0;
}

/* The picture-output stage's "stop": nothing to do. Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FC70 (the same bytes as this function, under the donor's name)
int SFVOM_Stop(SfdHandle *handle) {
    return 0;
}

/* The picture-output stage's "pause": nothing to do. Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FC68 (the same bytes as this function, under the donor's name)
int SFVOM_Pause(SfdHandle *handle, int state) {
    return 0;
}

/* The picture-output stage cannot be written to through this call; it reports an error.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FC40 (the same bytes as this function, under the donor's name)
int SFVOM_GetWrite(SfdHandle *handle, void *transfer) {
    return SFLIB_SetErr(handle, 0xFF000701);
}

/* The picture-output stage cannot be written to through this call; it reports an error.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FC18 (the same bytes as this function, under the donor's name)
int SFVOM_AddWrite(SfdHandle *handle, int parameter, int value) {
    return SFLIB_SetErr(handle, 0xFF000701);
}

/* The picture-output stage's "jump": nothing to do. Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FB54 (the same bytes as this function, under the donor's name)
int SFVOM_Seek(SfdHandle *handle, int parameter, int value) {
    return 0;
}
