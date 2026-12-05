// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxz.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfx_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfx.h"
#include "dw4/stdio.h"
#include "dw4/string.h"
#include "dw4/cri/sj.h"
#include "dw4/support/softfloat.h"

void sfxcnv_CnvFrmZcmn(SfxHn *hn, SfxFrame *frm, int zbit, int arg);

// src: DW4 src/cri/sfxz.c SFX_CnvFrmZ16
void SFX_CnvFrmZ16(SfxHn *hn, SfxFrame *frm, int arg)  {
    sfxcnv_CnvFrmZcmn(hn, frm, 16, arg); /* Outbreak's sets no Z bit count */
}

// src: DW4 src/cri/sfxz.c SFX_CnvFrmZ24
void SFX_CnvFrmZ24(SfxHn *hn, SfxFrame *frm, int arg)  {
    sfxcnv_CnvFrmZcmn(hn, frm, 24, arg); /* Outbreak's sets no Z bit count */
}

// src: DW4 src/cri/sfxz.c SFX_CnvFrmZ32
void SFX_CnvFrmZ32(SfxHn *hn, SfxFrame *frm, int arg)  {
    sfxcnv_CnvFrmZcmn(hn, frm, 32, arg); /* Outbreak's sets no Z bit count */
}

void sfxcnv_CnvFrmZcmn(SfxHn *hn, SfxFrame *frm, int zbit, int arg);
