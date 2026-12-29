// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_pflt_destroy.c */
/* CRI ADX encoder: giving a prediction filter back.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxenc.h"
#include "cri/string_2.h"

/* Frees a guess-and-difference worker. */
// src: DW4 src/cri/adxenc.c pflt_destroy
void pflt_destroy(PredictFilt *entry) {
    if (entry != 0) {
        entry->used = 0;
        memset(entry, 0, sizeof(PredictFilt));
    }
}
