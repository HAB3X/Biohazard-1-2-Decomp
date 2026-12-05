// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2vhdec.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/m2v_ob.h" /* Outbreak's layout */
#include "dw4/cri/m2v.h"
#include "dw4/cri/mpv.h"
#include "dw4/string.h"
#include "dw4/cri/cri_adxt.h"

// src: DW4 src/cri/m2vhdec.c resetQuantiserMatrix
void resetQuantiserMatrix(Mpeg2Ext *h)  {
}
