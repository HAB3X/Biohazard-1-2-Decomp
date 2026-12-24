// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfd_mem_f2.c */
/* CRI Sofdec input from memory (SFMEM): the calls that have little or nothing to do.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfd_mem.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define SFMEM_AddRead func_00169C88
#define SFMEM_Destroy func_00169BF8
#define SFMEM_Pause func_00169C18
#define SFMEM_Seek func_00169CA8
#define SFMEM_Standby func_00169C00
#define SFMEM_Start func_00169C08
#define SFMEM_Stop func_00169C10

typedef struct SfdHandle SfdHandle;

int SFLIB_SetErr(SfdHandle *handle, int code);

/* The memory-input stage's "free": nothing to do. Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24E48 (the same bytes as this function, under the donor's name)
int SFMEM_Destroy(SfdHandle *handle) {
    return 0;
}

/* The memory-input stage's "standby": nothing to do. Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24E40 (the same bytes as this function, under the donor's name)
int SFMEM_Standby(SfdHandle *handle) {
    return 0;
}

/* The memory-input stage's "start": nothing to do. Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24E38 (the same bytes as this function, under the donor's name)
int SFMEM_Start(SfdHandle *handle) {
    return 0;
}

/* The memory-input stage's "stop": nothing to do. Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24E30 (the same bytes as this function, under the donor's name)
int SFMEM_Stop(SfdHandle *handle) {
    return 0;
}

/* The memory-input stage's "pause": nothing to do. Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24E28 (the same bytes as this function, under the donor's name)
int SFMEM_Pause(SfdHandle *handle, int state) {
    return 0;
}

/* The memory-input stage cannot be read from through this call; it reports an error.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24D80 (the same bytes as this function, under the donor's name)
int SFMEM_AddRead(SfdHandle *handle, int parameter, int value) {
    return SFLIB_SetErr(handle, 0xFF000501);
}

/* The memory-input stage's "jump": it cannot jump, so nothing happens. Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24D78 (the same bytes as this function, under the donor's name)
int SFMEM_Seek(SfdHandle *handle, int parameter, int value) {
    return 0;
}
