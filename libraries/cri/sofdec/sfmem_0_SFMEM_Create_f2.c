// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfmem_0_SFMEM_Create_f2.c */
/* CRI movie player (Sofdec), File 2 only: an empty step of one of its parts.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

/* File 2's copy of SFMEM_Create: step 3 ("Create", make the stage for a new movie player) of stage 0, the movie's input
   from memory. Here it does nothing and answers 0 (done).
   Runs when the game sets up a movie player, before each movie (sfply_TrCreate).
   Name: File 1's name for the same function at the same place in the stage's table of steps (in File 1 it is CRI's
   name, from Monster Hunter's symbol list). The // src line credits only the code: an empty function of another game
   with the same bytes.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_0045A998.c sceNetGlueThreadInit (an empty function with the same bytes)
int SFMEM_Create(void) {
    return 0;
}
