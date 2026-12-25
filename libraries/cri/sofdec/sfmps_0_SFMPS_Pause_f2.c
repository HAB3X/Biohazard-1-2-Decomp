// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfmps_0_SFMPS_Pause_f2.c */
/* CRI movie player (Sofdec), File 2 only: an empty step of one of its parts.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

/* File 2's copy of SFMPS_Pause: step 8 ("Pause", pause or carry on) of stage 1, the splitter (it sorts a movie file
   into pictures and sound). Here it does nothing and answers 0 (done).
   Nothing calls this step of this stage: the library sends Standby, Start, Stop and Pause only to stage 7, the sound
   output.
   Name: File 1's name for the same function at the same place in the stage's table of steps (in File 1 it is CRI's
   name, from Monster Hunter's symbol list). The // src line credits only the code: an empty function of another game
   with the same bytes.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_0045A998.c sceNetGlueThreadInit (an empty function with the same bytes)
int SFMPS_Pause(void) {
    return 0;
}
