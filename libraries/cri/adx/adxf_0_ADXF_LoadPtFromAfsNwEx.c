// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_LoadPtFromAfsNwEx.c */
/* CRI ADXF: loading the list of an archive inside another one.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxf.h"

int adxf_LoadPtBothNw(int ptid, int afsid, int flid, const char *fname, void *dir, AdxfPtInfo *ptinfo,
                      void *tmpbuf, int tbsize, int fmglong);

/* Starts loading the table of contents of an archive inside another archive, with work memory the caller supplies.
   ADXF_LoadPartitionFromAfsNw passes its work on to it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_LoadPtFromAfsNwEx
int ADXF_LoadPtFromAfsNwEx(int ptid, int afsid, int flid, AdxfPtInfo *ptinfo, void *tmpbuf, int tbsize) {
    return adxf_LoadPtBothNw(ptid, afsid, flid, 0, 0, ptinfo, tmpbuf, tbsize, 0);
}
