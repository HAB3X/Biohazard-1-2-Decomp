// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_LoadPartitionFromAfsFmgLongNw.c */
/* CRI ADXF: loading the list of an archive inside another one.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define ADXF_LoadPartitionFromAfsFmgLongNw ADXF_LoadPtFromAfsNw
#define adxf_ldptnw_work D_001EF7C0
#include "cri/cri_adxf.h"

#define ADXF_LDPTNW_TMPBUF ((void *)((int)&adxf_ldptnw_work[144] & ~0x3F))

extern char adxf_ldptnw_work[8528];

/* Starts loading the table of contents of an archive that is itself a file inside another archive, in the layout
   with 32-bit lengths, without waiting.
   Games: Both games; File 2 also has its own copy in adxf_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_LoadPartitionFromAfsFmgLongNw
int ADXF_LoadPartitionFromAfsFmgLongNw(int ptid, int afsid, int flid, AdxfPtInfo *ptinfo) {
    return ADXF_LoadPtFromAfsFmgLongNwEx(ptid, afsid, flid, ptinfo, ADXF_LDPTNW_TMPBUF, 0x800);
}
