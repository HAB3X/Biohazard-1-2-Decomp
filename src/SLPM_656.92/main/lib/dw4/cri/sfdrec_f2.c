// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define SFD_EntrySeek func_00174368
#define SFD_IsHeadAnalyEnd func_00174480
#define SFD_IsSeekAble func_00174808
#define SFD_SetByteRate func_00174D10
#define SFD_SetFileSize func_00174C18
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

void sfsee_IsHeadAnalyEnd(SfdRec *record, int *running);

void sfsee_IsSeekAble(SfdRec *record, int *ready);

int sfsee_UpdateEByteRate(SfdPly *hn);

// src: DW4 src/cri/sfdrec.c SFD_EntrySeek
int SFD_EntrySeek(void *sfd, SfdRec *rec)  {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        return sfd_ReportError(0, 0xFF000151);
    }
    h->see.rec = rec;
    return 0;
}

// src: DW4 src/cri/sfdrec.c SFD_IsHeadAnalyEnd
int SFD_IsHeadAnalyEnd(SfdPly *hn, int *running)  {
    *running = 0;
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000154);
    }
    sfsee_IsHeadAnalyEnd(hn->see.rec, running);
    return 0;
}

void sfsee_IsHeadAnalyEnd(SfdRec *record, int *running);

// src: DW4 src/cri/sfdrec.c SFD_IsSeekAble
int SFD_IsSeekAble(SfdPly *hn, int *ready)  {
    *ready = 0;
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000155);
    }
    sfsee_IsSeekAble(hn->see.rec, ready);
    return 0;
}

void sfsee_IsSeekAble(SfdRec *record, int *ready);

// src: DW4 src/cri/sfdrec.c SFD_SetFileSize
int SFD_SetFileSize(void *sfd, int value)  {
    SfdPly *hn = sfd;
    SfdRec *record;
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000159);
    }
    record = hn->see.rec;
    if (record == 0) {
        return 0;
    }
    record->fsize = value;
    sfsee_UpdateEByteRate(hn);
    return 0;
}

// src: DW4 src/cri/sfdrec.c SFD_SetByteRate
int SFD_SetByteRate(void *sfd, int value)  {
    SfdPly *hn = sfd;
    SfdRec *record;
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF00015B);
    }
    record = hn->see.rec;
    if (record == 0) {
        return 0;
    }
    record->byterate = value;
    sfsee_UpdateEByteRate(hn);
    return 0;
}

int sfsee_UpdateEByteRate(SfdPly *hn);
