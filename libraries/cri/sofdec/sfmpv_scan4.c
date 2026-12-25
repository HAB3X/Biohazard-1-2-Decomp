// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpv_scan4.c */
/* CRI Sofdec video: seeking.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfmpv_ReprocessShc(SfdPly *player, SfdMpv *mpv, int *ok);

/* The picture stage's part of a jump (step 13 of its table): reads the kept picture-track header again, sets the trust
   state to 2 (the first pictures may be built on pictures before the jump, see sfmpv_UpdateDefect), and sets the marks
   decoding may begin at: kind 192 (sequence start or end); or, when a header was kept and setting 48 is on, kind 200
   (also a group of pictures). Out: 0, or an error.
   Runs from SFD_Seek, which nothing in either game calls.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFMPV_Seek
int SFMPV_Seek(SfdPly *player) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    int flag[4];
    int status;
    status = sfmpv_ReprocessShc(player, mpv, flag);
    if (status != 0) {
        return status;
    }
    mpv->picstat = 2;
    if (flag[0] == 0 || SFSET_GetCond(player, 48) == 0) {
        mpv->dlmmask = 192;
    } else {
        mpv->dlmmask = 200;
    }
    return 0;
}
