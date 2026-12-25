// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfx_alp_f2.c */
/* An empty function of CRI's ADX file streams (the part that reads sound files from the disc), between
   ADXSTM_SetReqRdSize and ADXSTM_GetFileLen. The file is named after F-Zero GX's decomp (fzero-gx-decomp, CC0), whose
   src/rel/movie_module/sfx_alp.c has an empty function with the same bytes.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

/* Does nothing. It sits in File 2's program between two functions of CRI's ADX file streams, so it is likely their
   ADXSTM_EntryErrFunc: Digimon World 4's decomp lists that function between those two. Nothing in the game calls it.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfx_alp.c fn_12_35EC (the same bytes as this function, under the donor's name)
void func_00130AF8(void) {
}
