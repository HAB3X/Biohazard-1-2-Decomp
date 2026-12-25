// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxf_0_ADXF_LoadPartitionFmgLongNw_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#define adxf_ldptnw_work D_001EF7C0
#include "cri/cri_adxf.h"

extern char adxf_ldptnw_work[8528];

#define ADXF_LDPTNW_TMPBUF ((void *)((int)&adxf_ldptnw_work[144] & ~0x3F))

/* Starts loading an AFS archive's table of contents in the layout with 32-bit lengths, without waiting, using the
   library's shared work memory. The game calls it at start-up for the NETBIO files (load_netbio_partitions), so their
   tables are in the layout with 32-bit lengths. Its name and its work do not agree (File 2's ADXF_LoadPartitionNw loads
   the usual layout) because the name was an early guess, given before CRI's own name for this code was known.
   Name: an early guess from how the game calls it. Monster Hunter's symbol table names File 2's copy of this code
   ADXF_LoadPartitionFmgLongNw (CRI's own name), which fits what it does.
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_LoadPartitionFmgLongNw (the same bytes as this function, under the donor's name)
int ADXF_LoadPartitionNw(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo)  {
    return ADXF_LoadPtFmgLongNwEx(ptid, fname, dir, ptinfo, ADXF_LDPTNW_TMPBUF, 0x800);
}
