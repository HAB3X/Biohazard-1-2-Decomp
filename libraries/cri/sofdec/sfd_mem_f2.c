// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfd_mem_f2.c */
/* CRI Sofdec input from memory (SFMEM): the calls that have little or nothing to do.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfd_mem.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef struct SfdHandle SfdHandle;

int SFLIB_SetErr(SfdHandle *handle, int code);

/* The memory-input stage's "free" step. The stage keeps nothing of its own to free. Out: always 0. The decoder calls it
   through the stage's table of steps when a movie player is freed.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24E48 (the same bytes as this function, under the donor's name)
int SFMEM_Destroy(SfdHandle *handle) {
    return 0;
}

/* The memory-input stage's "standby" step. The stage has nothing to get ready. Out: always 0. The decoder calls it
   through the stage's table of steps when a movie is put on standby.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24E40 (the same bytes as this function, under the donor's name)
int SFMEM_Standby(SfdHandle *handle) {
    return 0;
}

/* The memory-input stage's "start" step. The stage has nothing to start. Out: always 0. The decoder calls it through
   the stage's table of steps when a movie starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24E38 (the same bytes as this function, under the donor's name)
int SFMEM_Start(SfdHandle *handle) {
    return 0;
}

/* The memory-input stage's "stop" step. The stage has nothing to stop. Out: always 0. The decoder calls it through the
   stage's table of steps when a movie stops.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24E30 (the same bytes as this function, under the donor's name)
int SFMEM_Stop(SfdHandle *handle) {
    return 0;
}

/* The memory-input stage's "pause" step. The stage has nothing to pause. Out: always 0. The decoder calls it through
   the stage's table of steps when a movie is paused or carries on.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24E28 (the same bytes as this function, under the donor's name)
int SFMEM_Pause(SfdHandle *handle, int state) {
    return 0;
}

/* The memory-input stage's "I have read this much" step. Nothing reads from this stage through it (the stage hands its
   data on through its ring area), so the call is a mistake: it records error 0xFF000501 (part 0x00, the movie decoder;
   check 0x0501) and gives that code back. The decoder can call it through the stage's table of steps.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24D80 (the same bytes as this function, under the donor's name)
int SFMEM_AddRead(SfdHandle *handle, int parameter, int value) {
    return SFLIB_SetErr(handle, 0xFF000501);
}

/* The memory-input stage's "jump" step (to another place in the movie). The stage cannot jump, so nothing happens. Out:
   always 0. The decoder calls it through the stage's table of steps.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24D78 (the same bytes as this function, under the donor's name)
int SFMEM_Seek(SfdHandle *handle, int parameter, int value) {
    return 0;
}
