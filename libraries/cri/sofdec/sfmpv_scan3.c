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
   record, once. The rate is the header's rate times 50 (the MPEG format counts it in steps of 50 bytes a second), with
   a unit of 1; a rate of 0x3FFFF (all of its 18 bits set) is "not given" and stored as 0. With no jump record, which
   neither game gives, it does nothing.
   Runs once, as a movie's first picture is read (sfmpv_FirstPicAtr).
   Name: CRI's, from Digimon World 4's decomp.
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
   Runs as a movie's first picture is read and after a jump (sfmpv_SetMpvHd, sfmpv_ReprocessShc).
   Name: CRI's, from Digimon World 4's decomp.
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
