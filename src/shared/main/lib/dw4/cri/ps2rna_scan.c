// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/ps2rna.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sj.h"
#include "dw4/cri/ps2rna.h"
#include "dw4/cri/dtx.h"
#include "dw4/cri/dtr.h"
#include "dw4/cri/cricfg.h"
#include "dw4/cri/adxmsg.h"
#include "dw4/string.h"
#include "dw4/sony/sifdev.h"

// src: DW4 src/cri/ps2rna.c PS2RNA_Flush
void PS2RNA_Flush(void)  {
}
