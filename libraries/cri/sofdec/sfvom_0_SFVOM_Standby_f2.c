// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfvom_0_SFVOM_Standby_f2.c */
/* CRI movie player (Sofdec), File 2 only: an empty step of one of its parts.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

/* File 2's copy of SFVOM_Standby: the "Standby" step of the movie player's picture output (in other parts this step
   gets a record ready to play). Here it does nothing and answers 0 (done). The movie player reaches it only through the
   part's table of steps; no code calls it by name.
   Name: CRI's, from Monster Hunter's symbol list, which names File 1's copy (at 0x00178C38 in File 1's program; File
   2's sits 0x80 bytes earlier). The src line below names a Syphon Filter function only because that one is also empty:
   the same bytes.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_0045A998.c sceNetGlueThreadInit (an empty function with the same bytes)
int SFVOM_Standby(void) {
    return 0;
}
