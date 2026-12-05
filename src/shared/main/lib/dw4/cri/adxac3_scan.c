// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxac3.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/adxb_ob.h" /* Outbreak's layout */
#include "dw4/cri/adxb.h"
#include "dw4/cri/sj.h"

/* The AC-3 sync word 0x0B77, in either byte order, at the start or 16 bytes in. */
// src: DW4 src/cri/adxac3.c ADXB_CheckAc3
int ADXB_CheckAc3(unsigned char *hdr)  {
    if (hdr[0] == 0x0b && hdr[1] == 0x77) {
        return 1;
    }
    if (hdr[16] == 0x0b && hdr[17] == 0x77) { /* Outbreak's knows no swapped bytes */
        return 1;
    }
    return 0;
}
