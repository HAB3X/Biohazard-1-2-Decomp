// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > sfx_1_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#define SUD_AnalyExtFlag SUD_AnalyTypeCcs
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/sud.h"

/* Says whether the present picture's extra data carries the "C" mark, which asks for colour correction (CRI's name for
   the mark is CCS; what the correction changes is not known yet).
   Name: CRI's, from Monster Hunter's symbol list. The movie player asks it for each picture while a movie plays
   (MWSFSFX_IsFrmCcs).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_GetExtFlag (the same bytes as this function, under the donor's name)
int SFX_GetTypeCcs(SfxHn *hn)  {
    /* Code note: both words are read from one place, as the original program does. */
    int *sud = hn->sud;
    return SUD_AnalyExtFlag((char *)sud[0], sud[1]);
}
