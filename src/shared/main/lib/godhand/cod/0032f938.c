// cc: ee-gcc2.96 -O2 -G0
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/0032f938.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "godhand/criStm.h"
#include "godhand/sync.h"
#include "godhand/globals.h"

// src: GODHAND src/cod/0032f938.c QueryIntrContext
unsigned int QueryIntrContext(void)  {
    unsigned int status;
    GH_MFC0_STATUS(status);
    return !(status & 1);
}
