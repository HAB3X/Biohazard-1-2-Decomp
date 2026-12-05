// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

void sfsee_ExecFinAnaly(SfdPly *hn);

int sfsee_GetInSjReadTot(char *ctx);

int sfsee_UpdateEByteRate(SfdPly *hn);

// src: DW4 src/cri/sfdrec.c sfsee_ExecFinAnaly
void sfsee_ExecFinAnaly(SfdPly *hn)  {
    SfdTimeRec *rec = &hn->tim.tot;
    SfdRecSub *settings = &hn->see.sub;
    SfdRec *s = hn->see.rec;
    int changed, base, t;
    if (SFCON_IsEndcodeSkip(hn) == 0) {
    changed = 0;
    if (s->default_value <= 0) {
        base = 0;
        if (settings->time != -3) base = s->seekpos;
        if (base >= 0) {
            t = sfsee_GetInSjReadTot((char *)hn);
            if (t != -1) {
                changed = 1;
                s->default_value = base + t;
            }
        }
    }
    if (s->default_divisor <= 0 && rec->time > 0) {
        s->default_divisor = rec->time;
        changed = 1;
        s->default_scale = rec->unit;
    }
    if (changed) sfsee_UpdateEByteRate(hn);
    }
}

int sfsee_GetInSjReadTot(char *ctx);

int sfsee_UpdateEByteRate(SfdPly *hn);
