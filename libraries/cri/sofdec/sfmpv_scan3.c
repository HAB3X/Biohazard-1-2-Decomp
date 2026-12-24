// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpv_scan3.c */
/* CRI Sofdec video: the sequence header in the seek record.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int MEM_Copy(void *dst, void *src, int n);
SfdRecVideo *sfmpv_GetHd(SfdPly *player);

/* Keeps the first picture-track header (up to 512 bytes), the pictures' data rate and the clock's state in the jump
   record, once.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_SetMpvHd
void sfmpv_SetMpvHd(SfdPly *player, int bitRate, SfdSjChunk *chunk) {
    SfdRecVideo *picture;
    SfdUserData *user;
    int len;
    SfdTim *timer;
    picture = sfmpv_GetHd(player);
    if (picture == 0 || picture->valid != 0) {
        return;
    }
    len = chunk->len;
    user = &picture->user;
    if (len > 512) {
        len = 512;
    }
    timer = &player->tim;
    user->size = len;
    MEM_Copy(user->data, chunk->data, len);
    if (bitRate == 0x3FFFF) {
        picture->time = 0;
        picture->unit = 0;
    } else {
        picture->unit = 1;
        picture->time = bitRate * 50;
    }
    picture->stamp = timer->state;
    picture->valid = 1;
}

/* Gives the picture part of the jump record; none when there is no jump record, or once another file has been joined
   on.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_GetHd
SfdRecVideo *sfmpv_GetHd(SfdPly *player) {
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
