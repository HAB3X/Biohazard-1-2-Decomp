// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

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

int sfmpv_ExecServerSub(SfdPly *player);

void sfmpv_SetCondY16(SfdPly *player);

int sfmpv_GetTermDst(SfdPly *player);

void sfmpv_ChkPrepFlg(SfdPly *player);

void sfmpv_ChkTermFlg(SfdPly *player);

int sfmpv_DecodeSomePic(SfdPly *player);

// src: DW4 src/cri/sfmpv.c sfmpv_ExecServerSub
int sfmpv_ExecServerSub(SfdPly *player)  {
    int status;
    int result;
    result = SFSET_GetCond(player, 5);
    if (result != 0) {
        if (sfmpv_GetTermDst(player) == 1) {
            return 0;
        }
        sfmpv_SetCondY16(player); /* Outbreak's decodes no user header here */
        status = sfmpv_DecodeSomePic(player);
        sfmpv_ChkPrepFlg(player);
        sfmpv_ChkTermFlg(player);
        result = status;
        return result;
    }
    return result;
}

void sfmpv_SetCondY16(SfdPly *player);

int sfmpv_GetTermDst(SfdPly *player);

void sfmpv_ChkPrepFlg(SfdPly *player);

void sfmpv_ChkTermFlg(SfdPly *player);

int sfmpv_DecodeSomePic(SfdPly *player);
