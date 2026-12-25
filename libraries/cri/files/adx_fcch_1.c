// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > adx_fcch_1.c */
/* Source: decompiled for this project from the game's code; no donor.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* CRI: htCiSetFileSystem64 passes both arguments on to SRD. */

void SRD_SetFilesystem64(void *a, int b);

/* Passes the switch for big files (files over 2 gigabytes, whose positions need numbers in two parts) on to the disc
   reader (SRD_SetFilesystem64). In: `a`, `b`, passed on unchanged; what they hold is not known yet. The sound library's
   set-up for the developer's computer (ADXPS2_SetupHostFs) calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void htCiSetFileSystem64(void *a, int b) {
    SRD_SetFilesystem64(a, b);
}
