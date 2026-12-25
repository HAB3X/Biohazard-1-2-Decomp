// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfaoap_0_SFAOAP_Finish_f2.c */
/* CRI movie player (Sofdec), File 2 only: an empty step of one of its parts.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

/* File 2's copy of the "Finish" step of the movie decoder's sound output stage (a stage: one part in the decoder's
   chain, such as the file reader, the splitter, the picture decoder or the sound output). SFTRN_Finish calls step 1 of
   every stage once, when SFD_Finish shuts the movie library down; this stage has nothing to do then. Out: always 0
   (done).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_0045A998.c sceNetGlueThreadInit (an empty function with the same bytes)
int SFAOAP_Finish(void) {
    return 0;
}
