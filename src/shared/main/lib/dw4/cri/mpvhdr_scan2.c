// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvhdr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/mpv_ob.h" /* Outbreak's layout */
#include "dw4/cri/mpv.h"
#include "dw4/cri/mpvbits.h"
#include "dw4/string.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/sj.h"
#include "dw4/stdlib.h"

// src: DW4 src/cri/mpvhdr.c MPV_SetPicUsrBuf
void MPV_SetPicUsrBuf(MpvHn *mpv, char *buf, int size)  {
    M2vPicUsr *usr = &mpv->picusr;

    usr->buf = buf;
    usr->size = size;
    usr->len = 0;
}
