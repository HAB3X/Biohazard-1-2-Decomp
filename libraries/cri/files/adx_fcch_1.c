// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > adx_fcch_1.c */
/* Source: decompiled for this project from the game's code; no donor.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* CRI: htCiSetFileSystem64 passes both arguments on to SRD. */

void SRD_SetFilesystem64(void *a, int b);

/* Passes the setting for 64-bit file positions on to the disc reader.
   Games: Both games.
   Versions: Japanese. */
void htCiSetFileSystem64(void *a, int b) {
    SRD_SetFilesystem64(a, b);
}
