// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adx_bahx_2.c */
/* From Shadow the Hedgehog's GameCube decomp (dev-camo/shadow-decomp, used with the owner's permission, PERMISSIONS.md
   round 3): its CRI C, recompiled for the PS2: src/CRI/adx_bahx.c. The functions below compile to the same bytes as
   Outbreak's. Their names stay in the code; the block below gives each one the Outbreak name of its address (a ported
   function the donor names by address takes Outbreak's name in the text). Everything else of the file is a declaration
   here. Words used here: the decoder (unpacker) turns packed sound data back into sound values; AHX and AC-3 are two
   other ways of packing sound (AHX mostly for speech, AC-3 for surround sound). The words these comments use are
   explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define ahxexecfunc D_001EDCB4
#ifdef VERSION_F2   /* File 2's names for these */
#define D_001EDCB4 ahxexecfunc
#endif
#include "cri/adx_b.h"

extern void (*ahxexecfunc)(ADXB adxb);

/* Does one round of unpacking AHX speech, through the AHX function the game stored. ADXB_ExecHndl runs it on each
   round of the sound library's work while an AHX sound plays.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in adx_bahx_f2.c.
   Versions: Japanese. */
// src: SHADOWCRI src/CRI/adx_bahx.c ADXB_ExecOneAhx
void ADXB_ExecOneAhx(ADXB adxb)  {
    ahxexecfunc(adxb);
}
