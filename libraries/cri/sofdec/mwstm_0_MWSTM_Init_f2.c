// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > mwstm_0_MWSTM_Init_f2.c */
/* CRI movie player (Sofdec), File 2 only: an empty step of one of its parts.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

/* The movie file reader's "Init" step, File 2's copy (File 1 has its own at another place). In this version it has
   nothing to do. Out: always 0 (done). No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_0045A998.c sceNetGlueThreadInit (an empty function with the same bytes)
int MWSTM_Init(void) {
    return 0;
}
