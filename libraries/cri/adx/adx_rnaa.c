// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adx_rnaa.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/dol/adx/adx_rnaa.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define AXRNA_SetBitPerSmpl get_PS2RNA_sampling_frequency
#define AXRNA_SetOutPan get_PS2RNA_volume
#define AXRNA_SetOutVol get_PS2RNA_channel_pan
#ifdef VERSION_F2   /* File 2's names for these */
#define get_PS2RNA_sampling_frequency func_0013EDA0
#define get_PS2RNA_volume func_0013EDA8
#endif
#include "cri/types_3.h"

extern u32 AXRNA_SetBitPerSmpl(void);
extern u32 AXRNA_SetOutPan(void);
extern struct AXRNAHandle;
extern void AXRNA_SetOutVol(struct AXRNAHandle *, s32);

// ADXRNA_ClearBuf: empty in the released game (it only returns).

/* Does nothing in the released game. No function in the game calls it by name.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: FZERO src/dol/adx/adx_rnaa.c fn_8004ED80 (the same bytes as this function, under the donor's name)
void ADXRNA_ClearBuf(void) {
}

/* Calls AXRNA_SetBitPerSmpl and nothing else. The name says "get sampling rate"; the name and the code do not agree,
   and which is right is not known.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: FZERO src/dol/adx/adx_rnaa.c fn_8004EDA4 (the same bytes as this function, under the donor's name)
void ADXRNA_GetSfreq(void) {
    AXRNA_SetBitPerSmpl();
}

/* Calls AXRNA_SetOutPan and nothing else. The name says "get volume"; the name and the code do not agree, and which is
   right is not known.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: FZERO src/dol/adx/adx_rnaa.c fn_8004EDC4 (the same bytes as this function, under the donor's name)
void ADXRNA_GetOutVol(void) {
    AXRNA_SetOutPan();
}

/* Passes its two values on to AXRNA_SetOutVol and nothing else. The name says "get position"; the name and the code do
   not agree, and which is right is not known.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: FZERO src/dol/adx/adx_rnaa.c fn_8004EDE4 (the same bytes as this function, under the donor's name)
void ADXRNA_GetOutPan(struct AXRNAHandle *handle, s32 value) {
    AXRNA_SetOutVol(handle, value);
}
