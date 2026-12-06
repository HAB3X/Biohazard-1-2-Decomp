// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define SFBUF_GetTermFlg func_00167A40
#ifdef VERSION_F2   /* File 2's names for these */
#define func_00167A40 SFBUF_GetTermFlg
#endif
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/mpv.h"
#include "dw4/string.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/stddef.h"
#include "dw4/cri/sfd.h"

int sfmpv_GetTermDst(SfdPly *player);

int sfmpv_GetTermSrc(SfdPly *player);

// src: DW4 src/cri/sfmpv.c sfmpv_GetTermDst
int sfmpv_GetTermDst(SfdPly *player)  {
    return SFBUF_GetTermFlg(player, player->trn[2].bufOut[0]);
}

// src: DW4 src/cri/sfmpv.c sfmpv_GetTermSrc
int sfmpv_GetTermSrc(SfdPly *player)  {
    return SFBUF_GetTermFlg(player, player->trn[2].bufIn);
}
