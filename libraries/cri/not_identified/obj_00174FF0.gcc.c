// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00174FF0.gcc.c */
/* CRI Sofdec player (MWPLY): the end of the supply, the volume and the pan.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00174FF0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_001750D8 mwPlyChkSupply
#define func_001753D8 MWSFRNA_SetOutVol
#define func_001753F0 MWSFRNA_GetOutVol
#define func_00175408 MWSFRNA_SetOutPan
#define func_0017A958 MWSTM_GetStat
#define func_0017C4B0 SFD_GetOutVol
#define sfxcnv_MakeAlpFull SFD_SetOutPan
#define func_0017C638 SFD_SetOutVol
#define func_0018BA60 SFD_TermSupply
#include "cri/adxstm_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/sfd_ob.h" /* Outbreak's layout */

/* Once a movie's file has been read to its end, tells the movie decoder that no more data is coming, so it can finish
   with what it has. In: `ply`, the player.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00174FF0.gcc.c func_001750D8
void func_001750D8(MwsfdPly *ply) {
    void *sfd = ply->sfd;
    void *stm = ply->stm;

    if (stm != 0 && func_0017A958(stm) == ADXSTM_STAT_READEND) {
        func_0018BA60(sfd);
    }
}

/* Sets a movie player's sound volume.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00174FF0.gcc.c func_001753D8
void func_001753D8(MwsfdPly *ply, int vol) {
    func_0017C638(ply->sfd, vol);
}

/* Gives a movie player's sound volume.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00174FF0.gcc.c func_001753F0
int func_001753F0(MwsfdPly *ply) {
    return func_0017C4B0(ply->sfd);
}

/* Sets how far left or right one sound channel of a movie plays. In: `ply`, the player; `ch`, the channel; `pan`.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00174FF0.gcc.c func_00175408
void func_00175408(MwsfdPly *ply, int ch, int pan) {
    sfxcnv_MakeAlpFull(ply->sfd, ch, pan);
}
