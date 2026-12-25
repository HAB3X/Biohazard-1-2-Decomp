// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpv_0_sfmpv_ExecServerSub.c */
/* CRI Sofdec video: one server call.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfmpv_SetCondY16(SfdPly *player);
int sfmpv_GetTermDst(SfdPly *player);
void sfmpv_ChkPrepFlg(SfdPly *player);
void sfmpv_ChkTermFlg(SfdPly *player);
int sfmpv_DecodeSomePic(SfdPly *player);

/* One turn of the picture stage: sets the brightness adjustment, decodes what it can, and brings its "ready" and
   "finished" marks up to date. Nothing is done for a movie without pictures (setting 5 off), or once its output has
   finished.
   Runs over and over while a movie plays (SFMPV_ExecServer).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_ExecServerSub
int sfmpv_ExecServerSub(SfdPly *player) {
    int status;
    int result;
    result = SFSET_GetCond(player, 5);
    if (result != 0) {
        if (sfmpv_GetTermDst(player) == 1) {
            return 0;
        }
        sfmpv_SetCondY16(player);
        status = sfmpv_DecodeSomePic(player);
        sfmpv_ChkPrepFlg(player);
        sfmpv_ChkTermFlg(player);
        result = status;
    }
    return result;
}
