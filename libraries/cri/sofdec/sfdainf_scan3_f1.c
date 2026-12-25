// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > sfdainf_scan3_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdainf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

/* The extra-output stage's "Finish" step. It has nothing to do. Out: always 0. SFTRN_Finish calls step 1 of every stage
   once, when the movie library shuts down.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfdainf.c SFUO_Finish
int SFUO_Finish(void)  {
    return 0;
}

/* The extra-output stage's "pause" step. It has nothing to pause. Out: always 0. The decoder calls it through the
   stage's table of steps when a movie is paused or carries on.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfdainf.c SFUO_Pause
int SFUO_Pause(void)  {
    return 0;
}

/* The extra-output stage's "jump" step (to another place in the movie). It has nothing to move. Out: always 0. The
   decoder calls it through the stage's table of steps.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfdainf.c SFUO_Seek
int SFUO_Seek(void)  {
    return 0;
}
