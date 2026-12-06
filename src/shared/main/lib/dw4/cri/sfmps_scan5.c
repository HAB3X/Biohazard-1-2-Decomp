// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define sfmps_Demux sfmps_DecodeSomeUnit
#include "dw4/cri/mps_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/mcp.h"
#include "dw4/cri/sfd.h"

extern enum {
    SFD_STAT_PLAYING = 2
};

int sfmps_ExecServerSub(SfdPly *hn);

int sfmps_RingGetRead(SfdPly *hn, unsigned char **addr, int *len, int limit, int *avail);
int sfmps_DecodeOneUnit(SfdPly *hn, unsigned char *addr, int len, int *used, int avail);
int sfmps_Demux(SfdPly *hn);

int sfmps_RingAddRead(SfdPly *hn, int len);

int sfmps_GetTermDst(SfdPly *hn);

void sfmps_ProcPrep(SfdPly *hn);

void sfmps_ChkPrepFlg(SfdPly *hn);

void sfmps_AdjustAvPlay(SfdPly *hn);

void sfmps_GetStmNum(SfdPly *hn, int *audio, int *video);

void sfmps_SetMvInf(SfdPly *hn);

void sfmps_UpdateOther(SfdPly *hn);

/* Demultiplexes the program stream a unit at a time until the input runs dry or a unit fails. */
// src: DW4 src/cri/sfmps.c sfmps_Demux
int sfmps_Demux(SfdPly *hn) {
    int ret = 0;
    int total = 0;
    int limit = hn->cre.unit;
    unsigned char *addr;
    int len;
    int avail;
    int used;

    while (total < 0x7FFFFFFF) {
        ret = sfmps_RingGetRead(hn, &addr, &len, limit, &avail);
        if (ret != 0) {
            break;
        }
        ret = sfmps_DecodeOneUnit(hn, addr, len, &used, avail);
        if (ret != 0 || used == 0) {
            break;
        }
        ret = sfmps_RingAddRead(hn, used);
        if (ret != 0) {
            break;
        }
        total += used;
    }
    return ret;
}

// src: DW4 src/cri/sfmps.c sfmps_ExecServerSub
int sfmps_ExecServerSub(SfdPly *hn)  {
    int ret;

    if (sfmps_GetTermDst(hn) == 1) {
        return 0;
    }
    ret = sfmps_Demux(hn); /* Outbreak's sets no system header callback here */
    if (hn->stat == SFD_STAT_PLAYING) {
        sfmps_ProcPrep(hn);
    }
    return ret;
}

int sfmps_Demux(SfdPly *hn);

/* matching construct: hand search — declared int with no return statement, and the call wrapped in a
 * do-while(0) block, which keeps it from being a tail call */
// src: DW4 src/cri/sfmps.c sfmps_RingAddRead
int sfmps_RingAddRead(SfdPly *hn, int len)  {
    do {
        SFBUF_RingAddRead(hn, hn->trn[1].bufIn, len);
    } while (0);
}

int sfmps_GetTermDst(SfdPly *hn);

// src: DW4 src/cri/sfmps.c sfmps_ProcPrep
void sfmps_ProcPrep(SfdPly *hn)  {
    int audio;
    int video;

    sfmps_GetStmNum(hn, &audio, &video);
    sfmps_ChkPrepFlg(hn);
    sfmps_SetMvInf(hn);
    sfmps_AdjustAvPlay(hn); /* Outbreak's keeps no picture record */
    sfmps_UpdateOther(hn);
}

void sfmps_ChkPrepFlg(SfdPly *hn);

void sfmps_AdjustAvPlay(SfdPly *hn);

void sfmps_GetStmNum(SfdPly *hn, int *audio, int *video);

void sfmps_SetMvInf(SfdPly *hn);

void sfmps_UpdateOther(SfdPly *hn);
