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

int MEM_Copy(void *dst, void *src, int n);

void sfmpv_SetMpvHd(SfdPly *player, int pts, SfdSjChunk *chunk);

SfdRecVideo *sfmpv_GetHd(SfdPly *player);

// src: DW4 src/cri/sfmpv.c sfmpv_SetMpvHd
void sfmpv_SetMpvHd(SfdPly *player, int pts, SfdSjChunk *chunk)  {
    SfdRecVideo *picture;
    SfdUserData *user;
    int len;
    SfdTim *timer;
    picture = sfmpv_GetHd(player);
    if (picture == 0 || picture->valid != 0)
        return;
    len = chunk->len;
    user = &picture->user;
    if (len > 512)
        len = 512;
    timer = &player->tim;
    user->size = len;
    MEM_Copy(user->data, chunk->data, len);
    if (pts == 0x3FFFF) {
        picture->time = 0;
        picture->unit = 0;
    } else {
        picture->unit = 1;
        picture->time = pts * 50;
    }
    picture->stamp = timer->state;
    picture->valid = 1;
}

// src: DW4 src/cri/sfmpv.c sfmpv_GetHd
SfdRecVideo *sfmpv_GetHd(SfdPly *player)  {
    SfdRec *work = player->see.rec;
    SfdMpv *mpv = player->trn[2].hn.mpv;
    if (work == 0) {
        return 0;
    }
    if (mpv->nconcat > 0) {
        return 0;
    }
    return &work->video;
}
