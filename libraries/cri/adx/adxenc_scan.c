// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_scan.c */
/* CRI ADX encoder (ADXSJE): starting the library.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/string_2.h"
#include "cri/adxenc.h"

extern AdxEnc adxsje_obj[8];

int ADXKEY_Init(void);

/* Starts the sound packers: the key part, and all 8 packer records cleared.
   ADXT_InsertHdrSfa calls it before it writes a movie sound track's header.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c ADXSJE_Init
void ADXSJE_Init(void) {
    ADXKEY_Init();
    memset(adxsje_obj, 0, sizeof(adxsje_obj));
}
