// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpv_scan6.c */
/* CRI Sofdec video: its set-up for a handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mpv_ob.h" /* Outbreak's layout */

int MPV_SetErrFunc(MpvHn *mpv, void (*fn)(SfdPly *player, int code), void *obj);
int sfmpv_InitInf(SfdPly *player, SfdMpv *mpv);
void sfmpv_ErrFn(SfdPly *player, int code);
int sfmpv_DestroySub(void *handle);

/* Makes the picture stage (step 3, "Create", of stage 2's table), when the movie has pictures (setting 5): sets its
   record up, makes Sony's picture decoder part and CRI's picture decoder, with the decoder's error function, and gives
   the picture decoder its starting settings. Out: 0, or CRI's error 0xFF000F0A (no decoder) or 0xFF000F0B (the error
   function could not be set).
   The picture decoder's settings, by number: 1 and 2 copy the movie decoder's settings 0 and 1; 3, 4 and 5 (brightness
   adjustment) start at 0; 6 is the picture memory layout; 7 is 0x7FFFFFFF (the largest number: no limit); 8 (the
   decoder's own callback function) and 9 start at 0.
   Runs when the game sets up a movie player (sfply_TrCreate).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFMPV_Create
int SFMPV_Create(SfdPly *player) {
    SfdMpv *mpv = &player->mpv;
    void *dec;
    int ret;
    ret = SFSET_GetCond(player, 5);
    if (ret == 0) {
        return ret;
    }
    player->trn[2].hn.mpv = mpv;
    ret = sfmpv_InitInf(player, mpv);
    if (ret != 0) {
        return ret;
    }
    SFMPVP_Create(player);
    dec = MPV_Create();
    if (dec == 0) {
        return SFLIB_SetErr(player, 0xFF000F0A);
    }
    if (MPV_SetErrFunc(dec, sfmpv_ErrFn, player) != 0) {
        sfmpv_DestroySub(dec);
        return SFLIB_SetErr(player, 0xFF000F0B);
    }
    MPV_SetCond(dec, 1, SFSET_GetCond(player, 0));
    MPV_SetCond(dec, 2, SFSET_GetCond(player, 1));
    MPV_SetCond(dec, 3, 0);
    MPV_SetCond(dec, 4, 0);
    MPV_SetCond(dec, 5, 0);
    MPV_SetCond(dec, 6, player->cre.bufFmt);
    MPV_SetCond(dec, 7, 0x7FFFFFFF);
    MPV_SetCond(dec, 8, 0);
    MPV_SetCond(dec, 9, 0);
    mpv->handle = dec;
    return 0;
}
