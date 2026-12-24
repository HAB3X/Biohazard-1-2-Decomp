// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > vuGetDMAUseState_f2.c */
/* main: Sony and C runtime library code (medius).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define vuGetDMAUseState func_0017CEF8

extern int sfxcnv_forcesplit;

/* Gives the picture converter's "always handle the two half-images apart" switch. The name here is a guess from
   another library and does not fit; by its place in the program this is the movie library's SFX_GetForceSplit.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/medius/medius_107.c vuGetDMAUseState
int vuGetDMAUseState(void) { return sfxcnv_forcesplit; }
