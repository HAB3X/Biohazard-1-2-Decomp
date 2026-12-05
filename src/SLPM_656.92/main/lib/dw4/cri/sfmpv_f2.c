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

typedef enum SfdDelim {
    SFD_DLM_SLICE = 0x02,
    SFD_DLM_PIC = 0x04,
    SFD_DLM_GOP = 0x08,
    SFD_DLM_SEQ = 0x40,
    SFD_DLM_END = 0x80
} SfdDelim;

char *sfmpv_SearchDelim(SfdBufStat *ring, int mask, SfdDelim *code);

int sfmpv_NeedSafeDlmRefresh(SfdBufStat *ring, SfdDelim code, char *dlm);

/* Whether the delimiter the ring remembers is no longer a safe next start code (1) or still is (0). */
// src: DW4 src/cri/sfmpv.c sfmpv_NeedSafeDlmRefresh
int sfmpv_NeedSafeDlmRefresh(SfdBufStat *ring, SfdDelim code, char *dlm)  {
    char tmp[4];
    int n;
    char *p;

    if (dlm == 0)
        return 1;
    if (dlm == ring->ck0.data) /* Outbreak's has no near-start test */
        return 1;
    if (dlm >= ring->ck0.data && dlm < ring->ck0.data + ring->ck0.len) {
        n = dlm + 4 - (ring->ck0.data + ring->ck0.len);
        if (n > 0) {
            if (n > ring->ck1.len)
                return 1;
            memcpy(tmp, dlm, 4 - n);
            memcpy(tmp + 4 - n, ring->ck1.data, n);
        } else {
            memcpy(tmp, dlm, 4);
        }
    } else if (dlm >= ring->ck1.data && dlm < ring->ck1.data + ring->ck1.len) {
        n = dlm + 4 - (ring->ck1.data + ring->ck1.len);
        if (n > 0)
            return 1;
        memcpy(tmp, dlm, 4);
    } else {
        return 1;
    }
    switch ((unsigned int)MPV_CheckDelim((unsigned char *)tmp)) {
    case SFD_DLM_SEQ:
    case SFD_DLM_END:
        break;
    case SFD_DLM_GOP:
        if ((code & SFD_DLM_SEQ) == 0)
            break;
        p = sfmpv_SearchDelim(ring, SFD_DLM_GOP, &code);
        if (p == 0 || p == dlm)
            return 1;
        break;
    case SFD_DLM_PIC:
        if ((code & (SFD_DLM_SEQ | SFD_DLM_GOP)) == 0)
            break;
        p = sfmpv_SearchDelim(ring, SFD_DLM_PIC, &code);
        if (p == 0 || p == dlm)
            return 1;
        break;
    default:
        return 1;
    }
    return 0;
}

char *sfmpv_SearchDelim(SfdBufStat *ring, int mask, SfdDelim *code);
