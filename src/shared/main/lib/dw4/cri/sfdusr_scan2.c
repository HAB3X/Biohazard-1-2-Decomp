// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdusr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define SFTRN_SetTermFlg Sofdec_set_component_cached_status_word_four_candidate
#ifdef VERSION_F2   /* File 2's names for these */
#define Sofdec_set_component_cached_status_word_four_candidate func_00177920
#endif
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

void sfaoap_ChkTermFlg(SfdPly *h);

// src: DW4 src/cri/sfdusr.c sfaoap_ChkTermFlg
void sfaoap_ChkTermFlg(SfdPly *h)  {
    if (SFTRN_GetTermFlg(h, 7) != 1 && SFBUF_GetTermFlg(h, h->trn[7].bufIn) == 1) {
        SFTRN_SetTermFlg(h, 7, 1);
    }
}

void sfaoap_InitInf(void *inf);

int Sofdec_publish_audio_child_interface_pointer_under_property6_candidate(char *sfd) {
    if (SFSET_GetCond(sfd, 6) == 0) {
        return 0;
    }
    *(char **)(sfd + 0x1C84) = sfd + 0x2A5C;
    sfaoap_InitInf(sfd + 0x2A5C);
    return 0;
}
