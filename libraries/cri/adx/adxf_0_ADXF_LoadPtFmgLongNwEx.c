// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_LoadPtFmgLongNwEx.c */
/* CRI ADXF: loading an archive list in the FMG long form.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxf.h"

int adxf_LoadPtBothNw(int ptid, int afsid, int flid, const char *fname, void *dir, AdxfPtInfo *ptinfo,
                      void *tmpbuf, int tbsize, int fmglong);

/* Starts loading an AFS archive's table of contents in the layout with 32-bit lengths, with work memory the caller
   supplies.
   File 1's ADXF_LoadPartitionNw (adxf_0_ADXF_LoadPartitionFmgLongNw_f1.c) and File 2's ADXF_LoadPartitionFmgLongNw pass
   their work on to it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_LoadPtFmgLongNwEx
int ADXF_LoadPtFmgLongNwEx(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo, void *tmpbuf, int tbsize) {
    return adxf_LoadPtBothNw(ptid, 0, 0, fname, dir, ptinfo, tmpbuf, tbsize, 1);
}
