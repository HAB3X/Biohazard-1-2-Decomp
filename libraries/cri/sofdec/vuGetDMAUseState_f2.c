// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > vuGetDMAUseState_f2.c */
/* CRI's picture converter (part of the movie library), File 2 only: one tiny function. The file keeps the name it was
   first given (from a Syphon Filter function with the same bytes) until files are renamed.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

extern int sfxcnv_forcesplit;

/* Gives the picture converter's "always handle the two half-images apart" switch.
   Name: worked out from where it sits: File 1's SFX_GetForceSplit (from Digimon World 4's decomp) has the same code,
   and this one is 0x80 bytes earlier, like the rest of this library in File 2. Nothing in the game calls it.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/medius/medius_107.c vuGetDMAUseState (an unrelated function with the same bytes)
int SFX_GetForceSplit(void) { return sfxcnv_forcesplit; }
